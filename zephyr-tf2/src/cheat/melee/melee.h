#pragma once

#include "../../inc/link.h"

struct melee_target_t
{
    c_entity* entity = nullptr;
    int hitbox = -1;
    vec3 position{};
    vec3 aim_origin{};
    float fov = 0.0f;
    bool melee_trace_hit = false;
};

class c_melee
{
public:
    void run(c_user_cmd* cmd);

private:
    std::vector<melee_target_t> get_targets(c_entity* local);
    bool handle_entity(c_entity* local, c_entity* target, bool is_player, melee_target_t& out);

    int get_best_hitbox(c_entity* target);
    bool can_swing_hit(c_entity* local, c_entity* target, const vec3& start, const vec3& angles);
};

singleton_feature(melee, c_melee);