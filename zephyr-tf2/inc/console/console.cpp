#include "console.h"

#include <Windows.h>
#include <cstdarg>
#include <cstdio>
#include <utility>

auto c_console::print(icon_type kind, const char* fmt, ...) noexcept -> void
{
    if (!is_open || !fmt || !*fmt)
        return;

    char body[512];

    va_list args;
    va_start(args, fmt);
    const int len = vsnprintf(body, sizeof(body) - 1, fmt, args);
    va_end(args);

    if (len < 0)
        return;

    const DWORD size = len < static_cast<int>(sizeof(body) - 1) ? static_cast<DWORD>(len) : static_cast<DWORD>(sizeof(body) - 2);
    body[size] = '\n';

    const char mark = icon(kind);
    DWORD      written{};

    set_color(kind);
    WriteConsoleA(out, "[", 1, &written, nullptr);

    set_color(icon_type::CON_TEXT);
    WriteConsoleA(out, &mark, 1, &written, nullptr);

    set_color(kind);
    WriteConsoleA(out, "] ", 2, &written, nullptr);

    set_color(icon_type::CON_TEXT);
    WriteConsoleA(out, body, size + 1, &written, nullptr);
}

auto c_console::spawn(const char* window_title) noexcept -> void
{
#if defined(_DEBUG) || defined(DebugAVX2)

    if (is_open || !AllocConsole())
        return;

    FILE* f{};

    freopen_s(&f, "CONIN$", "r", stdin);
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONOUT$", "w", stderr);

    SetConsoleTitleA(window_title);

    out = GetStdHandle(STD_OUTPUT_HANDLE);
    is_open = true;

#endif
}

auto c_console::kill() noexcept -> void
{
    if (!is_open)
        return;

    HWND console = GetConsoleWindow();

    FreeConsole();
    PostMessageA(console, WM_QUIT, 0, 0);

    out = nullptr;
    is_open = false;
}

auto c_console::get_visible() const noexcept -> bool
{
    return is_open;
}

auto c_console::icon(icon_type kind) noexcept -> char
{
    // it's a little redundant to have multiple types with the same icon
    // but i guess it's fine for now, i'll recode this file later most likely
    switch (kind)
    {
    case icon_type::CON_OK:
        return '+';
    case icon_type::CON_STAGE:
    case icon_type::CON_WARN:
    case icon_type::CON_DEBUG:
        return '!';
    case icon_type::CON_ERROR:
        return 'X';
    case icon_type::CON_TEXT:
    case icon_type::CON_TEXT_DIM:
    case icon_type::CON_UNKNOWN:
        return '?';
    }
    std::unreachable();
}

auto c_console::set_color(icon_type color) const noexcept -> void
{
    SetConsoleTextAttribute(out, static_cast<WORD>(color));
}