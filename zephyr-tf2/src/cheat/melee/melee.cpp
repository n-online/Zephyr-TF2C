#include "melee.h"

void c_melee::run(c_user_cmd* cmd)
{
    auto local = g_entities->local_player;
    auto weapon = g_entities->local_weapon;

    if (!cmd || !local || !weapon)
        return;

    if (!g_vars->aimbot.melee.enabled)
        return;

    if (!weapon->is_melee_weapon())
        return;

    int key = g_vars->aimbot.key;

    if (key != 0 && !(GetAsyncKeyState(key) & 0x8000))
        return;

    auto targets = get_targets(local);

    if (targets.empty())
        return;

    auto& target = targets.front();

    if (!target.entity || target.fov > g_vars->aimbot.melee.fov)
        return;

    vec3 aim_angles = math::calc_angle(target.aim_origin, target.position);

    QAngle aim{};
    aim.x = aim_angles.x;
    aim.y = aim_angles.y;
    aim.z = 0.0f;

    math::clamp_angles(aim);

    g_tf2.fix_movement(cmd, aim);
    cmd->viewangles = aim;

    if (g_vars->aimbot.melee.auto_swing && target.melee_trace_hit)
        cmd->buttons |= IN_ATTACK;

    if (target.entity)
    {
        g_tf2.debug_overlay->clear_all_overlays();

        if (g_vars->aimbot.draw.draw_hitbox)
            g_tf2.draw_hitbox_matrix(target.entity, color_t{ 255, 255, 255, 0 }, 3.0f);

        if (g_vars->aimbot.draw.draw_aim_angle)
            g_tf2.debug_overlay->add_line_overlay(target.aim_origin, target.position, 255, 255, 255, false, 3.0f);
    }
}

std::vector<melee_target_t> c_melee::get_targets(c_entity* local)
{
    std::vector<melee_target_t> targets;

    if (!local)
        return targets;

    // idk
    auto add_group = [&](const std::vector<c_entity*>& entities, bool is_player)
        {
            for (auto target : entities)
            {
                melee_target_t info{};

                if (handle_entity(local, target, is_player, info))
                    targets.push_back(info);
            }
        };

    if (g_vars->aimbot.melee.target_players)
        add_group(g_entities->get_group(e_ent_group::players), true);

    if (g_vars->aimbot.melee.target_buildings)
        add_group(g_entities->get_group(e_ent_group::buildings), false);

    std::sort(targets.begin(), targets.end(), [](const melee_target_t& a, const melee_target_t& b)
        {
            return a.fov < b.fov;
        });

    return targets;
}

bool c_melee::handle_entity(c_entity* local, c_entity* target, bool is_player, melee_target_t& out)
{
    if (!local || !target || target == local)
        return false;

    if (target->m_team_num() == local->m_team_num())
        return false;

    if (is_player && (target->health() <= 0 || target->is_dead()))
        return false;

    if (is_player && g_vars->aimbot.melee.ignore_friends && target->is_friend())
        return false;

    if (is_player && g_vars->aimbot.melee.ignore_cloaked && target->is_invisible())
        return false;

    int hitbox = get_best_hitbox(target);

    if (hitbox < 0)
        return false;

    auto animating = target->as<c_base_animating>();

    if (!animating)
        return false;

    vec3 eye_pos = local->m_origin() + local->m_view_offset();
    vec3 position = animating->get_hitbox_pos(hitbox);
    vec3 current_aim = math::calc_angle(eye_pos, position);

    vec3 aim_angles = current_aim;

    if (!can_swing_hit(local, target, eye_pos, aim_angles))
    {
        bool is_knife = g_entities->local_weapon->get_weapon_id() == TF_WEAPON_KNIFE;
        bool is_charge = local->in_cond(TF_COND_SHIELD_CHARGE);

        // todo: move this to a func later
        if (!g_vars->aimbot.melee.predict_swing || is_knife || is_charge)
            return false;

        float max_predict = g_vars->aimbot.melee.predict_amount;
        float tick = g_tf2.global_vars->interval_per_tick;

        vec3 local_vel = local->m_velocity();
        vec3 target_vel = target->m_velocity();

        vec3 relative_vel = local_vel - target_vel;

        bool found = false;

        for (float t = tick; t <= max_predict + 0.001f; t += tick)
        {
            vec3 pred_eye = eye_pos + relative_vel * t;
            vec3 pred_aim = math::calc_angle(pred_eye, position);

            if (!can_swing_hit(local, target, pred_eye, pred_aim))
                continue;

            eye_pos = pred_eye;
            aim_angles = pred_aim;
            found = true;
            break;
        }

        if (!found)
            return false;
    }

    QAngle view_angles{};
    g_tf2.engine_client->get_view_angles(view_angles);

    vec3 current{ view_angles.x, view_angles.y, view_angles.z };

    out.entity = target;
    out.hitbox = hitbox;
    out.position = position;
    out.aim_origin = eye_pos;
    out.fov = math::calc_fov(current, current_aim);
    out.melee_trace_hit = true;

    return true;
}

int c_melee::get_best_hitbox(c_entity* target)
{
    if (!target)
        return -1;

    switch (g_vars->aimbot.melee.bone.value)
    {
    case 0: return HITBOX_CHEST;
    case 1: return HITBOX_BODY;
    case 2: return HITBOX_CHEST;
    case 3: return HITBOX_PELVIS;

    default:
        return HITBOX_PELVIS;
    }
}

bool c_melee::can_swing_hit(c_entity* local, c_entity* target, const vec3& start, const vec3& angles)
{
    if (!local || !target)
        return false;

    float range = g_entities->local_weapon->get_swing_range();

    vec3 forward{};
    math::angle_vectors(angles, &forward);

    vec3 end = start + forward * range;

    ray_t ray{};
    ray.init(start, end);

    trace_t trace{};
    c_trace_filter_skip_entity filter(local);

    g_tf2.engine_trace->trace_ray(ray, MASK_SHOT_HULL, &filter, &trace);

    return trace.ent == target;
}