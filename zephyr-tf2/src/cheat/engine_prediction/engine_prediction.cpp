#include "engine_prediction.h"

int c_prediction_copy::transfer_data(const char* operation, int entindex, datamap_t* map)
{
	using fn_t = int(__thiscall*)(c_prediction_copy*, const char*, int, datamap_t*);
	return reinterpret_cast<fn_t>(g_sigs->prediction_copy_transfer_data)(this, operation, entindex, map);
}

// todo?
// could help with tickbase maybe
// https://github.com/OthmanAba/TeamFortress2/blob/1b81dded673d49adebf4d0958e52236ecc28a956/tf2_src/game/server/player.cpp#L3088
void c_engine_prediction::start(c_user_cmd* cmd)
{
	if (in_scope)
		end();

	c_entity* local = g_entities->local_player;

	if (!local || !cmd || local->is_dead())
		return;

	if (!g_tf2.move_helper || !g_tf2.prediction || !g_tf2.global_vars)
		return;

	datamap_t* map = local->get_pred_desc_map();

	if (!map || !map->packed_offsets_computed)
		return;

	snapshot.resize(map->packed_size);

	c_prediction_copy save(PC_EVERYTHING, snapshot.data(), PC_DATA_PACKED, local, PC_DATA_NORMAL);
	save.transfer_data("save_engine_pred", 0, map);

	auto* globals = g_tf2.global_vars;
	auto* pred = g_tf2.prediction;

	player = local;
	flags = local->flags();

	saved_curtime = globals->curtime;
	saved_frametime = globals->frame_time;
	saved_in_prediction = pred->m_b_in_prediction;
	saved_first_time = pred->m_b_first_time_predicted;

	const int saved_tickbase = local->m_tickbase();

	pred->m_b_in_prediction = true;
	pred->m_b_first_time_predicted = true;

	g_tf2.move_helper->set_host(local);
	local->set_current_command(cmd);

	pred->run_command(local, cmd, g_tf2.move_helper);

	g_tf2.move_helper->set_host(nullptr);
	local->set_current_command(nullptr);

	local->m_tickbase() = saved_tickbase;

	in_scope = true;
}

void c_engine_prediction::end()
{
	if (!in_scope)
		return;

	auto* globals = g_tf2.global_vars;
	auto* pred = g_tf2.prediction;

	globals->curtime = saved_curtime;
	globals->frame_time = saved_frametime;

	pred->m_b_in_prediction = saved_in_prediction;
	pred->m_b_first_time_predicted = saved_first_time;

	if (player)
	{
		datamap_t* map = player->get_pred_desc_map();

		if (map && snapshot.size() == static_cast<size_t>(map->packed_size))
		{
			c_prediction_copy restore(PC_EVERYTHING, player, PC_DATA_NORMAL, snapshot.data(), PC_DATA_PACKED);
			restore.transfer_data("restore_engine_pred", 0, map);
		}
	}

	player = nullptr;
	in_scope = false;
}