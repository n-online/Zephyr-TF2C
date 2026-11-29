#include "automations.h"

void c_automations::run(c_user_cmd* cmd)
{
	auto_det(cmd);
}

void c_automations::auto_det(c_user_cmd* cmd)
{
	if (!g_vars->automations.auto_det.value)
		return;

	const auto local = g_entities->local_player;
	const auto weapon = g_entities->local_weapon;

	if (!local || !weapon)
		return;

	// iirc its 4 for demo
	if (local->is_dead() || local->m_class() != 4)
		return;

	// dont run on le mine shit
	if (weapon->get_item_definition_index() == 2008 /*|| weapon->get_item_definition_index() == 2006*/)
		return;;

	// nested aF
	for (const auto entity : g_entities->get_group(e_ent_group::local_sticky))
	{
		if (!entity)
			continue;

		auto* sticky = entity->as<c_pipe_grenade>();

		if (!sticky)
			continue;

		const auto creation_time = sticky->m_creation_time();
		if (g_tf2.global_vars->curtime < creation_time + g_tf2.attrib_hook_value(0.8f, "sticky_arm_time", local))
			continue;

		const float range_scale = g_vars->automations.auto_det_range / 100.0f;
		const float radius = (sticky->m_touched() ? 150.0f : 100.0f) * range_scale;

		for (const auto player : g_entities->get_group(e_ent_group::players))
		{
			if (!player)
				continue;

			if (player->is_dead() ||
				player->m_team_num() == g_entities->local_player->m_team_num())
				continue;

			const Vector sticky_pos = entity->get_abs_origin();
			const Vector player_pos = player->get_abs_origin();

			const Vector delta = sticky_pos - player_pos;

			const float distance_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;

			if (distance_sq <= radius * radius)
				cmd->buttons |= IN_ATTACK2;
		}

		for (const auto building : g_entities->get_group(e_ent_group::buildings))
		{
			if (!building)
				continue;

			if (building->m_team_num() == g_entities->local_player->m_team_num())
				continue;

			const Vector sticky_pos = entity->get_abs_origin();
			const Vector player_pos = building->get_abs_origin();

			const Vector delta = sticky_pos - player_pos;

			const float distance_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;

			if (distance_sq <= radius * radius)
				cmd->buttons |= IN_ATTACK2;
		}
	}
}
