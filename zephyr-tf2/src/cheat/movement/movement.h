#pragma once

#include "../../inc/link.h"

class c_movement {
public:
	void run(c_user_cmd* cmd);

private:
	void bunnyhop(c_entity* player, c_user_cmd* cmd);
};

singleton_feature(movement, c_movement);