#pragma once

#include "../../inc/link.h"

class c_esp
{
	void render_players();
	void render_buildings();
	void render_world();
public:
	void render();
};

singleton_feature(esp, c_esp);