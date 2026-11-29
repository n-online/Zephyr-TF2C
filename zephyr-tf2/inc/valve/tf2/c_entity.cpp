#include "c_entity.h"

#include "../link.h"

int c_entity::get_ammo_count(int ammo_type)
{
    constexpr int max_ammo_slots = 32;

    static int offset = netvars->get_netvar("DT_BasePlayer", "m_iAmmo");

    if (!offset || ammo_type < 0 || ammo_type >= max_ammo_slots)
        return 0;

    return reinterpret_cast<int*>(reinterpret_cast<uptr>(this) + offset)[ammo_type];
}

bool c_entity::is_friend()
{
	using fn = bool(__fastcall*)(void*, void*);
	if (!g_sigs->c_base_player_is_friend)
		return false;
	return reinterpret_cast<fn>(g_sigs->c_base_player_is_friend)(this, this);
}

float c_entity::calculate_max_speed(bool ignore_special_ability)
{
	using fn = float(__fastcall*)(void*, bool);
	if (!g_sigs->tf_calculate_max_speed)
		return 0.f;
	return reinterpret_cast<fn>(g_sigs->tf_calculate_max_speed)(this, ignore_special_ability);
}