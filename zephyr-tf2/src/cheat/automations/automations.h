#pragma once

#include "../../inc/link.h"

class c_automations {
public:
	void run(c_user_cmd* cmd);

private:
	void auto_det(c_user_cmd* cmd);
};

singleton_feature(automations, c_automations);