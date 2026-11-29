#pragma once

#include "../../../../inc/link.h"

enum class e_projectile_type
{
    none,
    pipebomb,
    pipebomb_remote,
    cannonball,
    flare,
    arrow,
    syringe,
    throwable
};

struct projectile_info_t
{
    e_projectile_type type = e_projectile_type::none;

    vec3 position{};
    vec3 angles{};

    float speed = 0.0f;
    float gravity_mod = 0.0f;

    float max_time = 0.0f;
    float drag_loss = 0.0f;
    float sim_speed_bonus = 0.0f;

    float up_velocity = 0.0f;

    vec3 hull_mins{ -4.0f };
    vec3 hull_maxs{ 4.0f };

    bool no_spin = false;
    bool lobbed = false;
    bool flamethrower = false;
    bool sticky = false;
    bool tap_fire = false;

    bool chargeable = false;
};

struct projectile_simulation_state_t
{
    vec3 position{};
    vec3 velocity{};

    // gravity acceleration in units per second squared.
    // positive values pull the projectile downward.
    float gravity = 0.0f;

    float elapsed_time = 0.0f;
};

class c_projectile_simulation
{
public:
    bool get_info(c_entity* player, c_weapon* weapon, const vec3& angles, projectile_info_t& out, float charge = 0.0f);

    float get_charge_ratio(c_weapon* weapon, float charge);

    bool initialize(const projectile_info_t& info, bool no_vec_up = false);

    void reset();
    void shutdown();
    bool run_tick();

    vec3 get_origin() const { return m_state.position; }
    vec3 get_velocity() const { return m_state.velocity; }

    float get_time() const { return m_state.elapsed_time; }
    bool is_initialized() const { return m_initialized; }

private:
    void get_fire_setup(c_entity* player, const vec3& offset, const vec3& angles_in, bool converge, projectile_info_t& info);

    void setup_object(const projectile_info_t& info, bool no_vec_up);
    void setup_environment(const projectile_info_t& info);

    bool is_heavy(e_projectile_type type) const;

    i_physics_environment* m_environment = nullptr;
    i_physics_object* m_object = nullptr;

    projectile_simulation_state_t m_state{};

    bool m_initialized = false;
    bool m_use_physics = false;
};

singleton_feature(projectile_simulation, c_projectile_simulation);
