#include "c_weapon.h"

#include "../link.h"

bool c_weapon::can_fire_critical_shot(c_entity* owner, bool is_headshot)
{
	if (!owner)
		return false;

	int& fov = owner->m_fov();
	int fov_backup = fov;

	fov = 70;

	bool result = memory::find_vfunc<bool(__fastcall*)(void*, bool, void*)>(
		this, 428)(this, is_headshot, nullptr);

	fov = fov_backup;

	return result;
}

bool c_weapon::can_head_shot(c_entity* owner)
{
	return owner && (get_damage_type() & DMG_USE_HITLOCATIONS) && can_fire_critical_shot(owner, true);
}

bool c_weapon::can_primary_attack(c_entity* owner)
{
	if (!owner)
		return false;

	float cur_time = static_cast<float>(owner->m_tickbase()) * g_tf2.global_vars->interval_per_tick;

	return m_next_primary_attack() <= cur_time && owner->m_next_attack() <= cur_time;
}

bool c_weapon::can_secondary_attack(c_entity* owner)
{
	if (!owner)
		return false;

	float cur_time = static_cast<float>(owner->m_tickbase()) * g_tf2.global_vars->interval_per_tick;

	return m_next_secondary_attack() <= cur_time && owner->m_next_attack() <= cur_time;
}

c_tf_weapon_info* c_weapon::get_weapon_info()
{
	static int offset =
		netvars->get_netvar("DT_TFWeaponBase", "m_flEffectBarRegenTime") + 16;

	return *reinterpret_cast<c_tf_weapon_info**>(reinterpret_cast<uptr>(this) + offset);
}

bool c_weapon::has_primary_ammo_for_shot()
{
	if (is_energy_weapon())
		return m_energy() > 0.0f;

	const int clip1 = m_clip1();

	if (clip1 > 0)
		return true;

	if (clip1 != -1)
		return false;

	auto owner = g_tf2.entity_list->get_client_entity_from_handle(m_owner_entity());
	auto player = owner ? static_cast<c_entity*>(owner) : g_entities->local_player;

	if (!player)
		return false;

	const int ammo_count = player->get_ammo_count(m_primary_ammo_type());

	if (m_item_definition_index() == Engi_m_TheWidowmaker)
		return ammo_count > 29;

	return ammo_count > 0;
}

bool c_weapon::is_reloading()
{
	return m_in_reload() || m_reload_mode() != 0;
}

void c_weapon::get_spread_angles(vec3& out)
{
	using fn = void(__fastcall*)(void*, vec3&);

	reinterpret_cast<fn>(g_sigs->c_weapon_get_spread_angles)(this, out);
}

void c_weapon::update_all_viewmodel_addons()
{
	using fn = void(__fastcall*)(void*);

	reinterpret_cast<fn>(g_sigs->c_weapon_update_all_viewmodel_addons)(this);
}

bool c_weapon::calc_is_attack_critical_helper_melee()
{
	using fn = bool(__fastcall*)(void*);

	return reinterpret_cast<fn>(g_sigs->c_weapon_melee_calc_is_attack_critical_helper)(this);
}

bool c_weapon::calc_is_attack_critical_helper()
{
	using fn = bool(__fastcall*)(void*);

	return reinterpret_cast<fn>(g_sigs->c_weapon_calc_is_attack_critical_helper)(this);
}

c_base_animating* c_weapon::get_appropriate_world_or_view_model()
{
	using fn = c_base_animating * (__fastcall*)(void*);

	return reinterpret_cast<fn>(g_sigs->c_weapon_get_appropriate_world_or_view_model)(this);
}

float c_weapon::get_weapon_spread()
{
	using fn = float(__fastcall*)(void*);

	return reinterpret_cast<fn>(g_sigs->c_weapon_gun_get_weapon_spread)(this);
}

bool c_weapon::is_melee_weapon()
{
	return get_slot() == 2;
}

bool c_weapon::is_projectile_weapon()
{
	switch (get_weapon_id())
	{
	case TF_WEAPON_ROCKETLAUNCHER:
	case TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT:
	case TF_WEAPON_GRENADELAUNCHER:
	case TF_WEAPON_PIPEBOMBLAUNCHER:
	case TF_WEAPON_FLAREGUN:
	case TF_WEAPON_COMPOUND_BOW:
	case TF_WEAPON_CROSSBOW:
	case TF_WEAPON_PARTICLE_CANNON:
	case TF_WEAPON_DRG_POMSON:
	case TF_WEAPON_RAYGUN:
	case TF_WEAPON_FLAREGUN_REVENGE:
	case TF_WEAPON_CANNON:
	case TF_WEAPON_SYRINGEGUN_MEDIC:
	case TF_WEAPON_FLAME_BALL:
	case TF_WEAPON_FLAMETHROWER:
	case TF_WEAPON_SHOTGUN_BUILDING_RESCUE:
	case TF_WEAPON_TRANQ:
	case TF_WEAPON_NAILGUN:
	case TF_WEAPON_JAR:
	case TF_WEAPON_JAR_MILK:
	case TF_WEAPON_JAR_GAS:
	case TF_WEAPON_CLEAVER:
	case TF_WEAPON_GRENADE_MIRV:
	case TF_WEAPON_GRENADE_MIRV_DEMOMAN:
	case TF2C_WEAPON_BRICK:
	case TF2C_WEAPON_COILGUN:
	case TF2C_WEAPON_CYCLOPS:
	case TF2C_WEAPON_HEALLAUNCHER:
		return true;

	default:
		return false;
	}
}

bool c_weapon::is_hitscan_weapon()
{
	if (is_melee_weapon() || is_projectile_weapon())
		return false;

	switch (get_weapon_id())
	{
	case TF_WEAPON_BUILDER:
	case TF_WEAPON_ROCKETPACK:
	case TF_WEAPON_MEDIGUN:
		return false;

	// fires explosive bullets, so its damage type is DMG_BLAST instead of DMG_BULLET
	case TF2C_WEAPON_AAGUN:
		return true;

	default:
		return (get_damage_type() & (DMG_BULLET | DMG_BUCKSHOT)) != 0;
	}
}