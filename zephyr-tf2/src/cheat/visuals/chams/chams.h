#pragma once

#include "../../inc/link.h"

#include <functional>
#include <unordered_map>

class c_chams
{
public:
	void update();
	bool draw_model_execute(int entity_index, const std::function<void()>& original);

private:
	bool initialize();
	i_material* create_flat(const char* name, bool ignore_z);

	std::unordered_map<int, ImVec4> m_targets{};

	i_material* m_flat = nullptr;
	i_material* m_flat_ignorez = nullptr;
	bool m_failed = false;
};

singleton_feature(chams, c_chams);
