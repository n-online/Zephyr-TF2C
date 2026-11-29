#pragma once

#include "netvars/netvars.h"
#include "definitions.h"
#include "client_entity.h"
#include "usercmd.h"

class c_entity : public i_client_entity
{
public:
	netvar(m_anim_time, float, "DT_BaseEntity", "m_flAnimTime");
	netvar(m_simulation_time, float, "DT_BaseEntity", "m_flSimulationTime");
	netvar(m_interpolation_frame, int, "DT_BaseEntity", "m_ubInterpolationFrame");
	netvar(m_origin, vec3, "DT_BaseEntity", "m_vecOrigin");
	netvar(m_rotation, vec3, "DT_BaseEntity", "m_angRotation");
	netvar(m_model_index, int, "DT_BaseEntity", "m_nModelIndex");
	netvar(m_effects, int, "DT_BaseEntity", "m_fEffects");
	netvar(m_render_mode, int, "DT_BaseEntity", "m_nRenderMode");
	netvar(m_render_fx, int, "DT_BaseEntity", "m_nRenderFX");
	//netvar(m_color_render, x, "DT_BaseEntity", "m_clrRender"); // do we need this?
	netvar(m_team_num, int, "DT_BaseEntity", "m_iTeamNum");
	netvar(m_collision_group, int, "DT_BaseEntity", "m_CollisionGroup");
	netvar(m_elasticity, float, "DT_BaseEntity", "m_flElasticity");
	netvar(m_shadow_cast_distance, float, "DT_BaseEntity", "m_flShadowCastDistance");
	netvar(m_owner_entity, c_base_handle, "DT_BaseEntity", "m_hOwnerEntity");
	netvar(m_effect_entity, c_base_handle, "DT_BaseEntity", "m_hEffectEntity");
	netvar(m_move_parent, int, "DT_BaseEntity", "moveparent");
	netvar(m_parent_attachment, int, "DT_BaseEntity", "m_iParentAttachment");
	netvar(m_collision, void*, "DT_BaseEntity", "m_Collision");
	netvar(m_mins_pre_scaled, vec3, "DT_BaseEntity", "m_vecMinsPreScaled");
	netvar(m_maxs_pre_scaled, vec3, "DT_BaseEntity", "m_vecMaxsPreScaled");
	netvar(m_mins, vec3, "DT_BaseEntity", "m_vecMins");
	netvar(m_maxs, vec3, "DT_BaseEntity", "m_vecMaxs");
	netvar(m_solid_type, int, "DT_BaseEntity", "m_nSolidType");
	netvar(m_solid_flags, int, "DT_BaseEntity", "m_usSolidFlags");
	netvar(m_surround_type, int, "DT_BaseEntity", "m_nSurroundType");
	netvar(m_trigger_bloat, int, "DT_BaseEntity", "m_triggerBloat");
	netvar(m_uniform_trigger_bloat, bool, "DT_BaseEntity", "m_bUniformTriggerBloat");
	netvar(m_specified_surrounding_mins_pre_scaled, vec3, "DT_BaseEntity", "m_vecSpecifiedSurroundingMinsPreScaled");
	netvar(m_specified_surrounding_maxs_pre_scaled, vec3, "DT_BaseEntity", "m_vecSpecifiedSurroundingMaxsPreScaled");
	netvar(m_specified_surrounding_mins, vec3, "DT_BaseEntity", "m_vecSpecifiedSurroundingMins");
	netvar(m_specified_surrounding_maxs, vec3, "DT_BaseEntity", "m_vecSpecifiedSurroundingMaxs");
	netvar(m_texture_frame_index, int, "DT_BaseEntity", "m_iTextureFrameIndex");
	netvar(m_predictable_id, int, "DT_BaseEntity", "m_PredictableID");
	netvar(m_is_player_simulated, bool, "DT_BaseEntity", "m_bIsPlayerSimulated");
	netvar(m_simulated_every_tick, bool, "DT_BaseEntity", "m_bSimulatedEveryTick");
	netvar(m_animated_every_tick, bool, "DT_BaseEntity", "m_bAnimatedEveryTick");
	netvar(m_alternate_sorting, bool, "DT_BaseEntity", "m_bAlternateSorting");
	netvar(m_model_index_overrides, void*, "DT_BaseEntity", "m_nModelIndexOverrides");

	netvar(is_dead, bool, "DT_BasePlayer", "deadflag");
	netvar(flags, int, "DT_BasePlayer", "m_fFlags");
	netvar(health, int, "DT_BasePlayer", "m_iHealth");
	netvar(m_tickbase, int, "DT_BasePlayer", "m_nTickBase");
	netvar(m_fov, int, "DT_BasePlayer", "m_iFOV");
	netvar(m_view_offset, vec3, "DT_BasePlayer", "m_vecViewOffset[0]");
	netvar(m_next_attack, float, "DT_BaseCombatCharacter", "m_flNextAttack");

	// dunno why these are here but who cares
	netvar(upgrade_level, int, "DT_BaseObject", "m_iUpgradeLevel");
	netvar(is_mini_building, bool, "DT_BaseObject", "m_bMiniBuilding");

	netvar(m_active_weapon, c_base_handle, "DT_BaseCombatCharacter", "m_hActiveWeapon");

	netvar(condition_bits, int, "DT_TFPlayer", "_condition_bits");
	netvar(m_player_cond, int, "DT_TFPlayer", "m_nPlayerCond");
	netvar(m_player_cond_ex, int, "DT_TFPlayer", "m_nPlayerCondEx");
	netvar(m_player_cond_ex2, int, "DT_TFPlayer", "m_nPlayerCondEx2");
	netvar(m_player_cond_ex3, int, "DT_TFPlayer", "m_nPlayerCondEx3");
	netvar(m_player_cond_ex4, int, "DT_TFPlayer", "m_nPlayerCondEx4");
	netvar(m_class, int, "DT_TFPlayer", "m_iClass"); // should b da same

	int get_ammo_count(int ammo_type);
	bool is_friend();

	int  max_health() { return memory::find_vfunc<int(__thiscall*)(void*)>(this, 112)(this); }

	datamap_t* get_pred_desc_map() { return memory::find_vfunc<datamap_t * (__thiscall*)(void*)>(this, 15)(this); }

	size_t get_intermediate_data_size()
	{
		datamap_t* map = get_pred_desc_map();
		if (!map)
			return sizeof(int32_t);

		return (std::max)(4, map->packed_size);
	}

	void set_current_command(c_user_cmd* cmd)
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hConstraintEntity") - 8;

		if (offset <= 0)
			return;

		*reinterpret_cast<c_user_cmd**>(reinterpret_cast<uptr>(this) + offset) = cmd;
	}

	float& m_invisibility()
	{
		static int offset = netvars->get_netvar("DT_TFPlayer", "m_flInvisChangeCompleteTime") - 8;
		return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + offset);
	}

	bool in_cond(const ETFCond cond)
	{
		const int i_cond = static_cast<int>(cond);

		switch (i_cond / 32)
		{
		case 0:
		{
			const int bit = (1 << i_cond);

			if ((m_player_cond() & bit) == bit || (condition_bits() & bit) == bit)
				return true;

			break;
		}

		case 1:
		{
			const int bit = 1 << (i_cond - 32);

			if ((m_player_cond_ex() & bit) == bit)
				return true;

			break;
		}

		case 2:
		{
			const int bit = 1 << (i_cond - 64);

			if ((m_player_cond_ex2() & bit) == bit)
				return true;

			break;
		}

		case 3:
		{
			const int bit = 1 << (i_cond - 96);

			if ((m_player_cond_ex3() & bit) == bit)
				return true;

			break;
		}

		case 4:
		{
			const int bit = 1 << (i_cond - 128);

			if ((m_player_cond_ex4() & bit) == bit)
				return true;

			break;
		}

		default:
			break;
		}

		return false;
	}

	bool is_invisible()
	{
		if (this->in_cond(TF_COND_BURNING)
			|| this->in_cond(TF_COND_BURNING_PYRO)
			|| this->in_cond(TF_COND_MAD_MILK)
			|| this->in_cond(TF_COND_URINE))
			return false;

		return m_invisibility() >= 1.0f;
	}

	netvar(m_velocity, vec3, "DT_BasePlayer", "m_vecVelocity[0]");
	netvar(m_base_velocity, vec3, "DT_BasePlayer", "m_vecBaseVelocity");
	netvar(m_ground_entity, c_base_handle, "DT_BasePlayer", "m_hGroundEntity");
	netvar(m_ducked, bool, "DT_BasePlayer", "m_bDucked");
	netvar(m_ducking, bool, "DT_BasePlayer", "m_bDucking");
	netvar(m_in_duck_jump, bool, "DT_BasePlayer", "m_bInDuckJump");
	netvar(m_duck_time, float, "DT_BasePlayer", "m_flDucktime");
	netvar(m_duck_jump_time, float, "DT_BasePlayer", "m_flDuckJumpTime");
	netvar(m_jump_time, float, "DT_BasePlayer", "m_flJumpTime");
	netvar(m_fall_velocity, float, "DT_BasePlayer", "m_flFallVelocity");
	netvar(m_punch_angle, vec3, "DT_BasePlayer", "m_vecPunchAngle");
	netvar(m_punch_angle_vel, vec3, "DT_BasePlayer", "m_vecPunchAngleVel");
	netvar(m_max_speed, float, "DT_BasePlayer", "m_flMaxspeed");
	netvar(m_constraint_entity, c_base_handle, "DT_BasePlayer", "m_hConstraintEntity");
	netvar(m_constraint_center, vec3, "DT_BasePlayer", "m_vecConstraintCenter");
	netvar(m_constraint_radius, float, "DT_BasePlayer", "m_flConstraintRadius");
	netvar(m_constraint_width, float, "DT_BasePlayer", "m_flConstraintWidth");
	netvar(m_constraint_speed_factor, float, "DT_BasePlayer", "m_flConstraintSpeedFactor");
	netvar(m_model_scale, float, "DT_BaseAnimating", "m_flModelScale");
	netvar(m_hype_meter, float, "DT_TFPlayer", "m_flHypeMeter");
	netvar(m_air_ducked, int, "DT_TFPlayer", "m_nAirDucked");
	netvar(m_jumping, bool, "DT_TFPlayer", "m_bJumping");
	netvar(m_air_dash, int, "DT_TFPlayer", "m_iAirDash");
	netvar(m_taunt_yaw, float, "DT_TFPlayer", "m_flTauntYaw");
	netvar(m_current_taunt_move_speed, float, "DT_TFPlayer", "m_flCurrentTauntMoveSpeed");
	netvar(m_vehicle_reverse_time, float, "DT_TFPlayer", "m_flVehicleReverseTime");
	netvar(m_kart_state, int, "DT_TFPlayer", "m_iKartState");

	bool has_ground_entity() { return m_ground_entity() != 0xFFFFFFFFu; }

	float calculate_max_speed(bool ignore_special_ability = false);

	int& m_buttons()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hConstraintEntity") - 12;
		return *reinterpret_cast<int*>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_water_jump_time()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_fOnTarget") - 60;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_swim_sound_time()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_fOnTarget") - 44;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	vec3& m_ladder_normal()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_fOnTarget") - 36;
		return *reinterpret_cast<vec3*>(reinterpret_cast<uptr>(this) + offset);
	}

	int& m_surface_props()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hLastWeapon") + 72;
		return *reinterpret_cast<int*>(reinterpret_cast<uptr>(this) + offset);
	}

	void*& m_surface_data()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hLastWeapon") + 76;
		return *reinterpret_cast<void**>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_surface_friction()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hLastWeapon") + 80;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	char& m_texture_type()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_hLastWeapon") + 84;
		return *reinterpret_cast<char*>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_last_movement_stun_change()
	{
		static int offset = netvars->get_netvar("DT_TFPlayer", "m_hItem") - 180;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_stun_lerp_target()
	{
		static int offset = netvars->get_netvar("DT_TFPlayer", "m_hItem") - 184;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	bool& m_stun_needs_fade_out()
	{
		static int offset = netvars->get_netvar("DT_TFPlayer", "m_hItem") - 188;
		return *reinterpret_cast<bool*>(reinterpret_cast<uptr>(this) + offset);
	}

	float& m_prev_taunt_yaw()
	{
		static int offset = netvars->get_netvar("DT_TFPlayer", "m_flTauntYaw") + 4;
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + offset);
	}

	unsigned char& m_move_type_raw()
	{
		return *reinterpret_cast<unsigned char*>(reinterpret_cast<uptr>(this) + 0x26C);
	}

	unsigned char& m_move_collide_raw()
	{
		return *reinterpret_cast<unsigned char*>(reinterpret_cast<uptr>(this) + 0x26D);
	}

	float& m_gravity_scale()
	{
		return *reinterpret_cast<float*>(reinterpret_cast<uptr>(this) + 400);
	}

	unsigned char& m_water_level_raw()
	{
		static int offset = netvars->get_netvar("DT_BasePlayer", "m_nWaterLevel");
		return *reinterpret_cast<unsigned char*>(reinterpret_cast<uptr>(this) + offset);
	}

	unsigned char& m_water_type()
	{
		return *reinterpret_cast<unsigned char*>(reinterpret_cast<uptr>(this) + 425);
	}
};