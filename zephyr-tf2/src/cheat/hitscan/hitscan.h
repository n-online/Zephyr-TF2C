#pragma once

#include "../../inc/link.h"

struct hitscan_target_t
{
    c_entity* entity = nullptr;
    int hitbox = -1;
    vec3 position{};
    float fov = 0.0f;
};

class c_hitscan
{
public:
    void run(c_user_cmd* cmd);

private:
    std::vector<hitscan_target_t> get_targets(c_entity* local);
    bool handle_entity(c_entity* local, c_entity* target, bool is_player, hitscan_target_t& out);

    int get_best_hitbox(c_entity* target);
    bool is_visible(c_entity* local, c_entity* target, const vec3& end);
};

singleton_feature(hitscan, c_hitscan);