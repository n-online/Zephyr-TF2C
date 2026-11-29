#include "../hooks.h"

SafetyHookInline death_notice_retire{}, death_notice_fire{};

void __fastcall hooks::death_notice::retire_death_notices(void* this_ptr)
{
    if (!g_vars->killfeed.preserve)
    {
        death_notice_retire.call<void>(this_ptr);
        return;
    }

    auto* hud = static_cast<std::uint8_t*>(this_ptr);
    auto* notices = *reinterpret_cast<std::uint8_t**>(hud + 0x290);
    auto& count = *reinterpret_cast<int*>(hud + 0x2a0);

    if (!notices || count <= 0)
        return;

    const int local_player = g_tf2.engine_client->get_local_player();
    player_info_t info{};

    if (local_player <= 0 || !g_tf2.engine_client->get_player_info(local_player, &info))
        return;

    const float current_time = g_tf2.global_vars->curtime;

    for (int i = count - 1; i >= 0; --i)
    {
        auto* notice = notices + i * 0x1f8;

        const int killer = *reinterpret_cast<int*>(notice + 0x1e4);
        const int victim = *reinterpret_cast<int*>(notice + 0x1e8);
        const float created = *reinterpret_cast<float*>(notice + 0x1dc);

        if (victim == info.userID)
        {
            count = 0;
            return;
        }

        const bool local_kill = killer == info.userID;
        const bool expired = current_time - created >= 6.f;

        if (!local_kill && expired)
        {
            const int remaining = count - i - 1;

            if (remaining > 0)
                std::memmove(notice, notice + 0x1f8, remaining * 0x1f8);

            --count;
        }
    }
}

void __fastcall hooks::death_notice::fire_game_event(void* this_ptr, i_game_event* event)
{
    if (event && std::strcmp(event->get_name(), "player_death") == 0)
    {
        const int local_player = g_tf2.engine_client->get_local_player();

        player_info_t info{};

        if (local_player > 0 &&
            g_tf2.engine_client->get_player_info(local_player, &info) &&
            event->get_int("attacker") == info.userID)
        {
            int damagebits = event->get_int("damagebits");
            int death_flags = event->get_int("death_flags");

            switch (g_vars->killfeed.icon)
            {
            case 1: event->set_string("weapon", "saw_kill"); break;
            case 2: event->set_string("weapon", "pumpkindeath"); break;
            case 3: event->set_string("weapon", "armageddon"); break;
            case 4: event->set_string("weapon", "vehicle"); break;
            case 5: event->set_string("weapon", "world"); break;
            case 6: event->set_string("weapon", "saxxy"); break;
            }

            // maybe better way to do this 
            switch (g_vars->killfeed.overlays)
            {
            case 1: death_flags |= 0x0400; break;
            case 2: damagebits |= (1 << 20); break;
            }

            switch (g_vars->killfeed.domination)
            {
            case 1: death_flags |= 1; break;
            case 2: death_flags |= 6; break;
            case 3: death_flags |= 5; break;
            }

            event->set_int("damagebits", damagebits);
            event->set_int("death_flags", death_flags);
        }
    }

    death_notice_fire.call<void>(this_ptr, event);
}

void hooks::death_notice::startup() {
    death_notice_retire = safetyhook::create_inline(reinterpret_cast<void*>(memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC 20 48 8D B1 ? ? ? ? 48 8B F9 8B 1E")), reinterpret_cast<void*>(&hooks::death_notice::retire_death_notices));
    death_notice_fire = safetyhook::create_inline(reinterpret_cast<void*>(memory::find_pattern<uptr>("client.dll", "4C 8B DC 56 41 56 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ?")), reinterpret_cast<void*>(&hooks::death_notice::fire_game_event));
}

void hooks::death_notice::shutdown() {
    death_notice_retire = {};
    death_notice_fire = {};
}