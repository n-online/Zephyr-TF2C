#pragma once

#include "../../inc/link.h"

class c_glow
{
public:
	struct target_t
	{
		c_entity* entity = nullptr;
		ImVec4 color{};
	};

	void render();
	bool is_rendering() const { return m_rendering; }
	const ImVec4* get_team_color(int team);
	void gather(bool players, bool buildings, bool ignore_teammates, std::vector<target_t>& out);

private:
	struct glow_entity_t
	{
		c_entity* entity = nullptr;
		float color[3]{};
		float alpha = 1.0f;
	};

	bool initialize();
	void collect();
	void add(c_entity* entity, const ImVec4& color);

	std::vector<glow_entity_t> m_entities{};

	i_material* m_glow_color = nullptr;
	i_material* m_add_to_screen = nullptr;
	i_texture* m_buffer = nullptr;
	int m_width = 0;
	int m_height = 0;
	bool m_failed = false;
	bool m_rendering = false;
};

singleton_feature(glow, c_glow);
