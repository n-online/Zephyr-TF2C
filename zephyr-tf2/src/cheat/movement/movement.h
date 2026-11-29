#pragma once

#include "../../inc/link.h"

class c_movement {
public:
	void run(c_user_cmd* cmd);

private:
	void bunnyhop(c_entity* player, c_user_cmd* cmd);
	void auto_strafe(c_entity* player, c_user_cmd* cmd);

	int m_last_buttons = 0;
};

singleton_feature(movement, c_movement);