#pragma once
#include "c_entity.h"

class c_game_trace;
class i_physics_surface_props;
enum player_anim;

enum soundlevel_t
{
	SNDLVL_NONE = 0,
	SNDLVL_20dB = 20,
	SNDLVL_25dB = 25,
	SNDLVL_30dB = 30,
	SNDLVL_35dB = 35,
	SNDLVL_40dB = 40,
	SNDLVL_45dB = 45,
	SNDLVL_50dB = 50,
	SNDLVL_55dB = 55,
	SNDLVL_IDLE = 60,
	SNDLVL_60dB = 60,
	SNDLVL_65dB = 65,
	SNDLVL_STATIC = 66,
	SNDLVL_70dB = 70,
	SNDLVL_NORM = 75,
	SNDLVL_75dB = 75,
	SNDLVL_80dB = 80,
	SNDLVL_TALKING = 80,
	SNDLVL_85dB = 85,
	SNDLVL_90dB = 90,
	SNDLVL_95dB = 95,
	SNDLVL_100dB = 100,
	SNDLVL_105dB = 105,
	SNDLVL_110dB = 110,
	SNDLVL_120dB = 120,
	SNDLVL_130dB = 130,
	SNDLVL_GUNFIRE = 140,
	SNDLVL_140dB = 140,
	SNDLVL_150dB = 150,
	SNDLVL_180dB = 180
};

enum
{
	wl_not_in_water = 0,
	wl_feet,
	wl_waist,
	wl_eyes
};

typedef c_base_handle entity_handle_t;

#define INVALID_ENTITY_HANDLE INVALID_EHANDLE_INDEX

class i_move_helper
{
public:
	virtual	char const* get_name(entity_handle_t handle) const = 0;
	virtual void reset_touch_list(void) = 0;
	virtual bool add_to_touched(const c_game_trace& tr, const Vector& impactvelocity) = 0;
	virtual void process_impacts(void) = 0;
	virtual void con_nprintf(int idx, char const* fmt, ...) = 0;
	virtual void start_sound(const Vector& origin, int channel, char const* sample, float volume, soundlevel_t soundlevel, int f_flags, int pitch) = 0;
	virtual void start_sound(const Vector& origin, const char* soundname) = 0;
	virtual void playback_event_full(int flags, int clientindex, unsigned short eventindex, float delay, Vector& origin, Vector& angles, float fparam1, float fparam2, int iparam1, int iparam2, int bparam1, int bparam2) = 0;
	virtual bool player_falling_damage(void) = 0;
	virtual void player_set_animation(player_anim anim) = 0;
	virtual i_physics_surface_props* get_surface_props(void) = 0;
	virtual bool is_world_entity(const c_base_handle& handle) = 0;

	inline c_entity* get_host()
	{
		return *reinterpret_cast<c_entity**>(uintptr_t(this) + 40);
	}

	inline void set_host(c_entity* p_host)
	{
		*reinterpret_cast<c_entity**>(uintptr_t(this) + 40) = p_host;
	}

protected:
	virtual ~i_move_helper() {}
};