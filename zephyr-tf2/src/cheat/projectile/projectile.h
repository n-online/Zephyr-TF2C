#pragma once

#include "../../inc/link.h"

#include "simulation/projectile_simulation.h"
#include "simulation/movement_simulation.h"

struct projectile_target_t
{
    c_entity* entity = nullptr;
    //int point = -1; // redundant? 
    vec3 position{};
    vec3 angle_to{};
    float fov = 0.0f;
    float time_to_target = 0.0f;
};

class c_projectile
{
public:
    void pre_prediction(c_user_cmd* cmd);
    void run(c_user_cmd* cmd);

private:
    void aim(c_user_cmd* cmd);

    std::vector<projectile_target_t> get_targets(c_entity* local);
    bool handle_entity(c_entity* local, c_entity* target, bool is_player, projectile_target_t& out);
    projectile_target_t* get_best_target(c_user_cmd* cmd, c_entity* local, c_weapon* weapon, std::vector<projectile_target_t>& targets);

    bool update_weapon_info(c_entity* local, c_weapon* weapon);
    bool get_launch_info(c_entity* local, c_weapon* weapon, const vec3& angles, projectile_info_t& out);
    bool get_launch_angle(const vec3& from, const vec3& to, vec3& angle_out, float& time_out);
    vec3 get_launch_origin(c_entity* local, c_weapon* weapon);
    float get_charge_time(c_entity* local, c_weapon* weapon);
    float get_time(c_entity* local);

    std::vector<float> get_charge_candidates();
    void set_charge(c_entity* local, c_weapon* weapon, float charge);

    int get_aim_zone(int weapon_id, bool on_ground, bool& automatic);
    vec3 get_zone_position(const vec3& feet, c_entity* target, int zone, bool automatic, int weapon_id, bool ducked);

    bool solve_target(c_entity* local, c_weapon* weapon, projectile_target_t& target);
    bool solve_player(c_entity* local, c_weapon* weapon, const vec3& from, projectile_target_t& target);
    bool solve_building(c_entity* local, c_weapon* weapon, const vec3& from, projectile_target_t& target);
    int get_arrival_tick(c_entity* local, float flight_time, int tick, bool moving);

    bool is_path_clear(c_entity* local, c_weapon* weapon, const vec3& to, const projectile_target_t& target, float flight_time);
    bool is_arc_clear(c_entity* local, c_weapon* weapon, const vec3& to, const projectile_target_t& target, float flight_time);
    bool has_hit_chance(c_entity* local, c_weapon* weapon, const vec3& from, const vec3& point, const projectile_target_t& target);

    void update_trigger(c_user_cmd* cmd, c_weapon* weapon);
    bool is_shot_leaving(c_user_cmd* cmd);
    void aim_at(c_user_cmd* cmd, c_entity* local, const vec3& angles);
    void draw_path();
    void update_shot_path();
    void build_projectile_path(c_entity* local, c_weapon* weapon, const projectile_target_t& target);
    void finish_path(c_entity* target, const vec3& end);

    vec3 get_aim_point(c_entity* target);
    bool is_visible(c_entity* local, c_entity* target, const vec3& end);

    projectile_info_t m_info{};

    float m_charge = 0.0f;

    float m_current_charge = 0.0f;
    float m_required_charge = 0.0f;
    float m_max_charge = 0.0f;

    float m_charge_begin = 0.0f;
    c_weapon* m_charge_weapon = nullptr;

    QAngle m_view{};

    std::vector<vec3> m_path{};
    vec3 m_path_mins{};
    vec3 m_path_maxs{};
    bool m_path_has_box = false;

    std::vector<vec3> m_proj_path{};
    std::vector<vec3> m_pending_proj_path{};
    bool m_pending_valid = false;

    std::vector<vec3> m_pending_path{};
    vec3 m_pending_mins{};
    vec3 m_pending_maxs{};
    bool m_pending_has_box = false;
    float m_pending_time = 0.0f;

    c_weapon* m_shot_weapon = nullptr;
    float m_last_fire_time = 0.0f;

    int m_last_zone = 1;

    vec3 m_cached_angle{};
    int m_cache_age = 0;
    bool m_cache_valid = false;

    int m_buttons_old = 0;
    int m_buttons_last = 0;
    float m_press_time = -1.0f;
    int m_hold_ticks = 0;
    bool m_trigger_holding = false;
};

singleton_feature(projectile, c_projectile);
