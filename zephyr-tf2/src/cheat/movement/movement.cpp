#include "movement.h"

void c_movement::run(c_user_cmd* cmd) {
    // might fail while uninjecting/injecting, so we check if g_entities is working before we check if they're dead
    // tbh tho i think its just a crash from me injecting too early, like when the console is still open and i inject before it's closed
    if (!g_entities)
        return;

    if (g_entities->local_player->is_dead())
        return;

    bunnyhop(g_entities->local_player, cmd);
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
