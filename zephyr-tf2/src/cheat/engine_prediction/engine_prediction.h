#pragma once

#include "../../inc/link.h"
#include <vector>

class c_engine_prediction {
public:
	int flags{};

	void start(c_user_cmd* cmd);
	void end();

	bool running() const { return in_scope; }

private:
	c_entity* player = nullptr;
	bool in_scope = false;

	std::vector<uint8_t> snapshot;

	// https://www.unknowncheats.me/forum/team-fortress-2-a/354811-engine-prediction-projectile-prediction.html
	float saved_curtime = 0.0f;
	float saved_frametime = 0.0f;
	bool saved_in_prediction = false;
	bool saved_first_time = false;
};

singleton_feature(engine_prediction, c_engine_prediction);