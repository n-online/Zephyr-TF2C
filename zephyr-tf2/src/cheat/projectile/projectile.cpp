#include "projectile.h"

class c_trace_filter_projectile : public c_trace_filter
{
public:
    bool should_hit_entity(i_handle_entity* handle, int contents_mask) override
    {
        auto entity = static_cast<i_client_entity*>(handle)->as<c_entity>();

        if (!entity)
            return false;

        auto client_class = entity->get_client_class();

        if (!client_class)
            return false;

        switch (client_class->get_class())
        {
        case e_class_ids::CTFPlayer:
        case e_class_ids::CObjectSentrygun:
        case e_class_ids::CObjectDispenser:
        case e_class_ids::CObjectTeleporter:
            return entity == target;

        case e_class_ids::CObjectCartDispenser:
        case e_class_ids::CBaseDoor:
        case e_class_ids::CPhysicsProp:
        case e_class_ids::CDynamicProp:
        case e_class_ids::CBaseEntity:
        case e_class_ids::CFuncTrackTrain:
            return true;

        default:
            return false;
        }
    }

    c_entity* target = nullptr;
};

// stupid fucking bug
void c_projectile::pre_prediction(c_user_cmd* cmd)
{
    if (!cmd || !m_trigger_holding)
        return;

    auto weapon = g_entities->local_weapon;

    if (!weapon || weapon != m_shot_weapon || !weapon->is_projectile_weapon())
    {
        m_trigger_holding = false;
        return;
    }

    cmd->buttons |= IN_ATTACK;
}

void c_projectile::run(c_user_cmd* cmd)
{
    if (!cmd)
        return;

    m_trigger_holding = false;

    m_buttons_old = m_buttons_last;

    for (auto player : g_entities->get_group(e_ent_group::players))
        f::movement_simulation.record(player);

    update_shot_path();

    aim(cmd);

    m_buttons_last = cmd->buttons;

    if (!(cmd->buttons & IN_ATTACK))
    {
        m_press_time = -1.0f;
        m_hold_ticks = 0;
    }
}

void c_projectile::aim(c_user_cmd* cmd)
{
    auto local = g_entities->local_player;
    auto weapon = g_entities->local_weapon;

    if (!local || !weapon)
        return;

    if (!g_vars->aimbot.projectile.enabled)
        return;

    if (!weapon->is_projectile_weapon())
        return;

    int def_index = weapon->m_item_definition_index();

    if (def_index == Soldier_m_RocketJumper 
        || def_index == Demoman_s_StickyJumper)
        return;

    if (!update_weapon_info(local, weapon))
        return;

    int key = g_vars->aimbot.key;

    if (key != 0 && !(GetAsyncKeyState(key) & 0x8000))
        return;

    auto targets = get_targets(local);

    if (targets.empty())
        return;

    auto best = get_best_target(cmd, local, weapon, targets);

    vec3 aim_angles{};

    if (best)
    {
        aim_angles = best->angle_to;

        m_cached_angle = aim_angles;
        m_cache_age = 0;
        m_cache_valid = true;
    }
    else if (m_cache_valid && m_cache_age < 3)
    {
        aim_angles = m_cached_angle;
        m_cache_age++;
    }
    else
    {
        m_cache_valid = false;
        return;
    }

    if (best && g_vars->aimbot.projectile.auto_shoot)
        update_trigger(cmd, weapon);

    if (!is_shot_leaving(cmd))
        return;

    aim_at(cmd, local, aim_angles);

    if (best && (g_vars->aimbot.draw.draw_path || g_vars->aimbot.draw.draw_projectile_path))
    {
        if (g_vars->aimbot.draw.draw_path)
            m_pending_path = m_path;
        else
            m_pending_path.clear();

        m_pending_mins = m_path_mins;
        m_pending_maxs = m_path_maxs;
        m_pending_has_box = m_path_has_box;
        m_pending_time = get_time(local);
        m_pending_valid = true;

        build_projectile_path(local, weapon, *best);
    }
}

projectile_target_t* c_projectile::get_best_target(c_user_cmd* cmd, c_entity* local, c_weapon* weapon, std::vector<projectile_target_t>& targets)
{
    int max_targets = (std::min<int>)(g_vars->aimbot.projectile.max_targets, static_cast<int>(targets.size()));
    int failed = 0;

    vec3 eye_pos = local->m_origin() + local->m_view_offset();

    for (auto& target : targets)
    {
        if (glm::distance(target.position, eye_pos) > 400.0f && failed >= max_targets)
            continue;

        if (!solve_target(local, weapon, target))
        {
            failed++;
            continue;
        }

        if (math::calc_fov(vec3(cmd->viewangles), target.angle_to) > g_vars->aimbot.projectile.fov)
            continue;

        return &target;
    }

    return nullptr;
}

bool c_projectile::update_weapon_info(c_entity* local, c_weapon* weapon)
{
    m_current_charge = get_charge_time(local, weapon);
    m_required_charge = m_current_charge;
    m_max_charge = weapon->has_charge_interface() ? weapon->get_charge_max_time() : 0.0f;
    m_charge = m_current_charge;

    g_tf2.engine_client->get_view_angles(m_view);

    return f::projectile_simulation.get_info(local, weapon, m_view, m_info, m_charge);
}

std::vector<float> c_projectile::get_charge_candidates()
{
    std::vector<float> out{ m_current_charge };

    if (!m_info.chargeable || !g_vars->aimbot.projectile.auto_shoot || m_max_charge <= 0.0f)
        return out;

    constexpr int steps = 10;

    for (int i = 1; i <= steps; i++)
    {
        const float charge = m_max_charge * static_cast<float>(i) / steps;

        if (charge > m_current_charge + 0.001f)
            out.push_back(charge);
    }

    return out;
}

void c_projectile::set_charge(c_entity* local, c_weapon* weapon, float charge)
{
    m_charge = charge;
    f::projectile_simulation.get_info(local, weapon, m_view, m_info, charge);
}

bool c_projectile::get_launch_info(c_entity* local, c_weapon* weapon, const vec3& angles, projectile_info_t& out)
{
    return f::projectile_simulation.get_info(local, weapon, angles, out, m_charge);
}

float c_projectile::get_time(c_entity* local)
{
    return static_cast<float>(local->m_tickbase()) * g_tf2.tick_interval();
}

float c_projectile::get_charge_time(c_entity* local, c_weapon* weapon)
{
    if (!weapon->has_charge_interface())
    {
        m_charge_begin = 0.0f;
        return 0.0f;
    }

    if (weapon != m_charge_weapon)
    {
        m_charge_weapon = weapon;
        m_charge_begin = 0.0f;
    }

    const float now = get_time(local);
    const float began = weapon->get_charge_begin();

    if (began > 0.0f)
        m_charge_begin = began;
    else if (!(m_buttons_old & IN_ATTACK))
        m_charge_begin = 0.0f;

    if (m_charge_begin > 0.0f)
        return (std::max)(0.0f, now - m_charge_begin);

    // we pressed attack ourselves but the game hasn't started the charge yet
    if (m_press_time >= 0.0f && (m_buttons_old & IN_ATTACK))
        return (std::max)(0.0f, now - m_press_time);

    return 0.0f;
}

vec3 c_projectile::get_launch_origin(c_entity* local, c_weapon* weapon)
{
    if (!m_info.lobbed)
        return local->m_origin() + local->m_view_offset();

    QAngle view{};
    g_tf2.engine_client->get_view_angles(view);

    projectile_info_t info{};

    if (!get_launch_info(local, weapon, view, info))
        return local->m_origin() + local->m_view_offset();

    return info.position;
}

bool c_projectile::get_launch_angle(const vec3& from, const vec3& to, vec3& angle_out, float& time_out)
{
    vec3 delta = to - from;

    float run = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float rise = delta.z;
    float speed = m_info.speed;
    float gravity = 800.0f * m_info.gravity_mod;

    if (gravity != 0.0f)
    {
        if (run < 0.001f)
            return false;

        if (m_info.lobbed && speed > k_fl_max_velocity)
            speed = k_fl_max_velocity;

        float yaw = atan2f(delta.y, delta.x) * math::rad_to_deg;

        for (int pass = 0; pass < (m_info.lobbed ? 2 : 1); pass++)
        {
            float v2 = speed * speed;
            float discriminant = v2 * v2 - gravity * (gravity * run * run + 2.0f * rise * v2);

            if (discriminant < 0.0f)
                return false;

            float pitch = -atanf((v2 - sqrtf(discriminant)) / (gravity * run)) * math::rad_to_deg;

            angle_out = vec3(pitch, yaw, 0.0f);
            time_out = run / (cosf(-pitch * math::deg_to_rad) * speed);

            speed -= speed * time_out * m_info.drag_loss;
        }
    }
    else
    {
        angle_out = math::calc_angle(from, to);
        time_out = glm::distance(from, to) / speed;
    }

    if (m_info.max_time > 0.0f && time_out > m_info.max_time)
        return false;

    return true;
}

int c_projectile::get_aim_zone(int weapon_id, bool on_ground, bool& automatic)
{
    int mode = g_vars->aimbot.projectile.aim_position;

    automatic = mode == 3;

    if (!automatic)
        return mode;

    switch (weapon_id)
    {
    case TF_WEAPON_COMPOUND_BOW:
        return 2;

    case TF_WEAPON_PIPEBOMBLAUNCHER:
        return 0;

    case TF_WEAPON_ROCKETLAUNCHER:
    case TF_WEAPON_PARTICLE_CANNON:
    case TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT:
    case TF_WEAPON_GRENADELAUNCHER:
    case TF_WEAPON_CANNON:
    case TF2C_WEAPON_CYCLOPS:
    case TF2C_WEAPON_HEALLAUNCHER:
        return on_ground ? 0 : 1;

    default:
        return 1;
    }
}

vec3 c_projectile::get_zone_position(const vec3& feet, c_entity* target, int zone, bool automatic, int weapon_id, bool ducked)
{
    float height = (ducked ? 62.0f : 82.0f) * target->m_model_scale();
    float fraction = 0.5f;

    if (zone == 0)
        fraction = (automatic && weapon_id == TF_WEAPON_PIPEBOMBLAUNCHER) ? 0.1f : 0.2f;
    else if (zone == 2)
        fraction = automatic ? 0.92f : 0.85f;

    vec3 point = feet;
    point.z += height * fraction;

    m_last_zone = zone;

    return point;
}

int c_projectile::get_arrival_tick(c_entity* local, float flight_time, int tick, bool moving)
{
    int arrival = g_tf2.time_to_ticks(flight_time + g_tf2.get_latency());

    if (!m_info.sticky)
        return arrival;

    float arm_time = g_tf2.attrib_hook_value(0.8f, "sticky_arm_time", local);

    if (!moving || g_tf2.ticks_to_time(arrival) < arm_time)
        arrival += g_tf2.time_to_ticks(fabsf(flight_time - arm_time));

    return arrival;
}

bool c_projectile::is_path_clear(c_entity* local, c_weapon* weapon, const vec3& to, const projectile_target_t& target, float flight_time)
{
    if (m_info.gravity_mod != 0.0f)
        return is_arc_clear(local, weapon, to, target, flight_time);

    projectile_info_t info{};

    if (!get_launch_info(local, weapon, target.angle_to, info))
        return false;

    c_trace_filter_projectile filter{};
    filter.target = target.entity;

    ray_t ray{};
    ray.init(info.position, to, info.hull_mins, info.hull_maxs);

    trace_t trace{};
    g_tf2.engine_trace->trace_ray(ray, MASK_SOLID, &filter, &trace);

    return trace.ent == target.entity || (trace.fraction > 0.99f && !trace.all_solid && !trace.start_solid);
}

bool c_projectile::is_arc_clear(c_entity* local, c_weapon* weapon, const vec3& to, const projectile_target_t& target, float flight_time)
{
    projectile_info_t info{};

    if (!get_launch_info(local, weapon, target.angle_to, info))
        return false;

    info.speed += info.sim_speed_bonus;

    if (!f::projectile_simulation.initialize(info, true))
        return false;

    c_trace_filter_projectile filter{};
    filter.target = target.entity;

    int ticks = g_tf2.time_to_ticks(flight_time * 1.2f);

    for (int i = 0; i < ticks; i++)
    {
        vec3 previous = f::projectile_simulation.get_origin();

        f::projectile_simulation.run_tick();

        vec3 current = f::projectile_simulation.get_origin();

        ray_t ray{};
        ray.init(previous, current, info.hull_mins, info.hull_maxs);

        trace_t trace{};
        g_tf2.engine_trace->trace_ray(ray, MASK_SOLID, &filter, &trace);

        if (trace.ent == target.entity)
            return true;

        if (!trace.did_hit())
            continue;

        if (glm::distance(info.position, trace.end_pos) > glm::distance(info.position, to))
            return true;

        if (glm::distance(trace.end_pos, to) > 40.0f)
            return false;

        ray_t recheck{};
        recheck.init(trace.end_pos, to);

        trace_t final_trace{};
        g_tf2.engine_trace->trace_ray(recheck, MASK_SOLID, &filter, &final_trace);

        return !final_trace.did_hit() || final_trace.ent == target.entity;
    }

    return true;
}

bool c_projectile::has_hit_chance(c_entity* local, c_weapon* weapon, const vec3& from, const vec3& point, const projectile_target_t& target)
{
    float required = g_vars->aimbot.projectile.hitchance;

    if (required <= 0.0f)
        return true;

    constexpr int samples = 8;
    constexpr float radius = 16.0f;

    int hits = 1;

    for (int i = 0; i < samples; i++)
    {
        float yaw = (static_cast<float>(i) / samples) * 2.0f * math::pi;
        vec3 sample = point + vec3(cosf(yaw) * radius, sinf(yaw) * radius, 0.0f);

        projectile_target_t probe = target;
        float time = 0.0f;

        if (!get_launch_angle(from, sample, probe.angle_to, time))
            continue;

        if (is_path_clear(local, weapon, sample, probe, time))
            hits++;
    }

    return (static_cast<float>(hits) / (samples + 1)) * 100.0f >= required;
}

void c_projectile::finish_path(c_entity* target, const vec3& end)
{
    m_path.push_back(end);
    m_path_mins = target->m_mins();
    m_path_maxs = target->m_maxs();
    m_path_has_box = true;
}

bool c_projectile::solve_target(c_entity* local, c_weapon* weapon, projectile_target_t& target)
{
    vec3 from = get_launch_origin(local, weapon);

    m_path.clear();
    m_path_has_box = false;

    bool is_player = target.entity->get_client_class()->get_class() == e_class_ids::CTFPlayer;

    if (is_player)
        return solve_player(local, weapon, from, target);

    return solve_building(local, weapon, from, target);
}

bool c_projectile::solve_player(c_entity* local, c_weapon* weapon, const vec3& from, projectile_target_t& target)
{
    int id = weapon->get_weapon_id();
    int max_ticks = g_tf2.time_to_ticks(g_vars->aimbot.projectile.max_simulation_time);

    bool ducked = (target.entity->flags() & FL_DUCKING) != 0;
    bool on_ground = (target.entity->flags() & FL_ONGROUND) != 0;
    bool multipoint = g_vars->aimbot.projectile.multipoint && id != TF_WEAPON_COMPOUND_BOW;

    if (!f::movement_simulation.initialize(target.entity))
        return false;

    std::vector<vec3> starts{}, feet_path{};
    starts.reserve(max_ticks);
    feet_path.reserve(max_ticks);

    auto simulate_to = [&](int tick)
        {
            while (static_cast<int>(feet_path.size()) <= tick)
            {
                starts.push_back(f::movement_simulation.get_origin());
                f::movement_simulation.run_tick(g_tf2.ticks_to_time(static_cast<int>(feet_path.size())));
                feet_path.push_back(f::movement_simulation.get_origin());
            }
        };

    const float current_charge = m_charge;
    bool solved = false;

    for (float charge : get_charge_candidates())
    {
        if (charge != m_charge)
            set_charge(local, weapon, charge);

        for (int tick = 0; tick < max_ticks && !solved; tick++)
        {
            simulate_to(tick);

            const vec3 feet = feet_path[tick];

            bool automatic = false;
            int zone = get_aim_zone(id, on_ground, automatic);

            vec3 point = get_zone_position(feet, target.entity, zone, automatic, id, ducked);
            float flight_time = 0.0f;

            if (!get_launch_angle(from, point, target.angle_to, flight_time))
                continue;

            target.time_to_target = flight_time;

            int arrival = get_arrival_tick(local, flight_time, tick, true);

            if (arrival != tick && arrival != tick - 1)
                continue;

            if (is_path_clear(local, weapon, point, target, flight_time) && has_hit_chance(local, weapon, from, point, target))
            {
                target.position = point;
                solved = true;
            }
            else if (multipoint)
            {
                for (int other = 0; other < 3 && !solved; other++)
                {
                    if (other == zone)
                        continue;

                    vec3 alt = get_zone_position(feet, target.entity, other, false, id, ducked);

                    if (!get_launch_angle(from, alt, target.angle_to, target.time_to_target))
                        continue;

                    if (!is_path_clear(local, weapon, alt, target, target.time_to_target) || !has_hit_chance(local, weapon, from, alt, target))
                        continue;

                    target.position = alt;
                    solved = true;
                }
            }

            if (solved)
            {
                m_path.assign(starts.begin(), starts.begin() + tick + 1);
                finish_path(target.entity, feet);
            }
        }

        if (solved)
        {
            m_required_charge = charge;
            break;
        }
    }

    f::movement_simulation.restore();

    if (!solved)
    {
        m_path.clear();

        if (m_charge != current_charge)
            set_charge(local, weapon, current_charge);
    }

    return solved;
}

bool c_projectile::solve_building(c_entity* local, c_weapon* weapon, const vec3& from, projectile_target_t& target)
{
    int max_ticks = g_tf2.time_to_ticks(g_vars->aimbot.projectile.max_simulation_time);

    const float current_charge = m_charge;

    for (float charge : get_charge_candidates())
    {
        if (charge != m_charge)
            set_charge(local, weapon, charge);

        float flight_time = 0.0f;

        if (!get_launch_angle(from, target.position, target.angle_to, flight_time))
            continue;

        target.time_to_target = flight_time;

        if (get_arrival_tick(local, flight_time, 0, false) > max_ticks)
            continue;

        if (is_path_clear(local, weapon, target.position, target, flight_time) && has_hit_chance(local, weapon, from, target.position, target))
        {
            m_required_charge = charge;
            return true;
        }
    }

    if (m_charge != current_charge)
        set_charge(local, weapon, current_charge);

    return false;
}

void c_projectile::update_trigger(c_user_cmd* cmd, c_weapon* weapon)
{
    if (!m_info.tap_fire)
    {
        cmd->buttons |= IN_ATTACK;
        return;
    }

    if (m_buttons_old & IN_ATTACK)
    {
        m_hold_ticks++;

        bool ready = false;

        if (m_info.chargeable)
        {
            // keep charging until we reach the charge the solution was built for
            const float half_tick = g_tf2.tick_interval() * 0.5f;

            ready = m_current_charge + half_tick >= m_required_charge
                || (m_max_charge > 0.0f && m_current_charge >= m_max_charge);
        }
        else
        {
            int id = weapon->get_weapon_id();

            bool charging = id == TF_WEAPON_CANNON || weapon->get_charge_begin_time() > 0.0f;
            ready = m_hold_ticks >= 3 && (charging || m_hold_ticks >= 5);
        }

        if (!ready)
        {
            cmd->buttons |= IN_ATTACK;
            m_trigger_holding = true;
            return;
        }

        cmd->buttons &= ~IN_ATTACK;
        m_press_time = -1.0f;
        m_hold_ticks = 0;
        return;
    }

    if (weapon->has_primary_ammo_for_shot())
    {
        cmd->buttons |= IN_ATTACK;
        m_press_time = get_time(g_entities->local_player);
        m_hold_ticks = 1;
        m_trigger_holding = true;
        return;
    }

    cmd->buttons &= ~IN_ATTACK;
}

bool c_projectile::is_shot_leaving(c_user_cmd* cmd)
{
    if (m_info.tap_fire)
        return (m_buttons_old & IN_ATTACK) && !(cmd->buttons & IN_ATTACK);

    return (cmd->buttons & IN_ATTACK) != 0;
}

void c_projectile::aim_at(c_user_cmd* cmd, c_entity* local, const vec3& angles)
{
    vec3 angle_to = angles - local->m_punch_angle();

    // the game adds up_velocity along the view's up vector at launch, so aim lower to cancel it
    if (m_info.up_velocity != 0.0f)
    {
        vec3 forward{}, up{}, lifted{};
        math::angle_vectors(angle_to, &forward, nullptr, &up);

        math::vector_angles((forward * m_info.speed) - (up * m_info.up_velocity), lifted);

        angle_to.x = lifted.x;
    }

    math::clamp_angles(angle_to);

    g_tf2.fix_movement(cmd, angle_to);
    cmd->viewangles = angle_to;
}

void c_projectile::update_shot_path()
{
    auto local = g_entities->local_player;
    auto weapon = g_entities->local_weapon;

    auto clear_pending = [&]()
        {
            m_pending_path.clear();
            m_pending_proj_path.clear();
            m_pending_valid = false;
        };

    if (!local || !weapon)
    {
        clear_pending();
        m_shot_weapon = nullptr;
        return;
    }

    const float fire_time = weapon->m_last_fire_time();
    const bool fired = weapon == m_shot_weapon && fire_time != m_last_fire_time;

    m_shot_weapon = weapon;
    m_last_fire_time = fire_time;

    if (!m_pending_valid)
        return;

    if (get_time(local) - m_pending_time > 0.5f)
    {
        clear_pending();
        return;
    }

    if (!fired)
        return;

    m_path = std::move(m_pending_path);
    m_proj_path = std::move(m_pending_proj_path);
    m_path_mins = m_pending_mins;
    m_path_maxs = m_pending_maxs;
    m_path_has_box = m_pending_has_box;
    clear_pending();

    draw_path();
}

void c_projectile::build_projectile_path(c_entity* local, c_weapon* weapon, const projectile_target_t& target)
{
    m_pending_proj_path.clear();

    if (!g_vars->aimbot.draw.draw_projectile_path)
        return;

    projectile_info_t info{};

    if (!get_launch_info(local, weapon, target.angle_to, info))
        return;

    info.speed += info.sim_speed_bonus;

    if (!f::projectile_simulation.initialize(info, true))
        return;

    const int ticks = (std::min)(g_tf2.time_to_ticks(target.time_to_target) + 1, 256);

    m_pending_proj_path.push_back(f::projectile_simulation.get_origin());

    for (int i = 0; i < ticks; i++)
    {
        f::projectile_simulation.run_tick();
        m_pending_proj_path.push_back(f::projectile_simulation.get_origin());
    }
}

void c_projectile::draw_path()
{
    if (!g_tf2.debug_overlay || (m_path.size() < 2 && m_proj_path.size() < 2))
    {
        m_path.clear();
        m_proj_path.clear();
        m_path_has_box = false;
        return;
    }

    auto& cfg = g_vars->aimbot.draw;

    int r = static_cast<int>(cfg.path_color->x * 255.0f);
    int g = static_cast<int>(cfg.path_color->y * 255.0f);
    int b = static_cast<int>(cfg.path_color->z * 255.0f);
    int a = static_cast<int>(cfg.path_color->w * 255.0f);

    color_t edge{ static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a) };
    color_t face{ static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), 0 };

    g_tf2.debug_overlay->clear_all_overlays();

    const int pr = static_cast<int>(cfg.projectile_path_color->x * 255.0f);
    const int pg = static_cast<int>(cfg.projectile_path_color->y * 255.0f);
    const int pb = static_cast<int>(cfg.projectile_path_color->z * 255.0f);
    const int pa = static_cast<int>(cfg.projectile_path_color->w * 255.0f);

    for (size_t i = 1; i < m_proj_path.size(); i++)
        g_tf2.debug_overlay->add_line_overlay_alpha(m_proj_path[i - 1], m_proj_path[i], pr, pg, pb, pa, true, cfg.path_duration);

    m_proj_path.clear();

    if (m_path.size() < 2)
    {
        m_path.clear();
        m_path_has_box = false;
        return;
    }

    for (size_t i = 1; i < m_path.size(); i++)
        g_tf2.debug_overlay->add_line_overlay_alpha(m_path[i - 1], m_path[i], r, g, b, a, true, cfg.path_duration);

    for (size_t i = 0; i < m_path.size(); i += 4)
    {
        if (cfg.path_style == 1)
        {
            bool last = i + 1 >= m_path.size();

            vec3 from = last ? m_path[i - 1] : m_path[i];
            vec3 to = last ? m_path[i] : m_path[i + 1];

            vec3 right{};
            math::angle_vectors(math::calc_angle(from, to), nullptr, &right, nullptr);

            g_tf2.debug_overlay->add_line_overlay_alpha(m_path[i], m_path[i] + right * 10.0f, r, g, b, a, true, cfg.path_duration);
        }

        if (cfg.path_style == 2)
            g_tf2.debug_overlay->add_box_overlay2(m_path[i], vec3(-1.0f), vec3(1.0f), vec3(0.0f), face, edge, cfg.path_duration);
    }

    if (cfg.path_bbox && m_path_has_box)
        g_tf2.debug_overlay->add_box_overlay2(m_path.back(), m_path_mins, m_path_maxs, vec3(0.0f), face, edge, cfg.path_duration);

    m_path.clear();
    m_path_has_box = false;
}

std::vector<projectile_target_t> c_projectile::get_targets(c_entity* local)
{
    std::vector<projectile_target_t> targets;

    if (!local)
        return targets;

    auto add_group = [&](const std::vector<c_entity*>& entities, bool is_player)
        {
            for (auto target : entities)
            {
                projectile_target_t info{};

                if (handle_entity(local, target, is_player, info))
                    targets.push_back(info);
            }
        };

    if (g_vars->aimbot.projectile.target_players)
        add_group(g_entities->get_group(e_ent_group::players), true);

    if (g_vars->aimbot.projectile.target_buildings)
        add_group(g_entities->get_group(e_ent_group::buildings), false);

    std::sort(targets.begin(), targets.end(), [](const projectile_target_t& a, const projectile_target_t& b)
        {
            return a.fov < b.fov;
        });

    return targets;
}

bool c_projectile::handle_entity(c_entity* local, c_entity* target, bool is_player, projectile_target_t& out)
{
    if (!local || !target || target == local)
        return false;

    // maybe make this a toggle?
    bool is_crossbow = g_entities->local_weapon->get_weapon_id() == TF_WEAPON_CROSSBOW;
    bool is_teammate = target->m_team_num() == local->m_team_num();

    if (is_teammate)
    {
        if (!is_crossbow || !is_player)
            return false;

        if (target->is_dead() || target->health() >= target->max_health())
            return false;
    }
    else
    {
        if (is_player && (target->health() <= 0 || target->is_dead()))
            return false;

        if (is_player && g_vars->aimbot.projectile.ignore_friends && target->is_friend())
            return false;

        if (is_player && g_vars->aimbot.projectile.ignore_cloaked && target->is_invisible())
            return false;
    }

    vec3 position = get_aim_point(target);

    QAngle view_angles{};
    g_tf2.engine_client->get_view_angles(view_angles);

    vec3 eye_pos = local->m_origin() + local->m_view_offset();
    vec3 aim_angles = math::calc_angle(eye_pos, position);

    vec3 current{ view_angles.x, view_angles.y, view_angles.z };

    out.entity = target;
    out.position = position;
    out.fov = math::calc_fov(current, aim_angles);

    return true;
}

// maybe better way to do this?
// only way i thought of tbh
vec3 c_projectile::get_aim_point(c_entity* target)
{
    if (!target)
        return vec3();

    vec3 mins = target->m_mins();
    vec3 maxs = target->m_maxs();

    vec3 center = (mins + maxs) * 0.5f;

    vec3 top = vec3(center.x, center.y, maxs.z);
    vec3 middle = center;
    vec3 bottom = vec3(center.x, center.y, mins.z);

    return target->m_origin() + middle;
}

// have to redo this for arc and splash
bool c_projectile::is_visible(c_entity* local, c_entity* target, const vec3& end)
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
