#include "projectile_simulation.h"

void c_projectile_simulation::get_fire_setup(c_entity* player, const vec3& offset, const vec3& angles_in, bool converge, projectile_info_t& info)
{
    vec3 forward{}, right{}, up{};
    math::angle_vectors(angles_in, &forward, &right, &up);

    vec3 eye_pos = player->m_origin() + player->m_view_offset();

    info.position = eye_pos + (forward * offset.x) + (right * offset.y) + (up * offset.z);

    if (!converge)
    {
        info.angles = angles_in;
        return;
    }

    math::vector_angles((eye_pos + (forward * 2000.0f)) - info.position, info.angles);
}

bool c_projectile_simulation::get_info(c_entity* player, c_weapon* weapon, const vec3& angles, projectile_info_t& out, float charge)
{
    if (!player || !weapon)
        return false;

    const bool ducking = (player->flags() & FL_DUCKING) != 0;
    const float side_z = ducking ? 8.0f : -3.0f;

    projectile_info_t info{};
    vec3 offset(23.5f, 12.0f, side_z);
    bool converge = true;

    switch (weapon->get_weapon_id())
    {
    case TF_WEAPON_ROCKETLAUNCHER:
    case TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT:
    case TF_WEAPON_PARTICLE_CANNON:
    {
        info.speed = g_tf2.attrib_hook_value(1100.0f, "mult_projectile_speed", weapon);

        int specialist = static_cast<int>(g_tf2.attrib_hook_value(0.0f, "rocket_specialist", player));

        if (specialist)
        {
            info.speed *= math::remap_clamped(static_cast<float>(specialist), 1.0f, 4.0f, 1.15f, 1.6f);
            info.speed = (std::min)(info.speed, 3000.0f);
        }

        if (weapon->get_item_definition_index() == Soldier_m_TheOriginal)
            offset = vec3(0.0f);

        break;
    }

    case TF_WEAPON_RAYGUN:
    case TF_WEAPON_DRG_POMSON:
        info.speed = 1200.0f;
        break;

    case TF_WEAPON_FLAME_BALL:
        info.speed = 3000.0f;
        info.max_time = 0.18f;
        break;

    case TF_WEAPON_FLAMETHROWER:
        info.speed = 2000.0f;
        info.max_time = 0.18f;
        info.flamethrower = true;
        info.hull_mins = vec3(-12.0f);
        info.hull_maxs = vec3(12.0f);
        break;

    case TF_WEAPON_GRENADELAUNCHER:
    {
        const bool loch = weapon->get_item_definition_index() == Demoman_m_TheLochnLoad;
        const bool bomber = weapon->get_item_definition_index() == Demoman_m_TheIronBomber;

        info.type = e_projectile_type::pipebomb;
        info.speed = g_tf2.attrib_hook_value(1200.0f, "mult_projectile_speed", weapon);
        info.gravity_mod = 1.0f;
        info.no_spin = loch;
        info.drag_loss = loch ? 0.07f : 0.11f;
        info.max_time = bomber ? 1.4f : 2.0f;
        info.sim_speed_bonus = loch ? 45.0f : 0.0f;
        info.lobbed = true;

        offset = vec3(16.0f, 8.0f, -6.0f);
        converge = false;
        break;
    }

    case TF_WEAPON_PIPEBOMBLAUNCHER:
    {
        const float charge_rate = g_tf2.attrib_hook_value(4.0f, "stickybomb_charge_rate", weapon);

        info.type = e_projectile_type::pipebomb_remote;
        info.speed = math::remap_clamped(charge, 0.0f, charge_rate, 900.0f, 2400.0f);
        info.gravity_mod = 1.0f;
        info.drag_loss = 0.16f;
        info.max_time = 2.0f;
        info.lobbed = true;
        info.sticky = true;
        info.tap_fire = true;

        offset = vec3(16.0f, 8.0f, -6.0f);
        converge = false;
        break;
    }

    case TF_WEAPON_CANNON:
        info.type = e_projectile_type::cannonball;
        info.speed = 1454.0f;
        info.gravity_mod = 1.0f;
        info.drag_loss = 0.35f;
        info.max_time = 0.95f;
        info.lobbed = true;
        info.tap_fire = true;

        offset = vec3(16.0f, 8.0f, -6.0f);
        converge = false;
        break;

    case TF_WEAPON_FLAREGUN:
    case TF_WEAPON_FLAREGUN_REVENGE:
    {
        const bool revenge = weapon->get_weapon_id() == TF_WEAPON_FLAREGUN_REVENGE;

        info.type = e_projectile_type::flare;
        info.speed = revenge ? 3000.0f : 2000.0f;
        info.gravity_mod = revenge ? 0.45f : 0.3f;
        info.no_spin = true;
        info.hull_mins = vec3(-8.0f);
        info.hull_maxs = vec3(8.0f);
        break;
    }

    case TF_WEAPON_COMPOUND_BOW:
        info.type = e_projectile_type::arrow;
        info.speed = 1800.0f + (std::clamp)(charge, 0.0f, 1.0f) * 800.0f;
        info.gravity_mod = math::remap_clamped(charge, 0.0f, 1.0f, 0.5f, 0.1f);
        info.no_spin = true;
        info.tap_fire = true;
        info.hull_mins = vec3(-6.0f);
        info.hull_maxs = vec3(6.0f);

        offset = vec3(23.5f, 8.0f, -3.0f);
        break;

    case TF_WEAPON_CROSSBOW:
    case TF_WEAPON_SHOTGUN_BUILDING_RESCUE:
        info.type = e_projectile_type::arrow;
        info.speed = 2400.0f;
        info.gravity_mod = 0.2f;
        info.no_spin = true;
        info.hull_mins = vec3(-6.0f);
        info.hull_maxs = vec3(6.0f);

        offset = vec3(23.5f, 8.0f, -3.0f);
        break;

    case TF_WEAPON_SYRINGEGUN_MEDIC:
        info.type = e_projectile_type::syringe;
        info.speed = 1000.0f;
        info.gravity_mod = 0.3f;
        info.no_spin = true;
        info.hull_mins = vec3(-6.0f);
        info.hull_maxs = vec3(6.0f);

        offset = vec3(16.0f, 6.0f, -8.0f);
        break;

    default:
        return false;
    }

    if (info.lobbed)
    {
        info.hull_mins = vec3(-8.0f, -8.0f, -8.0f);
        info.hull_maxs = vec3(8.0f, 8.0f, 20.0f);
    }

    get_fire_setup(player, offset, angles, converge, info);

    out = info;

    return true;
}

bool c_projectile_simulation::is_heavy(e_projectile_type type) const
{
    return type == e_projectile_type::pipebomb
        || type == e_projectile_type::pipebomb_remote
        || type == e_projectile_type::cannonball;
}

void c_projectile_simulation::setup_object(const projectile_info_t& info, bool no_vec_up)
{
    vec3 forward{}, up{};
    math::angle_vectors(info.angles, &forward, nullptr, &up);

    vec3 velocity = forward * info.speed;
    vec3 spin{};

    if (is_heavy(info.type))
    {
        if (!no_vec_up)
            velocity += up * 200.0f;

        spin = vec3(600.0f, -1200.0f, 0.0f);
    }

    if (info.no_spin)
        spin = vec3(0.0f);

    m_object->set_position(info.position, info.angles, true);
    m_object->set_velocity(&velocity, &spin);

    float drag = 0.0f;
    vec3 drag_basis{};
    vec3 spin_drag_basis{};

    switch (info.type)
    {
    case e_projectile_type::pipebomb:
        drag = 1.0f;
        drag_basis = vec3(0.003902f, 0.009962f, 0.009962f);
        spin_drag_basis = vec3(0.003618f, 0.001514f, 0.001514f);
        break;

    case e_projectile_type::pipebomb_remote:
        drag = 1.0f;
        drag_basis = vec3(0.007491f, 0.007491f, 0.007306f);
        spin_drag_basis = vec3(0.002777f, 0.002842f, 0.002812f);
        break;

    case e_projectile_type::cannonball:
        drag = 1.0f;
        drag_basis = vec3(0.020971f, 0.019420f, 0.020971f);
        spin_drag_basis = vec3(0.012997f, 0.013496f, 0.013714f);
        break;

    default:
        break;
    }

    m_object->set_drag_coefficient(&drag, &drag);
    m_object->m_drag_basis = drag_basis;
    m_object->m_ang_drag_basis = spin_drag_basis;

    m_state.position = info.position;
    m_state.velocity = velocity;
}

void c_projectile_simulation::setup_environment(const projectile_info_t& info)
{
    const bool heavy = is_heavy(info.type);

    physics_performance_params_t params{};
    params.defaults();

    params.max_velocity = heavy ? k_fl_max_velocity : 1000000.0f;
    params.max_angular_velocity = heavy ? k_fl_max_angular_velocity : 1000000.0f;

    m_environment->set_performance_settings(&params);
    m_environment->set_air_density(2.0f);
    m_environment->set_gravity(vec3(0.0f, 0.0f, -(800.0f * info.gravity_mod)));
    m_environment->reset_simulation_clock();

    m_state.gravity = 800.0f * info.gravity_mod;
}

bool c_projectile_simulation::initialize(const projectile_info_t& info, bool no_vec_up)
{
    reset();

    if (!g_tf2.p_physics || !g_tf2.p_physics_collision)
        return false;

    if (!m_environment)
        m_environment = g_tf2.p_physics->create_environment();

    if (!m_environment)
        return false;

    if (!m_object)
    {
        auto collide = g_tf2.p_physics_collision->bbox_to_collide(vec3(-2.0f), vec3(2.0f));

        auto params = g_phys_default_object_params;

        params.damping = 0.0f;
        params.rot_damping = 0.0f;
        params.inertia = 0.0f;
        params.rot_inertia_limit = 0.0f;
        params.enable_collisions = false;

        m_object = m_environment->create_poly_object(collide, 0, info.position, info.angles, &params);

        if (m_object)
            m_object->wake();
    }

    if (!m_object)
        return false;

    setup_object(info, no_vec_up);
    setup_environment(info);

    m_initialized = true;

    return true;
}

void c_projectile_simulation::reset()
{
    m_state = {};
    m_initialized = false;
}

void c_projectile_simulation::shutdown()
{
    if (m_environment && m_object)
        m_environment->destroy_object(m_object);

    m_object = nullptr;

    if (m_environment && g_tf2.p_physics)
        g_tf2.p_physics->destroy_environment(m_environment);

    m_environment = nullptr;

    reset();
}

bool c_projectile_simulation::run_tick()
{
    if (!m_initialized || !m_environment || !m_object)
        return false;

    m_environment->simulate(g_tf2.tick_interval());

    m_state.elapsed_time += g_tf2.tick_interval();

    m_object->get_position(&m_state.position, nullptr);
    m_object->get_velocity(&m_state.velocity, nullptr);

    return true;
}
