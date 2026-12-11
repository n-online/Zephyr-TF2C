#include "../hooks.h"

#include <chrono>
#include <shared_mutex>
#include <thread>

#include "../../gui/gui.h"

std::once_flag init;

SafetyHookInline dx{};

HRESULT WINAPI hooks::directx::present(IDirect3DDevice9* device, const RECT* src, const RECT* dest, HWND window,
    const RGNDATA* dirty) {
    std::call_once(init, [&] {
        D3DDEVICE_CREATION_PARAMETERS params;
        device->GetCreationParameters(&params);
        drawsystem->initialize(device, params.hFocusWindow);

        g_tf2.engine_client->get_screen_size(ctx->screen_width, ctx->screen_height);
        });

    drawsystem->start_paint(device);
    {
        auto* list = ImGui::GetBackgroundDrawList();
        g_draw->paint_traverse(list);
        if (GetAsyncKeyState(VK_INSERT) & 1)
            ctx->menu_open = !ctx->menu_open;

        if (ctx->menu_open) {
            gui::mainmenu->draw();
            ctx->cursor_status.store(ImGui::GetMouseCursor()); // einstein type shit right here
        }
    }
    drawsystem->finish_paint(device);

    return dx.stdcall<HRESULT>(device, src, dest, window, dirty);
}

void hooks::directx::startup() {
    // maybe this shouldn't be in g_sigs?
    if (!g_sigs->d3d_device)
        return;

    while (!*g_sigs->d3d_device)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

    dx = safetyhook::create_inline(memory::vfunc_ptr(*g_sigs->d3d_device, 17), reinterpret_cast<void*>(present));
}

void hooks::directx::shutdown() {
    dx = {};
}