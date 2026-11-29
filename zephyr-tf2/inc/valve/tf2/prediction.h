#pragma once
#include "c_entity.h"
#include "move_helper.h"

class c_move_data;
class c_user_cmd;
class c_base_entity;

class i_prediction
{
public:
	virtual ~i_prediction(void) {};
	virtual void init(void) = 0;
	virtual void shutdown(void) = 0;
	virtual void update(int startframe, bool validframe, int incoming_acknowledged, int outgoing_command) = 0;
	virtual void pre_entity_packet_received(int commands_acknowledged, int current_world_update_packet) = 0;
	virtual void post_entity_packet_received(void) = 0;
	virtual void post_network_data_received(int commands_acknowledged) = 0;
	virtual void on_received_uncompressed_packet(void) = 0;
	virtual void get_view_origin(Vector& org) = 0;
	virtual void set_view_origin(Vector& org) = 0;
	virtual void get_view_angles(QAngle& ang) = 0;
	virtual void set_view_angles(QAngle& ang) = 0;
	virtual void get_local_view_angles(QAngle& ang) = 0;
	virtual void set_local_view_angles(QAngle& ang) = 0;
};

class c_prediction : public i_prediction
{
public:
	virtual ~c_prediction();
	virtual void init();
	virtual void shutdown();
	virtual void update(int startframe, bool validframe, int incoming_acknowledged, int outgoing_command);
	virtual void on_received_uncompressed_packet();
	virtual void pre_entity_packet_received(int commands_acknowledged, int current_world_update_packet);
	virtual void post_entity_packet_received();
	virtual void post_network_data_received(int commands_acknowledged);
	virtual bool in_prediction();
	virtual bool is_first_time_predicted();
	virtual int	get_incoming_packet_number();
	virtual void get_view_origin(Vector& org);
	virtual void set_view_origin(Vector& org);
	virtual void get_view_angles(QAngle& ang);
	virtual void set_view_angles(QAngle& ang);
	virtual void get_local_view_angles(QAngle& ang);
	virtual void set_local_view_angles(QAngle& ang);
	virtual void run_command(c_entity* player, c_user_cmd* ucmd, i_move_helper* move_helper);
	virtual void setup_move(c_entity* player, c_user_cmd* ucmd, i_move_helper* p_helper, c_move_data* move);
	virtual void finish_move(c_entity* player, c_user_cmd* ucmd, c_move_data* move);
	virtual void set_ideal_pitch(c_entity* player, const Vector& origin, const Vector& angles, const Vector& viewheight);
	virtual void _update(bool received_new_world_update, bool validframe, int incoming_acknowledged, int outgoing_command);

	c_base_handle m_h_last_ground;
	bool m_b_in_prediction;
	bool m_b_first_time_predicted;
	bool m_b_old_cl_predict_value;
	bool m_b_engine_paused;
	int m_n_previous_start_frame;
	int m_n_commands_predicted;
	int m_n_server_commands_acknowledged;
	int m_b_previous_ack_had_errors;
	int m_n_incoming_packet_number;
	float m_fl_ideal_pitch;
};