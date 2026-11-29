#pragma once

#include "../typedefs.h"

enum class icon_type : u16
{
    CON_UNKNOWN = 5,
    CON_STAGE = 6,
    CON_TEXT = 7,
    CON_TEXT_DIM = 8,
    CON_DEBUG = 9,
    CON_OK = 10,
    CON_ERROR = 12,
    CON_WARN = 14
};

class c_console
{
public:
    auto print(icon_type kind, const char* fmt, ...) noexcept -> void;
    auto spawn(const char* window_title) noexcept -> void;
    auto kill() noexcept -> void;

    [[nodiscard]] auto get_visible() const noexcept -> bool;

private:
    static auto icon(icon_type kind) noexcept -> char;
    auto set_color(icon_type color) const noexcept -> void;

    void* out{ nullptr };
    bool  is_open{ false };
};