#include "debug.h"

void c_debug::draw()
{
#if defined(_DEBUG) || defined(DebugAVX2)
    c_entity* local = g_entities->local_player;

    if (!local)
        return;

    g_draw->string(fonts::FONT_INTER_MENU, 15, 30, true, e_text_align::TEXT_LEFT, ImColor(255, 255, 255, 255), "tickbase = {}", local->m_tickbase());

    g_draw->string(fonts::FONT_INTER_MENU, 15, 45, true, e_text_align::TEXT_LEFT, ImColor(255, 255, 255, 255), "tickcount = {}", g_tf2.global_vars->tick_count);
    g_draw->string(fonts::FONT_INTER_MENU, 15, 60, true, e_text_align::TEXT_LEFT, ImColor(255, 255, 255, 255), "curtime = {}", g_tf2.global_vars->curtime);
#endif
}