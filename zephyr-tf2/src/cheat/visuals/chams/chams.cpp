#include "chams.h"

#include "../glow/glow.h"

// TODO: add more cham options (maybe)
// wouldn't hurt to add shaded or something like that

bool c_chams::initialize()
{
	if (m_failed)
		return false;

	if (m_flat)
		return true;

	if (!g_tf2.material_system || !g_tf2.studio_render || !g_tf2.render_view)
	{
		m_failed = true;
		return false;
	}

	auto kv = g_tf2.create_key_values("VertexLitGeneric");

	if (!kv)
	{
		m_failed = true;
		return false;
	}

	g_tf2.key_values_set_string(kv, "$basetexture", "vgui/white_additive");
	g_tf2.key_values_set_string(kv, "$bumpmap", "vgui/white_additive");
	g_tf2.key_values_set_string(kv, "$selfillum", "1");
	g_tf2.key_values_set_string(kv, "$selfillumFresnel", "1");
	g_tf2.key_values_set_string(kv, "$selfillumFresnelMinMaxExp", "[0.4999 0.5 1]");
	g_tf2.key_values_set_string(kv, "$nodecal", "1");
	g_tf2.key_values_set_string(kv, "$model", "1");

	m_flat = g_tf2.material_system->create_material("zephyr_chams_flat", kv);

	if (!m_flat)
	{
		m_failed = true;
		return false;
	}

	return true;
}

void c_chams::update()
{
	auto& cfg = g_vars->chams;

	m_drew_last_frame = m_drew_this_frame;
	m_drew_this_frame = false;

	m_targets.clear();

	if (!cfg.enabled)
		return;

	if (!g_tf2.engine_client->is_in_game() || !g_entities || !g_entities->local_player)
		return;

	if (!initialize())
		return;

	std::vector<c_glow::target_t> targets{};
	f::glow.gather(cfg.players, cfg.buildings, cfg.ignore_teammates, targets);

	for (const auto& target : targets)
		m_targets[target.entity->entidx()] = target.color;
}

void c_chams::render()
{
	if (m_targets.empty() || m_drew_this_frame || !g_tf2.entity_list)
		return;

	m_drew_this_frame = true;
	m_rendering = true;

	for (const auto& [index, color] : m_targets)
	{
		auto client_entity = g_tf2.entity_list->get_client_entity(index);

		if (!client_entity)
			continue;

		client_entity->as<c_entity>()->draw_model(STUDIO_RENDER);
	}

	m_rendering = false;
}

bool c_chams::draw_model_execute(int entity_index, int flags, const std::function<void()>& original)
{
	constexpr int shadow_flags = 0x40000000 | 0x20000000 | 0x08000000;

	if (m_targets.empty() || f::glow.is_rendering() || (flags & shadow_flags))
		return false;

	auto it = m_targets.find(entity_index);

	if (it == m_targets.end())
		return false;

	if (!m_rendering)
		return m_drew_last_frame;

	auto& cfg = g_vars->chams;
	const ImVec4& color = it->second;

	float original_color[3]{};
	g_tf2.render_view->get_color_modulation(original_color);
	const float original_blend = g_tf2.render_view->get_blend();

	const float modulation[3]{ color.x, color.y, color.z };
	const float alpha = (std::clamp)(cfg.alpha.value, 0.0f, 1.0f);

	auto rc = cfg.through_walls ? g_tf2.material_system->get_render_context() : nullptr;

	g_tf2.studio_render->forced_material_override(m_flat);
	g_tf2.render_view->set_color_modulation(modulation);

	if (alpha < 1.0f)
		g_tf2.render_view->set_blend(alpha);

	if (rc)
		rc->depth_range(0.0f, 0.2f);

	original();

	if (rc)
	{
		rc->depth_range(0.0f, 1.0f);
		rc->release();
	}

	g_tf2.studio_render->forced_material_override(nullptr);
	g_tf2.render_view->set_color_modulation(original_color);
	g_tf2.render_view->set_blend(original_blend);

	return true;
}
