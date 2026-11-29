#pragma once
#include "move_helper.h"

class c_move_data
{
public:
	bool m_b_first_run_of_functions : 1;
	bool m_b_game_code_moved_player : 1;
	c_base_handle m_n_player_handle; // they're the same
	int m_n_impulse_command;
	QAngle m_vec_view_angles;
	QAngle m_vec_abs_view_angles;
	int m_n_buttons;
	int m_n_old_buttons;
	float m_fl_forward_move;
	float m_fl_old_forward_move;
	float m_fl_side_move;
	float m_fl_up_move;
	float m_fl_max_speed;
	float m_fl_client_max_speed;
	Vector m_vec_velocity;
	QAngle m_vec_angles;
	QAngle m_vec_old_angles;
	float m_out_step_height;
	Vector m_out_wish_vel;
	Vector m_out_jump_vel;
	Vector m_vec_constraint_center;
	float m_fl_constraint_radius;
	float m_fl_constraint_width;
	float m_fl_constraint_speed_factor;
	Vector m_vec_abs_origin;
};

class c_base_player;

class i_game_movement
{
public:
	virtual ~i_game_movement(void) {}
};

class c_game_movement : public i_game_movement
{
public:
	virtual ~c_game_movement(void) {}

	// should be c_entity instead
	// nice narrow nice
	virtual void process_movement(c_entity* p_player, c_move_data* p_move) = 0;
	virtual void start_track_prediction_errors(c_entity* p_player) = 0;
	virtual void finish_track_prediction_errors(c_entity* p_player) = 0;
	virtual void diff_print(char const* fmt, ...) = 0;

	virtual Vector get_player_mins(bool ducked) const = 0;
	virtual Vector get_player_maxs(bool ducked) const = 0;
	virtual Vector get_player_view_offset(bool ducked) const = 0;
};

class c_tf_game_movement : public c_game_movement {};