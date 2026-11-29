#include "movement.h"

void c_movement::run(c_user_cmd* cmd) {
    // might fail while uninjecting/injecting, so we check if g_entities is working before we check if they're dead
    // tbh tho i think its just a crash from me injecting too early, like when the console is still open and i inject before it's closed
    if (!g_entities || !g_entities->local_player || !cmd)
        return;

    if (g_entities->local_player->is_dead())
        return;

    bunnyhop(g_entities->local_player, cmd);
    auto_strafe(g_entities->local_player, cmd);

    m_last_buttons = cmd->buttons;
}

void c_movement::auto_strafe(c_entity* player, c_user_cmd* cmd) {
    constexpr int movetype_walk = 2;
    constexpr int water_level_waist = 2;

    auto& cfg = g_vars->movement;

    if (!cfg.auto_strafe || !player || !cmd)
        return;

    if (player->m_move_type_raw() != movetype_walk)
        return;

    if (player->m_water_level_raw() >= water_level_waist)
        return;

    if ((player->flags() & FL_ONGROUND) || player->has_ground_entity())
        return;

    // the tick we take off: jump was just pressed this tick
    if (!(m_last_buttons & IN_JUMP) && (cmd->buttons & IN_JUMP))
        return;

    if (!(cmd->buttons & (IN_FORWARD | IN_BACK | IN_MOVELEFT | IN_MOVERIGHT)))
        return;

    const float forward_move = cmd->forwardmove;
    const float side_move = cmd->sidemove;

    vec3 forward{}, right{};
    math::angle_vectors(vec3(cmd->viewangles.x, cmd->viewangles.y, cmd->viewangles.z), &forward, &right, nullptr);

    forward.z = 0.0f;
    right.z = 0.0f;

    if (glm::length(forward) > 0.0f)
        forward = glm::normalize(forward);

    if (glm::length(right) > 0.0f)
        right = glm::normalize(right);

    vec3 wish_dir{}, cur_dir{};
    math::vector_angles(vec3(forward.x * forward_move + right.x * side_move, forward.y * forward_move + right.y * side_move, 0.0f), wish_dir);
    math::vector_angles(player->m_velocity(), cur_dir);

    const float dir_delta = math::clamp_angle(wish_dir.y - cur_dir.y);

    if (fabsf(dir_delta) > cfg.auto_strafe_max_delta)
        return;

    const float turn_scale = 0.9f + (std::clamp)(cfg.auto_strafe_turn_scale.value, 0.0f, 1.0f) * 0.1f;
    const float rotation = ((dir_delta > 0.0f ? -90.0f : 90.0f) + dir_delta * turn_scale) * math::deg_to_rad;

    const float cos_rot = cosf(rotation);
    const float sin_rot = sinf(rotation);

    cmd->forwardmove = cos_rot * forward_move - sin_rot * side_move;
    cmd->sidemove = sin_rot * forward_move + cos_rot * side_move;
}

void c_movement::bunnyhop(c_entity* player, c_user_cmd* cmd) {
    if (!g_vars->movement.bunnyhop)
        return;

    auto& buttons = cmd->buttons;
    auto flags = player->flags();
    static bool jump_state = false;

    if (buttons & IN_JUMP) {
        if (!jump_state && !(flags & FL_ONGROUND))
            buttons &= ~IN_JUMP;

        else if (jump_state)
            jump_state = false;
    }

    else if (!jump_state)
        jump_state = true;
}
