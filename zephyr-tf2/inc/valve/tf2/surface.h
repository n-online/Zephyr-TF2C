#include "../memory.h"

class c_surface {
public:
    void unlock_cursor() {
        memory::find_vfunc<void(*)(void*)>(this, 61u)(this);
    }
    void play_sound(const char* name) {
        memory::find_vfunc<void(*)(void*, const char*)>(this, 78u)(this, name);
    }
};

typedef unsigned int vpanel;

enum vgui_panel_t
{
    PANEL_ROOT = 0,
    PANEL_GAMEUIDLL,
    PANEL_CLIENTDLL,
    PANEL_TOOLS,
    PANEL_INGAMESCREENS,
    PANEL_GAMEDLL,
    PANEL_CLIENTDLL_TOOLS
};

class i_engine_vgui
{
public:
    virtual ~i_engine_vgui() = default;
    virtual vpanel get_panel(vgui_panel_t type) = 0;
    virtual bool is_game_ui_visible() = 0;
};