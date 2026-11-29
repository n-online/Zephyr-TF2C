#include "chams.h"

#include "../glow/glow.h"

// TODO: add more cham options (maybe)
// wouldn't hurt to add shaded or something like that

i_material* c_chams::create_flat(const char* name, bool ignore_z)
{
	auto kv = g_tf2.create_key_values("UnlitGeneric");

	if (!kv)
		return nullptr;

	g_tf2.key_values_set_string(kv, "$basetexture", "vgui/white");
	g_tf2.key_values_set_string(kv, "$model", "1");
	g_tf2.key_values_set_string(kv, "$nodecal", "1");
	g_tf2.key_values_set_string(kv, "$nofog", "1");
	g_tf2.key_values_set_string(kv, "$ignorez", ignore_z ? "1" : "0");

	return g_tf2.material_system->create_material(name, kv);
}

bool c_chams::initialize()
{
	if (m_failed)
		return false;

	if (m_flat && m_flat_ignorez)
		return true;

	if (!g_tf2.material_system || !g_tf2.studio_render || !g_tf2.render_view)
	{
		m_failed = true;
		return false;
	}

	if (!m_flat)
		m_flat = create_flat("zephyr_chams_flat", false);

	if (!m_flat_ignorez)
		m_flat_ignorez = create_flat("zephyr_chams_flat_ignorez", true);

	if (!m_flat || !m_flat_ignorez)
	{
		m_failed = true;
		return false;
	}

	return true;
}

void c_chams::update()
{
	auto& cfg = g_vars->chams;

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

bool c_chams::draw_model_execute(int entity_index, const std::function<void()>& original)
{
	if (m_targets.empty() || f::glow.is_rendering())
		return false;

	auto it = m_targets.find(entity_index);

	if (it == m_targets.end())
		return false;

	auto& cfg = g_vars->chams;
	const ImVec4& color = it->second;

	float original_color[3]{};
	g_tf2.render_view->get_color_modulation(original_color);
	const float original_blend = g_tf2.render_view->get_blend();

	if (cfg.through_walls)
	{
		const float occluded[3]{ color.x * 0.5f, color.y * 0.5f, color.z * 0.5f };

		g_tf2.studio_render->forced_material_override(m_flat_ignorez);
		g_tf2.render_view->set_color_modulation(occluded);
		g_tf2.render_view->set_blend(cfg.occluded_alpha);
		original();
	}

	const float visible[3]{ color.x, color.y, color.z };

	g_tf2.studio_render->forced_material_override(m_flat);
	g_tf2.render_view->set_color_modulation(visible);
	g_tf2.render_view->set_blend(cfg.alpha);
	original();

	g_tf2.studio_render->forced_material_override(nullptr);
	g_tf2.render_view->set_color_modulation(original_color);
	g_tf2.render_view->set_blend(original_blend);

	return true;
}
