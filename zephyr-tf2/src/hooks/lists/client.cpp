#include "../hooks.h"

#include "../../cheat/engine_prediction/engine_prediction.h"
#include "../../cheat/automations/automations.h"
#include "../../cheat/projectile/projectile.h"
#include "../../cheat/movement/movement.h"
#include "../../cheat/visuals/esp/esp.h"
#include "../../cheat/visuals/glow/glow.h"
#include "../../cheat/visuals/chams/chams.h"
#include "../../cheat/hitscan/hitscan.h"
#include "../../cheat/melee/melee.h"
#include "../../gui/gui.h"

SafetyHookInline c_move{}, fsn{}, cr_move{}, cv{}, dpse{};

void __fastcall hooks::client::cl_move(void* this_ptr, float accumulated_extra_samples, bool final_tick)
{
    // todo: rebuild
    // https://github.com/OthmanAba/TeamFortress2/blob/1b81dded673d49adebf4d0958e52236ecc28a956/tf2_src/engine/cl_main.cpp#L2119
    c_move.call<void>(accumulated_extra_samples, final_tick);
}

void __fastcall hooks::client::frame_stage_notify(void* this_ptr, frame_stage stage)
{
    fsn.thiscall<void>(this_ptr, stage);

    switch (stage) {
    case FRAME_UNDEFINED:
    case FRAME_START:
    case FRAME_NET_UPDATE_START:
    case FRAME_NET_UPDATE_POSTDATAUPDATE_START:
        break;
    case FRAME_NET_UPDATE_POSTDATAUPDATE_END: {
        g_entities->update();
        break;
    }
    case FRAME_NET_UPDATE_END:
        break;
    case FRAME_RENDER_START: {
        f::chams.update();

        if (!ctx->screen_width || !ctx->screen_height)
            break;

        ctx->set_render_state(g_vars->gui.optimized_rendering);

        gui::debug->draw();
        f::esp.render();

        g_draw->flush();
        break;
    }
    case FRAME_RENDER_END:
    default:
        break;
    }
}

bool __fastcall hooks::client::create_move(void* this_ptr, float sample_time, c_user_cmd* cmd)
{
    const auto result = cr_move.thiscall<bool>(this_ptr, sample_time, cmd);

    if (!cmd->command_number)
        return result;

    if (result) {
        g_tf2.engine_client->set_view_angles(cmd->viewangles);
    }

    bool* send_packet = reinterpret_cast<bool*>(uintptr_t(_AddressOfReturnAddress()) + 0x138);

    f::movement.run(cmd);

    f::projectile.pre_prediction(cmd);
    f::engine_prediction.start(cmd);

    f::hitscan.run(cmd);
    f::projectile.run(cmd);
    f::melee.run(cmd);

    f::automations.run(cmd);

    f::engine_prediction.end();

    //*send_packet = false;

    // sv_maxusrcmdprocessticks is 8 on this mod :(
    if (g_tf2.client_state->choked_commands >= 8)
        *send_packet = true;

    return false;
}

void __fastcall hooks::client::calc_view(void* this_ptr, vec3& eye_origin, QAngle& eye_angles, float& z_near, float& z_far, float& fov)
{
    if (!g_vars->removals.no_punch) {
        cv.thiscall<void>(this_ptr, &eye_origin, &eye_angles, &z_near, &z_far, &fov);
        return;
    }

    auto player = reinterpret_cast<c_entity*>(this_ptr);
    const vec3 punch = player->m_punch_angle();
    player->m_punch_angle() = vec3(0.f);
    cv.thiscall<void>(this_ptr, &eye_origin, &eye_angles, &z_near, &z_far, &fov);
    player->m_punch_angle() = punch;
}

bool __fastcall hooks::client::do_post_screen_space_effects(void* this_ptr, const void* setup)
{
    const bool result = dpse.thiscall<bool>(this_ptr, setup);

    f::glow.render();

    return result;
}

void hooks::client::startup() {
    cr_move = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.client_mode, 21), create_move);
    dpse = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.client_mode, 41), do_post_screen_space_effects);
    fsn = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.hl_client, 35), frame_stage_notify);
    c_move = safetyhook::create_inline(reinterpret_cast<void*>(memory::find_pattern<uptr>("engine.dll", "40 55 53 48 8D AC 24 ? ? ? ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 83 3D")), reinterpret_cast<void*>(&hooks::client::cl_move));
    cv = safetyhook::create_inline(reinterpret_cast<void*>(g_sigs->c_base_player_calc_view), reinterpret_cast<void*>(&hooks::client::calc_view));
}

void hooks::client::shutdown() {
    c_move = {};
    fsn = {};
    cr_move = {};
    cv = {};
    dpse = {};
}