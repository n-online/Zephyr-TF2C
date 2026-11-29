#include "hitscan.h"

void c_hitscan::run(c_user_cmd* cmd)
{
    auto local = g_entities->local_player;
    auto weapon = g_entities->local_weapon;

    if (!cmd || !local || !weapon)
        return;

    static c_weapon* last_weapon = nullptr;
    static float last_fire_time = 0.f;
    static std::vector<hitbox_box_t> cached_boxes;
    static vec3 cached_eye{};
    static vec3 cached_aim{};

    const bool shot = last_weapon && last_weapon->m_last_fire_time() != last_fire_time;

    last_weapon = weapon;
    last_fire_time = weapon->m_last_fire_time();

    if (shot && !cached_boxes.empty())
    {
        g_tf2.debug_overlay->clear_all_overlays();

        if (g_vars->aimbot.draw.draw_hitbox)
            g_tf2.draw_boxes(cached_boxes, color_t{ 255, 255, 255, 0 }, 3.0f);

        if (g_vars->aimbot.draw.draw_aim_angle)
            g_tf2.debug_overlay->add_line_overlay(cached_eye, cached_aim, 255, 255, 255, false, 3.0f);
    }

    if (!g_vars->aimbot.hitscan.enabled)
        return;

    if (!weapon->is_hitscan_weapon())
        return;

    int key = g_vars->aimbot.key;

    if (key != 0 && !(GetAsyncKeyState(key) & 0x8000))
    {
        cached_boxes.clear();
        return;
    }

    auto targets = get_targets(local);

    if (targets.empty())
    {
        cached_boxes.clear();
        return;
    }

    auto& target = targets.front();

    if (!target.entity || target.fov > g_vars->aimbot.hitscan.fov)
    {
        cached_boxes.clear();
        return;
    }

    vec3 eye_pos = local->m_origin() + local->m_view_offset();
    vec3 aim_angles = math::calc_angle(eye_pos, target.position);

    cached_eye = eye_pos;
    cached_aim = target.position;
    cached_boxes = g_vars->aimbot.draw.draw_hitbox ? g_tf2.get_hitbox_boxes(target.entity) : std::vector<hitbox_box_t>{};

    QAngle aim{};
    aim.x = aim_angles.x;
    aim.y = aim_angles.y;
    aim.z = 0.0f;

    math::clamp_angles(aim);

    g_tf2.fix_movement(cmd, aim);
    cmd->viewangles = aim;

    if (g_vars->aimbot.hitscan.auto_shoot)
        cmd->buttons |= IN_ATTACK;
}

std::vector<hitscan_target_t> c_hitscan::get_targets(c_entity* local)
{
    std::vector<hitscan_target_t> targets;

    if (!local)
        return targets;

    // idk
    auto add_group = [&](const std::vector<c_entity*>& entities, bool is_player)
        {
            for (auto target : entities)
            {
                hitscan_target_t info{};

                if (handle_entity(local, target, is_player, info))
                    targets.push_back(info);
            }
        };

    if (g_vars->aimbot.hitscan.target_players)
        add_group(g_entities->get_group(e_ent_group::players), true);

    if (g_vars->aimbot.hitscan.target_buildings)
        add_group(g_entities->get_group(e_ent_group::buildings), false);

    std::sort(targets.begin(), targets.end(), [](const hitscan_target_t& a, const hitscan_target_t& b)
        {
            return a.fov < b.fov;
        });

    return targets;
}

bool c_hitscan::handle_entity(c_entity* local, c_entity* target, bool is_player, hitscan_target_t& out)
{
    if (!local || !target || target == local)
        return false;

    if (target->m_team_num() == local->m_team_num())
        return false;

    if (is_player && (target->health() <= 0 || target->is_dead()))
        return false;

    if (is_player && g_vars->aimbot.hitscan.ignore_friends && target->is_friend())
        return false;

    if (is_player && g_vars->aimbot.hitscan.ignore_cloaked && target->is_invisible())
        return false;

    int hitbox = get_best_hitbox(target);

    if (hitbox < 0)
        return false;

    auto animating = target->as<c_base_animating>();

    if (!animating)
        return false;

    vec3 position = animating->get_hitbox_pos(hitbox);

    vec3 eye_pos = local->m_origin() + local->m_view_offset();

    // the AA cannon's bullets have a hard range limit ("Range" 900 in tf2c_weapon_aagun.txt)
    constexpr float aagun_range = 900.0f;

    if (g_entities->local_weapon && g_entities->local_weapon->get_weapon_id() == TF2C_WEAPON_AAGUN
        && glm::distance(eye_pos, position) > aagun_range)
        return false;

    if (!is_visible(local, target, position))
        return false;

    QAngle view_angles{};
    g_tf2.engine_client->get_view_angles(view_angles);
    vec3 aim_angles = math::calc_angle(eye_pos, position);

    vec3 current{ view_angles.x, view_angles.y, view_angles.z };

    out.entity = target;
    out.hitbox = hitbox;
    out.position = position;
    out.fov = math::calc_fov(current, aim_angles);

    return true;
}

int c_hitscan::get_best_hitbox(c_entity* target)
{
    if (!target)
        return -1;

    // todo: make hitscan auto aim at pelvis if dt is charged
    // maybe good idea?
    switch (g_vars->aimbot.hitscan.bone.value)
    {
    case 0:
        if (g_entities->local_weapon &&
            g_entities->local_weapon->get_weapon_id() == TF_WEAPON_SNIPERRIFLE)
            return HITBOX_HEAD;

        return HITBOX_CHEST;

    case 1: return HITBOX_HEAD;
    case 2: return HITBOX_BODY;
    case 3: return HITBOX_PELVIS;
    case 4: return HITBOX_CHEST;

    default:
        return HITBOX_PELVIS;
    }
}

bool c_hitscan::is_visible(c_entity* local, c_entity* target, const vec3& end)
{
    if (!local || !target)
        return false;

    vec3 start = local->m_origin() + local->m_view_offset();

    ray_t ray{};
    ray.init(start, end);

    trace_t trace{};
    c_trace_filter_skip_entity filter(local);

    g_tf2.engine_trace->trace_ray(ray, MASK_SHOT, &filter, &trace);

    return trace.ent == target;
}