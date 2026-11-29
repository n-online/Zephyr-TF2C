#include "movement_simulation.h"

#include <cstring>

namespace
{
    constexpr c_base_handle null_handle = 0xFFFFFFFFu;

    float get_speed_2d(const vec3& v)
    {
        return sqrtf(v.x * v.x + v.y * v.y);
    }
}

void c_movement_simulation::prepare_player()
{
    if (m_player->flags() & FL_DUCKING)
    {
        m_player->flags() &= ~FL_DUCKING;
        m_player->m_ducked() = true;
        m_player->m_duck_time() = 0.0f;
        m_player->m_duck_jump_time() = 0.0f;
        m_player->m_ducking() = false;
        m_player->m_in_duck_jump() = true;
    }

    if (m_player != g_entities->local_player)
        m_player->m_ground_entity() = null_handle;

    m_player->m_model_scale() -= 0.03125f;

    if (m_player->flags() & FL_ONGROUND)
        m_player->m_origin().z += 0.03125f * 3.0f;

    if (fabsf(m_player->m_velocity().x) < 0.01f)
        m_player->m_velocity().x = 0.015f;

    if (fabsf(m_player->m_velocity().y) < 0.01f)
        m_player->m_velocity().y = 0.015f;

    if ((m_player->flags() & FL_ONGROUND) || m_player->has_ground_entity())
        m_player->m_velocity().z = 0.0f;
}

void c_movement_simulation::setup_move_data()
{
    auto& cfg = g_vars->aimbot.projectile;
    auto& md = m_move_data;

    md.m_b_first_run_of_functions = false;
    md.m_b_game_code_moved_player = false;
    md.m_n_player_handle = m_player->get_ref_e_handle();
    md.m_vec_velocity = m_player->m_velocity();
    md.m_vec_abs_origin = m_player->m_origin();
    md.m_fl_max_speed = m_player->calculate_max_speed();

    if (m_ducked)
        md.m_fl_max_speed *= 0.3333f;

    md.m_fl_client_max_speed = md.m_fl_max_speed;
    md.m_vec_view_angles = vec3(0.0f, math::velocity_to_angles(md.m_vec_velocity).y, 0.0f);
    md.m_vec_angles = md.m_vec_view_angles;
    md.m_vec_old_angles = md.m_vec_angles;

    if (cfg.movement_method == 0)
    {
        md.m_fl_forward_move = 450.0f;
        md.m_fl_side_move = 0.0f;
    }
    else
    {
        vec3 forward{}, right{};
        math::angle_vectors(md.m_vec_view_angles, &forward, &right, nullptr);

        md.m_fl_forward_move = md.m_vec_velocity.x * forward.x + md.m_vec_velocity.y * forward.y;
        md.m_fl_side_move = md.m_vec_velocity.x * right.x + md.m_vec_velocity.y * right.y;
    }

    if (get_speed_2d(md.m_vec_velocity) <= md.m_fl_max_speed * 0.1f)
        md.m_fl_forward_move = md.m_fl_side_move = 0.0f;

    c_entity* constraint = nullptr;
    c_base_handle constraint_handle = m_player->m_constraint_entity();

    if (constraint_handle != null_handle && g_tf2.entity_list)
    {
        auto found = g_tf2.entity_list->get_client_entity_from_handle(constraint_handle);

        if (found)
            constraint = found->as<c_entity>();
    }

    md.m_vec_constraint_center = constraint ? constraint->get_abs_origin() : m_player->m_constraint_center();
    md.m_fl_constraint_radius = m_player->m_constraint_radius();
    md.m_fl_constraint_width = m_player->m_constraint_width();
    md.m_fl_constraint_speed_factor = m_player->m_constraint_speed_factor();
}

bool c_movement_simulation::initialize(c_entity* player)
{
    if (!player || player->is_dead())
        return false;

    if (!g_tf2.move_helper || !g_tf2.prediction || !g_tf2.game_movement || !g_tf2.global_vars)
        return false;

    datamap_t* map = player->get_pred_desc_map();

    if (!map || !map->packed_offsets_computed)
        return false;

    if (m_player)
        restore();

    m_player = player;
    m_ducked = (player->flags() & FL_DUCKING) != 0;
    m_model_scale = player->m_model_scale();

    m_snapshot.resize(map->packed_size);

    c_prediction_copy save(PC_EVERYTHING, m_snapshot.data(), PC_DATA_PACKED, player, PC_DATA_NORMAL);
    save.transfer_data("save_movement_sim", 0, map);

    static c_user_cmd scratch_cmd{};

    g_tf2.move_helper->set_host(m_player);
    m_player->set_current_command(&scratch_cmd);

    m_saved_in_prediction = g_tf2.prediction->m_b_in_prediction;
    m_saved_first_time = g_tf2.prediction->m_b_first_time_predicted;
    m_saved_frame_time = g_tf2.global_vars->frame_time;

    prepare_player();
    setup_move_data();

    return true;
}

void c_movement_simulation::restore()
{
    if (!m_player)
        return;

    g_tf2.move_helper->set_host(nullptr);
    m_player->set_current_command(nullptr);

    datamap_t* map = m_player->get_pred_desc_map();

    if (map && m_snapshot.size() == static_cast<size_t>(map->packed_size))
    {
        c_prediction_copy restore(PC_EVERYTHING, m_player, PC_DATA_NORMAL, m_snapshot.data(), PC_DATA_PACKED);
        restore.transfer_data("restore_movement_sim", 0, map);
    }

    m_player->m_model_scale() = m_model_scale;

    g_tf2.prediction->m_b_in_prediction = m_saved_in_prediction;
    g_tf2.prediction->m_b_first_time_predicted = m_saved_first_time;
    g_tf2.global_vars->frame_time = m_saved_frame_time;

    m_player = nullptr;
    m_ducked = false;
    m_model_scale = 0.0f;
    m_snapshot.clear();

    std::memset(&m_move_data, 0, sizeof(c_move_data));
}

void c_movement_simulation::run_tick()
{
    if (!m_player)
        return;

    g_tf2.prediction->m_b_in_prediction = true;
    g_tf2.prediction->m_b_first_time_predicted = false;
    g_tf2.global_vars->frame_time = g_tf2.prediction->m_b_engine_paused ? 0.0f : g_tf2.tick_interval();

    m_running = true;
    g_tf2.game_movement->process_movement(m_player, &m_move_data);
    m_running = false;
}
