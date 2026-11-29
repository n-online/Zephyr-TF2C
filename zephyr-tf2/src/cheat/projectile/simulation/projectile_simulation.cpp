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

float c_projectile_simulation::get_charge_ratio(c_weapon* weapon, float charge)
{
    const float max_time = weapon->get_charge_max_time();

    if (max_time <= 0.0f)
        return charge >= 0.0f ? 1.0f : 0.0f;

    return (std::clamp)(charge / max_time, 0.0f, 1.0f);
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

    auto absolute_speed = [&]() { return weapon->get_projectile_speed(); };
    auto scaled_speed = [&](float base) { return base * weapon->get_projectile_speed(); };
    auto game_gravity = [&]() { return weapon->get_projectile_gravity(); };

    auto setup_lobbed = [&](e_projectile_type type, float gravity, float drag_loss, float max_time)
        {
            info.type = type;
            info.speed = absolute_speed();
            info.gravity_mod = gravity;
            info.drag_loss = drag_loss;
            info.max_time = max_time;
            info.up_velocity = 200.0f;
            info.lobbed = true;

            offset = vec3(16.0f, 8.0f, -6.0f);
            converge = false;
        };

    auto setup_arrow = [&]()
        {
            info.type = e_projectile_type::arrow;
            info.speed = absolute_speed();
            info.gravity_mod = game_gravity();
            info.no_spin = true;
            info.hull_mins = vec3(-6.0f);
            info.hull_maxs = vec3(6.0f);

            offset = vec3(23.5f, 8.0f, -3.0f);
        };

    switch (weapon->get_weapon_id())
    {
    case TF_WEAPON_ROCKETLAUNCHER:
    case TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT:
    case TF_WEAPON_PARTICLE_CANNON:
    {
        const int id = weapon->get_weapon_id();

        if (id == TF_WEAPON_PARTICLE_CANNON)
            info.speed = absolute_speed();
        else
            info.speed = scaled_speed(id == TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT ? 1980.0f : 1100.0f);

        info.gravity_mod = g_tf2.attrib_hook_value(0.0f, "mod_rocket_gravity", weapon);

        if (info.gravity_mod != 0.0f)
            info.up_velocity = g_tf2.attrib_hook_value(100.0f, "mod_rocket_gravity_upward_force", weapon);

        break;
    }

    case TF_WEAPON_RAYGUN:
    case TF_WEAPON_DRG_POMSON:
        info.speed = absolute_speed();
        info.gravity_mod = game_gravity();
        break;

    case TF2C_WEAPON_COILGUN:
        info.speed = absolute_speed();
        info.gravity_mod = game_gravity();
        info.no_spin = true;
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
    case TF2C_WEAPON_CYCLOPS:
    case TF2C_WEAPON_HEALLAUNCHER:
        setup_lobbed(e_projectile_type::pipebomb, 1.0f, 0.11f, 2.0f);
        break;

    case TF_WEAPON_PIPEBOMBLAUNCHER:
    {
        setup_lobbed(e_projectile_type::pipebomb_remote, 1.0f, 0.16f, 2.0f);

        const float base = g_tf2.attrib_hook_value(900.0f, "mult_projectile_speed", weapon);
        const bool no_extra = g_tf2.attrib_hook_value(0.0f, "chargeweapon_no_extra_speed", weapon) != 0.0f;

        info.speed = no_extra ? base : base + get_charge_ratio(weapon, charge) * (2400.0f - base);
        info.sticky = true;
        info.tap_fire = true;
        info.chargeable = true;
        break;
    }

    case TF_WEAPON_CANNON:
        setup_lobbed(e_projectile_type::cannonball, 1.0f, 0.35f, 0.95f);
        info.tap_fire = true;
        break;

    // thrown physics objects: jars, cleaver, brick, mirv
    case TF_WEAPON_JAR:
    case TF_WEAPON_JAR_MILK:
    case TF_WEAPON_JAR_GAS:
    case TF_WEAPON_CLEAVER:
    case TF_WEAPON_GRENADE_MIRV:
    case TF_WEAPON_GRENADE_MIRV_DEMOMAN:
    case TF2C_WEAPON_BRICK:
        setup_lobbed(e_projectile_type::throwable, 1.0f, 0.0f, 3.0f);
        info.no_spin = true;
        break;

    case TF_WEAPON_FLAREGUN:
    case TF_WEAPON_FLAREGUN_REVENGE:
    {
        const bool revenge = weapon->get_weapon_id() == TF_WEAPON_FLAREGUN_REVENGE;

        info.type = e_projectile_type::flare;
        info.speed = scaled_speed(revenge ? 3000.0f : 2000.0f);
        info.gravity_mod = revenge ? 0.45f : 0.3f;
        info.no_spin = true;
        info.hull_mins = vec3(-8.0f);
        info.hull_maxs = vec3(8.0f);
        break;
    }

    case TF_WEAPON_COMPOUND_BOW:
    {
        setup_arrow();

        const float ratio = get_charge_ratio(weapon, charge);
        const float base = g_tf2.attrib_hook_value(1800.0f, "mult_projectile_speed", weapon);
        const bool no_extra = g_tf2.attrib_hook_value(0.0f, "chargeweapon_no_extra_speed", weapon) != 0.0f;

        info.speed = no_extra ? base : base + ratio * (2600.0f - base);
        info.gravity_mod = 0.5f - ratio * 0.4f;
        info.tap_fire = true;
        info.chargeable = true;
        break;
    }

    // TF2C's crossbow and rescue ranger speed/gravity scale with charge like the bow;
    // the tranq fires a dart at 2400 / 0.2. all come straight from the game.
    case TF_WEAPON_CROSSBOW:
    case TF_WEAPON_SHOTGUN_BUILDING_RESCUE:
    case TF_WEAPON_TRANQ:
        setup_arrow();
        break;

    case TF_WEAPON_SYRINGEGUN_MEDIC:
    case TF_WEAPON_NAILGUN:
        info.type = e_projectile_type::syringe;
        info.speed = scaled_speed(weapon->get_weapon_id() == TF_WEAPON_NAILGUN ? 2000.0f : 1000.0f);
        info.gravity_mod = 0.3f;
        info.no_spin = true;
        info.hull_mins = vec3(-6.0f);
        info.hull_maxs = vec3(6.0f);

        offset = vec3(16.0f, 6.0f, -8.0f);
        break;

    default:
        return false;
    }

    if (!(info.speed > 1.0f && info.speed < 100000.0f) || !(info.gravity_mod >= 0.0f && info.gravity_mod < 10.0f))
        return false;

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
        || type == e_projectile_type::cannonball
        || type == e_projectile_type::throwable;
}

void c_projectile_simulation::setup_object(const projectile_info_t& info, bool no_vec_up)
{
    vec3 forward{}, up{};
    math::angle_vectors(info.angles, &forward, nullptr, &up);

    vec3 velocity = forward * info.speed;
    vec3 spin{};

    if (!no_vec_up)
        velocity += up * info.up_velocity;

    if (is_heavy(info.type))
        spin = vec3(600.0f, -1200.0f, 0.0f);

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

    auto finite = [](const vec3& v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); };

    if (!finite(info.position) || !finite(info.angles) || !std::isfinite(info.speed) || !std::isfinite(info.gravity_mod))
        return false;

    m_use_physics = is_heavy(info.type);

    if (!m_use_physics)
    {
        vec3 forward{}, up{};
        math::angle_vectors(info.angles, &forward, nullptr, &up);

        m_state.position = info.position;
        m_state.velocity = forward * info.speed;

        if (!no_vec_up)
            m_state.velocity += up * info.up_velocity;

        m_state.gravity = 800.0f * info.gravity_mod;
        m_state.velocity.z += m_state.gravity * g_tf2.tick_interval() * 0.5f;

        m_initialized = true;
        return true;
    }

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
    if (!m_initialized)
        return false;

    if (!m_use_physics)
    {
        const float dt = g_tf2.tick_interval();

        m_state.velocity.z -= m_state.gravity * dt;
        m_state.position += m_state.velocity * dt;
        m_state.elapsed_time += dt;

        return true;
    }

    if (!m_environment || !m_object)
        return false;

    m_environment->simulate(g_tf2.tick_interval());

    m_state.elapsed_time += g_tf2.tick_interval();

    m_object->get_position(&m_state.position, nullptr);
    m_object->get_velocity(&m_state.velocity, nullptr);

    return true;
}
