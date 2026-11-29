#include "../hooks.h"

SafetyHookInline s_cursor{}, l_cursor{};

void __fastcall hooks::surface::set_cursor(void* this_ptr, unsigned long cursor)
{
    if (ctx->menu_open) {
        auto cur = ctx->cursor_status.load();
        switch (cur) {
        case 0: cursor = 2; break;
        case 1: cursor = 3; break;
        case 2: cursor = 12; break;
        case 3: cursor = 11; break;
        case 4: cursor = 10; break;
        case 5: cursor = 9; break;
        case 6: cursor = 8; break;
        case 7: cursor = 14; break;
        case 8: cursor = 13; break;
        default: break;
        }
        return s_cursor.thiscall<void>(this_ptr, cursor);
    }
    s_cursor.thiscall<void>(this_ptr, cursor);
}

void __fastcall hooks::surface::lock_cursor(void* this_ptr)
{
    if (ctx->menu_open) {
        g_tf2.surface->unlock_cursor();
    }
    else {
        l_cursor.thiscall<void>(this_ptr);
    }
}

void hooks::surface::startup()
{
    s_cursor = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.surface, 51), set_cursor);
    l_cursor = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.surface, 62), lock_cursor);
}

void hooks::surface::shutdown()
{
    s_cursor = {};
    l_cursor = {};
}