#pragma once

#include "../memory.h"

class c_input_system {
public:
    void reset_input_state() {
        memory::find_vfunc<void(__thiscall*)(void*)>(this, 25u)(this);
    }
};