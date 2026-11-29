#pragma once

// perhaps i could jam these into one big file for faster compile times
// but i feel like that makes it more pated, so i'm not going to worry for now
#include "client_networkable.h"
#include "client_renderable.h"
#include "client_thinkable.h"

class c_mouth_info;
struct spatialization_info_t;

class i_client_entity : public i_client_unknown,
    public i_client_renderable,
    public i_client_networkable,
    public i_client_thinkable {
public:
    virtual void                    release(void) = 0;
    virtual const Vector& get_abs_origin(void) const = 0;
    virtual const QAngle& get_abs_angles(void) const = 0;
    virtual c_mouth_info* get_mouth(void) = 0;
    virtual bool                    get_sound_spatialization(spatialization_info_t& info) = 0;

    template <typename T> inline T* as() { return reinterpret_cast<T*>(this); }
};