#include "movement_simulation.h"

#include <cstring>

namespace
{
    constexpr c_base_handle null_handle = 0xFFFFFFFFu;

    float get_speed_2d(const vec3& v)
    {
        return sqrtf(v.x * v.x + v.y * v.y);
    }

    struct backup_field_t
    {
        const char* table;
        const char* name;
        int size;
    };

    // this is pasted straight from seownedde
    constexpr backup_field_t backup_fields[] =
    {
        { "DT_BaseEntity", "m_vecOrigin", 12 },
        { "DT_BasePlayer", "m_vecVelocity[0]", 12 },
        { "DT_BasePlayer", "m_vecBaseVelocity", 12 },
        { "DT_BasePlayer", "m_vecViewOffset[0]", 12 },
        { "DT_BasePlayer", "m_hGroundEntity", 4 },
        { "DT_BasePlayer", "m_fFlags", 4 },
        { "DT_BasePlayer", "m_flDucktime", 4 },
        { "DT_BasePlayer", "m_flDuckJumpTime", 4 },
        { "DT_BasePlayer", "m_bDucked", 1 },
        { "DT_BasePlayer", "m_bDucking", 1 },
        { "DT_BasePlayer", "m_bInDuckJump", 1 },
        { "DT_BasePlayer", "m_flJumpTime", 4 },
        { "DT_BasePlayer", "m_flFallVelocity", 4 },
        { "DT_BasePlayer", "m_vecPunchAngle", 12 },
        { "DT_BasePlayer", "m_vecPunchAngleVel", 12 },
        { "DT_BasePlayer", "m_flMaxspeed", 4 },
        { "DT_BaseAnimating", "m_flModelScale", 4 },
        { "DT_TFPlayer", "m_flHypeMeter", 4 },
        { "DT_TFPlayer", "m_nAirDucked", 4 },
        { "DT_TFPlayer", "m_bJumping", 1 },
        { "DT_TFPlayer", "m_iAirDash", 4 },
        { "DT_TFPlayer", "m_flTauntYaw", 4 },
        { "DT_TFPlayer", "m_flCurrentTauntMoveSpeed", 4 },
        { "DT_TFPlayer", "m_iKartState", 4 },
        { "DT_TFPlayer", "m_flVehicleReverseTime", 4 },
        { "DT_TFPlayer", "m_nPlayerCond", 4 },
        { "DT_TFPlayer", "m_nPlayerCondEx", 4 },
        { "DT_TFPlayer", "m_nPlayerCondEx2", 4 },
        { "DT_TFPlayer", "m_nPlayerCondEx3", 4 },
        { "DT_TFPlayer", "m_nPlayerCondEx4", 4 },
        { "DT_TFPlayer", "_condition_bits", 4 },
    };

    constexpr int move_type_offset = 0x26C;
    constexpr int move_type_size = 2;

    const std::vector<std::pair<int, int>>& get_backup_offsets()
    {
        static std::vector<std::pair<int, int>> offsets = []()
            {
                std::vector<std::pair<int, int>> out{};

                for (const auto& field : backup_fields)
                {
                    const int offset = netvars->get_netvar(field.table, field.name);

                    if (offset > 0)
                        out.emplace_back(offset, field.size);
                }

                out.emplace_back(move_type_offset, move_type_size);
                return out;
            }();

        return offsets;
    }
}

void c_movement_simulation::store_fields()
{
    m_fields.clear();

    auto base = reinterpret_cast<const unsigned char*>(m_player);

    for (const auto& [offset, size] : get_backup_offsets())
        m_fields.insert(m_fields.end(), base + offset, base + offset + size);
}

void c_movement_simulation::restore_fields()
{
    auto base = reinterpret_cast<unsigned char*>(m_player);
    size_t pos = 0;

    for (const auto& [offset, size] : get_backup_offsets())
    {
        if (pos + size > m_fields.size())
            break;

        std::memcpy(base + offset, m_fields.data() + pos, size);
        pos += size;
    }

    m_fields.clear();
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

    setup_strafe_prediction();
}

void c_movement_simulation::record(c_entity* player)
{
    if (!player)
        return;

    const int index = player->entidx();

    if (index <= 0 || index >= max_players)
        return;

    auto& history = m_history[index];

    if (player->is_dead())
    {
        history = {};
        return;
    }

    const float simulation_time = player->m_simulation_time();

    if (simulation_time == history.simulation_time)
        return;

    history.simulation_time = simulation_time;

    for (int i = max_records - 1; i > 0; i--)
        history.velocity[i] = history.velocity[i - 1];

    history.velocity[0] = player->m_velocity();
    history.count = (std::min)(history.count + 1, max_records);
}

bool c_movement_simulation::get_record_yaw(int index, float& yaw) const
{
    const int ent = m_player->entidx();

    if (ent <= 0 || ent >= max_players || index >= m_history[ent].count)
        return false;

    yaw = math::velocity_to_angles(m_history[ent].velocity[index]).y;
    return true;
}

void c_movement_simulation::setup_strafe_prediction()
{
    auto& cfg = g_vars->aimbot.projectile;

    m_yaw_turn_rate = 0.0f;

    if (cfg.ground_strafe_prediction && m_on_ground)
    {
        if (get_speed_2d(m_move_data.m_vec_velocity) < m_move_data.m_fl_max_speed * 0.85f)
            return;

        float yaw0, yaw1, yaw2, yaw3, yaw4;

        if (!get_record_yaw(0, yaw0) || !get_record_yaw(1, yaw1) || !get_record_yaw(2, yaw2) || !get_record_yaw(3, yaw3) || !get_record_yaw(4, yaw4))
            return;

        const bool inc = yaw4 > yaw3 && yaw3 > yaw2 && yaw2 > yaw1 && yaw1 > yaw0;
        const bool dec = yaw4 < yaw3 && yaw3 < yaw2 && yaw2 < yaw1 && yaw1 < yaw0;

        if (!inc && !dec)
            return;

        const float yaw_rate = (((yaw0 - yaw1) + (yaw2 - yaw3) + (yaw3 - yaw4)) / 3.0f) / (g_tf2.tick_interval() * 50.0f);

        if (fabsf(yaw_rate) < 1.0f)
            return;

        m_yaw_turn_rate = (std::clamp)(yaw_rate, -4.3f, 4.3f);
        return;
    }

    if (cfg.air_strafe_prediction && !m_on_ground)
    {
        float yaw0, yaw1, yaw2, yaw3;

        if (!get_record_yaw(0, yaw0) || !get_record_yaw(1, yaw1) || !get_record_yaw(2, yaw2) || !get_record_yaw(3, yaw3))
            return;

        const bool inc = yaw3 > yaw2 && yaw2 > yaw1 && yaw1 > yaw0;
        const bool dec = yaw3 < yaw2 && yaw2 < yaw1 && yaw1 < yaw0;

        if (!inc && !dec)
            return;

        m_yaw_turn_rate = ((yaw0 - yaw1) + (yaw2 - yaw3)) / 2.0f;

        if (m_yaw_turn_rate > 0.0f)
            m_move_data.m_fl_side_move = -450.0f;
        else if (m_yaw_turn_rate < 0.0f)
            m_move_data.m_fl_side_move = 450.0f;

        m_move_data.m_fl_forward_move = 0.0f;
    }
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
    m_on_ground = (player->flags() & FL_ONGROUND) != 0;
    m_model_scale = player->m_model_scale();

    m_snapshot.resize(map->packed_size);

    c_prediction_copy save(PC_EVERYTHING, m_snapshot.data(), PC_DATA_PACKED, player, PC_DATA_NORMAL);
    save.transfer_data("save_movement_sim", 0, map);

    store_fields();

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

    restore_fields();

    m_player->m_model_scale() = m_model_scale;

    g_tf2.prediction->m_b_in_prediction = m_saved_in_prediction;
    g_tf2.prediction->m_b_first_time_predicted = m_saved_first_time;
    g_tf2.global_vars->frame_time = m_saved_frame_time;

    m_player = nullptr;
    m_ducked = false;
    m_on_ground = false;
    m_yaw_turn_rate = 0.0f;
    m_model_scale = 0.0f;
    m_snapshot.clear();

    std::memset(&m_move_data, 0, sizeof(c_move_data));
}

void c_movement_simulation::run_tick(float time_to_target)
{
    if (!m_player)
        return;

    auto& cfg = g_vars->aimbot.projectile;

    g_tf2.prediction->m_b_in_prediction = true;
    g_tf2.prediction->m_b_first_time_predicted = false;
    g_tf2.global_vars->frame_time = g_tf2.prediction->m_b_engine_paused ? 0.0f : g_tf2.tick_interval();

    if (glm::length(m_move_data.m_vec_velocity) < 15.0f && (m_player->flags() & FL_ONGROUND))
        return;

    const bool on_ground_now = (m_player->flags() & FL_ONGROUND) != 0;

    if (cfg.ground_strafe_prediction && m_on_ground && on_ground_now)
        m_move_data.m_vec_view_angles.y += m_yaw_turn_rate * math::remap_clamped(time_to_target, 0.0f, 1.0f, 1.0f, 0.5f);

    if (cfg.air_strafe_prediction && !m_on_ground && !on_ground_now)
        m_move_data.m_vec_view_angles.y += m_yaw_turn_rate;

    m_running = true;
    g_tf2.game_movement->process_movement(m_player, &m_move_data);
    m_running = false;
}
