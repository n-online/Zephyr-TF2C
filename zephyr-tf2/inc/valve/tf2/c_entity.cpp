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
	using get_friends_fn = void* (__cdecl*)();
	using has_friend_fn = bool(__cdecl*)(void*, unsigned long long, int);

	constexpr int friend_flag_immediate = 0x04;              // k_EFriendFlagImmediate
	constexpr unsigned long long steamid64_base = 76561197960265728ull; // individual account, public universe

	static get_friends_fn get_friends = nullptr;
	static has_friend_fn has_friend = nullptr;

	if (!get_friends || !has_friend)
	{
		HMODULE steam_api = GetModuleHandleA("steam_api64.dll");

		if (!steam_api)
			return false;

		get_friends = reinterpret_cast<get_friends_fn>(GetProcAddress(steam_api, "SteamAPI_SteamFriends_v017"));
		has_friend = reinterpret_cast<has_friend_fn>(GetProcAddress(steam_api, "SteamAPI_ISteamFriends_HasFriend"));

		if (!get_friends || !has_friend)
			return false;
	}

	player_info_t info{};

	if (!g_tf2.engine_client || !g_tf2.engine_client->get_player_info(entidx(), &info))
		return false;

	if (info.fakeplayer || info.friendsID == 0)
		return false;

	void* friends = get_friends();

	if (!friends)
		return false;

	return has_friend(friends, steamid64_base + info.friendsID, friend_flag_immediate);
}

float c_entity::calculate_max_speed(bool ignore_special_ability)
{
	using fn = float(__fastcall*)(void*, bool);
	if (!g_sigs->tf_calculate_max_speed)
		return 0.f;
	return reinterpret_cast<fn>(g_sigs->tf_calculate_max_speed)(this, ignore_special_ability);
}