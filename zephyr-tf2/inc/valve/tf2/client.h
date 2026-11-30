#pragma once

#include "../typedefs.h"

struct utl_string
{
	char* m_p_string;
};

struct clock_drift_mgr
{
	float m_clock_offsets[16];
	int m_cur_clock_offset;
	int m_n_server_tick;
	int m_n_client_tick;
};

// netchannel
// will do this l8r prob lol
class net;

class c_client_state
{
public:
	byte gap_0[24];
	int m_socket;
	net* m_net_channel;
	unsigned int m_n_challenge_nr;
	double m_fl_connect_time;
	int m_n_retry_number;
	char m_sz_retry_address[260];
	utl_string m_s_retry_source_tag;
	int m_retry_challenge;
	int m_n_signon_state;
	double m_fl_next_cmd_time;
	int m_n_server_count;
	unsigned __int64 m_ul_game_server_steam_id;
	int m_n_current_sequence;
	clock_drift_mgr m_clock_drift_mgr;
	int m_n_delta_tick;
	bool m_b_paused;
	float m_fl_paused_expire_time;
	int m_n_view_entity;
	int m_n_player_slot;
	char m_sz_level_file_name[128];
	byte gap_24c[132];
	char m_sz_level_base_name[128];
	byte gap_350[116];
	int m_n_max_clients;
	byte gap_3c8[34856];
	void* m_string_table_container;
	bool m_b_restrict_server_commands;
	bool m_b_restrict_client_commands;
	byte gap_8bfc[106];
	bool in_simulation;
	int old_tick_count;
	float m_tick_remainder;
	float m_frame_time;
	int last_outgoing_command;
	int choked_commands;
	int last_command_ack;
	int command_ack;
	int m_n_sound_sequence;
	bool is_hltv;
	bool is_replay;
	byte gap_8c8a[278];
	int demo_num;
	utl_string demos[32];
	byte gap_8ee8[344184];
	bool m_b_marked_crcs_unverified;
};