#pragma once

#include "c_animating.h"
#include "definitions.h"

class c_tf_weapon_info;

class c_base_combat_weapon : public c_base_animating
{
public:
	netvar(m_clip1, int, "DT_BaseCombatWeapon", "m_iClip1");
	netvar(m_clip2, int, "DT_BaseCombatWeapon", "m_iClip2");
	netvar(m_primary_ammo_type, int, "DT_BaseCombatWeapon", "m_iPrimaryAmmoType");
	netvar(m_secondary_ammo_type, int, "DT_BaseCombatWeapon", "m_iSecondaryAmmoType");
	netvar(m_view_model_index, int, "DT_BaseCombatWeapon", "m_nViewModelIndex");
	netvar(m_flip_view_model, bool, "DT_BaseCombatWeapon", "m_bFlipViewModel");
	netvar(m_next_primary_attack, float, "DT_BaseCombatWeapon", "m_flNextPrimaryAttack");
	netvar(m_next_secondary_attack, float, "DT_BaseCombatWeapon", "m_flNextSecondaryAttack");
	netvar(m_next_think_tick, int, "DT_BaseCombatWeapon", "m_nNextThinkTick");
	netvar(m_time_weapon_idle, float, "DT_BaseCombatWeapon", "m_flTimeWeaponIdle");
	netvar(m_i_view_model_index, int, "DT_BaseCombatWeapon", "m_iViewModelIndex");
	netvar(m_world_model_index, int, "DT_BaseCombatWeapon", "m_iWorldModelIndex");
	netvar(m_state, int, "DT_BaseCombatWeapon", "m_iState");
	netvar(m_owner, c_base_handle, "DT_BaseCombatWeapon", "m_hOwner");

	bool has_ammo();

	bool& m_in_reload()
	{
		static int offset = netvars->get_netvar("DT_BaseCombatWeapon", "m_flTimeWeaponIdle") + 4;
		return *reinterpret_cast<bool*>(reinterpret_cast<uptr>(this) + offset);
	}
};

class c_weapon : public c_base_combat_weapon
{
public:
	netvar(m_lowered, bool, "DT_TFWeaponBase", "m_bLowered");
	netvar(m_reload_mode, int, "DT_TFWeaponBase", "m_iReloadMode");
	netvar(m_reset_parity, bool, "DT_TFWeaponBase", "m_bResetParity");
	netvar(m_reloaded_through_anim_event, bool, "DT_TFWeaponBase", "m_bReloadedThroughAnimEvent");
	netvar(m_disguise_weapon, bool, "DT_TFWeaponBase", "m_bDisguiseWeapon");
	netvar(m_last_crit_check_time, float, "DT_TFWeaponBase", "m_flLastCritCheckTime");
	netvar(m_reload_prior_next_fire, float, "DT_TFWeaponBase", "m_flReloadPriorNextFire");
	netvar(m_last_fire_time, float, "DT_TFWeaponBase", "m_flLastFireTime");
	netvar(m_effect_bar_regen_time, float, "DT_TFWeaponBase", "m_flEffectBarRegenTime");
	netvar(m_observed_crit_chance, float, "DT_TFWeaponBase", "m_flObservedCritChance");
	netvar(m_energy, float, "DT_TFWeaponBase", "m_flEnergy");
	netvar(m_extra_wearable, c_base_handle, "DT_TFWeaponBase", "m_hExtraWearable");
	netvar(m_extra_wearable_viewmodel, c_base_handle, "DT_TFWeaponBase", "m_hExtraWearableViewModel");
	netvar(m_being_repurposed_for_taunt, bool, "DT_TFWeaponBase", "m_bBeingRepurposedForTaunt");
	netvar(m_kill_combo_class, int, "DT_TFWeaponBase", "m_nKillComboClass");
	netvar(m_kill_combo_count, int, "DT_TFWeaponBase", "m_nKillComboCount");
	netvar(m_inspect_anim_end_time, float, "DT_TFWeaponBase", "m_flInspectAnimEndTime");
	netvar(m_inspect_stage, int, "DT_TFWeaponBase", "m_nInspectStage");
	netvar(m_consecutive_shots, int, "DT_TFWeaponBase", "m_iConsecutiveShots");
	netvar(m_item_definition_index, int, "DT_EconEntity", "m_iItemDefinitionIndex");

	int get_slot()
	{
		return memory::find_vfunc<int(__fastcall*)(void*)>(this, 343)(this);
	}

	int get_weapon_id()
	{
		return memory::find_vfunc<int(__fastcall*)(void*)>(this, 409)(this);
	}

	int get_damage_type()
	{
		return memory::find_vfunc<int(__fastcall*)(void*)>(this, 410)(this);
	}

	float get_swing_range()
	{
		// is this right?
		return get_weapon_id() == TF_WEAPON_SWORD ? 72.0f : 48.0f;
	}

	float& m_fl_smack_time()
	{
		static int offset = netvars->get_netvar("DT_TFWeaponBase", "m_nInspectStage") + 28;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	int get_item_definition_index()
	{
		static int offset = netvars->get_netvar("DT_EconEntity", "m_iItemDefinitionIndex");

		if (!offset)
			return 0;

		return *reinterpret_cast<int*>(reinterpret_cast<uptr>(this) + offset);
	}

	float get_charge_begin_time()
	{
		static int pipebomb = netvars->get_netvar("DT_WeaponPipebombLauncher", "m_flChargeBeginTime");
		static int bow = netvars->get_netvar("DT_WeaponCompoundBow", "m_flChargeBeginTime");

		const int offset = get_weapon_id() == TF_WEAPON_COMPOUND_BOW ? bow : pipebomb;

		if (!offset)
			return 0.0f;

		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	bool can_fire_critical_shot(c_entity* owner, bool is_headshot = false);
	bool can_head_shot(c_entity* owner);
	bool can_primary_attack(c_entity* owner);
	bool can_secondary_attack(c_entity* owner);

	c_tf_weapon_info* get_weapon_info();

	bool is_energy_weapon()
	{
		return memory::find_vfunc<bool(__fastcall*)(void*)>(this, 481)(this);
	}

	bool has_primary_ammo_for_shot();
	bool is_reloading();

	int& m_i_current_seed()
	{
		static int offset = netvars->get_netvar("DT_TFWeaponBase", "m_flLastCritCheckTime") + 8;
		return *reinterpret_cast<int*>(reinterpret_cast<uptr>(this) + offset);
	}

	void get_projectile_fire_setup(void* player, vec3 offset, vec3* src, QAngle* ang_forward, bool hit_teammates = true, float end_dist = 2000.0f)
	{
		using fn = void(__fastcall*)(
			c_weapon*, void*, vec3, vec3*, QAngle*, bool, float);

		memory::find_vfunc<fn>(this, 402)(
			this, player, offset, src, ang_forward, hit_teammates, end_dist);
	}

	float get_projectile_speed()
	{
		return memory::find_vfunc<float(__fastcall*)(void*)>(this, 526)(this);
	}

	float get_projectile_gravity()
	{
		return memory::find_vfunc<float(__fastcall*)(void*)>(this, 527)(this);
	}

	bool has_charge_interface()
	{
		const int id = get_weapon_id();
		return id == TF_WEAPON_COMPOUND_BOW || id == TF_WEAPON_PIPEBOMBLAUNCHER;
	}

	float get_charge_begin()
	{
		void* charge = reinterpret_cast<void*>(reinterpret_cast<uptr>(this) + 0x12A8);
		return memory::find_vfunc<float(__fastcall*)(void*)>(charge, 2)(charge);
	}

	float get_charge_max_time()
	{
		void* charge = reinterpret_cast<void*>(reinterpret_cast<uptr>(this) + 0x12A8);
		return memory::find_vfunc<float(__fastcall*)(void*)>(charge, 3)(charge);
	}

	void get_spread_angles(vec3& out);
	void update_all_viewmodel_addons();

	float apply_fire_delay(float delay)
	{
		return memory::find_vfunc<float(__fastcall*)(void*, float)>(
			this, 410)(this, delay);
	}

	bool calc_is_attack_critical_helper_melee();
	bool calc_is_attack_critical_helper();

	c_base_animating* get_appropriate_world_or_view_model();
	float get_weapon_spread();

	bool is_melee_weapon();
	bool is_projectile_weapon();
	bool is_hitscan_weapon();
};

class c_grenade
{
public:
	netvar(m_damage, float, "DT_BaseGrenade", "m_flDamage");
	netvar(m_damage_radius, float, "DT_BaseGrenade", "m_DmgRadius");
	netvar(m_is_live, bool, "DT_BaseGrenade", "m_bIsLive");
	netvar(m_thrower, unsigned int, "DT_BaseGrenade", "m_hThrower");
	netvar(m_velocity, Vector, "DT_BaseGrenade", "m_vecVelocity");
	netvar(m_flags, int, "DT_BaseGrenade", "m_fFlags");
};

class c_pipe_grenade
{
public:
	netvar(m_touched, bool, "DT_TFGrenadePipebombProjectile", "m_bTouched");
	netvar(m_type, int, "DT_TFGrenadePipebombProjectile", "m_iType");
	netvar(m_launcher, unsigned int, "DT_TFGrenadePipebombProjectile", "m_hLauncher"); 
	// this is for the scottish resistance which doesn't exist on tf2c
	//netvar(m_defensive_bomb, int, "DT_TFGrenadePipebombProjectile", "m_bDefensiveBomb");

	// mite be wrong but its chill
	float m_creation_time()
	{
		static int offset = netvars->get_netvar("DT_TFGrenadePipebombProjectile", "m_iType") + 4;
		return *reinterpret_cast<float *>(reinterpret_cast<std::uintptr_t>(this) + offset);
	}
};