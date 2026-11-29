#pragma once

#include "../../inc/link.h"

#include <functional>
#include <unordered_map>

class c_chams
{
public:
	void update();
	void render();
	bool draw_model_execute(int entity_index, int flags, const std::function<void()>& original);

private:
	bool initialize();

	std::unordered_map<int, ImVec4> m_targets{};

	i_material* m_flat = nullptr;
	bool m_failed = false;
	bool m_rendering = false;
	bool m_drew_this_frame = false;
	bool m_drew_last_frame = false;
};

singleton_feature(chams, c_chams);
