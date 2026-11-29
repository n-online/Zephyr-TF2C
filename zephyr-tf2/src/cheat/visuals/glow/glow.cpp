#include "glow.h"

bool c_glow::initialize()
{
	if (m_failed)
		return false;

	if (m_glow_color && m_add_to_screen && m_buffer)
		return true;

	if (!g_tf2.material_system || !g_tf2.studio_render || !g_tf2.render_view)
	{
		m_failed = true;
		return false;
	}

	if (!m_glow_color)
		m_glow_color = g_tf2.material_system->find_material("dev/glow_color", "Other textures");

	if (!m_buffer)
	{
		auto full_frame = g_tf2.material_system->find_texture("_rt_FullFrameFB", "RenderTargets");

		if (!full_frame)
		{
			m_failed = true;
			return false;
		}

		m_width = full_frame->get_actual_width();
		m_height = full_frame->get_actual_height();

		m_buffer = g_tf2.material_system->create_named_render_target_texture_ex(
			"zephyr_glow_buffer", m_width, m_height,
			RT_SIZE_LITERAL, IMAGE_FORMAT_RGB888, MATERIAL_RT_DEPTH_SHARED,
			TEXTUREFLAGS_CLAMPS | TEXTUREFLAGS_CLAMPT | TEXTUREFLAGS_EIGHTBITALPHA,
			CREATERENDERTARGETFLAGS_HDR);

		if (!m_buffer)
		{
			m_failed = true;
			return false;
		}

		m_buffer->increment_reference_count();
	}

	if (!m_add_to_screen)
	{
		auto kv = g_tf2.create_key_values("UnlitGeneric");

		if (!kv)
		{
			m_failed = true;
			return false;
		}

		g_tf2.key_values_set_string(kv, "$basetexture", "zephyr_glow_buffer");
		g_tf2.key_values_set_string(kv, "$additive", "1");

		m_add_to_screen = g_tf2.material_system->create_material("zephyr_glow_add", kv);
	}

	if (!m_glow_color || !m_add_to_screen)
	{
		m_failed = true;
		return false;
	}

	return true;
}

void c_glow::add(c_entity* entity, const ImVec4& color)
{
	glow_entity_t out{};
	out.entity = entity;
	out.color[0] = color.x;
	out.color[1] = color.y;
	out.color[2] = color.z;
	out.alpha = color.w;

	m_entities.push_back(out);
}

const ImVec4* c_glow::get_team_color(int team)
{
	auto& cfg = g_vars->glow;

	switch (team)
	{
	case 2: return &cfg.red_color.value;
	case 3: return &cfg.blu_color.value;
	case 4: return &cfg.green_color.value;
	case 5: return &cfg.yellow_color.value;
	default: return nullptr;
	}
}

void c_glow::collect()
{
	auto& cfg = g_vars->glow;

	m_entities.clear();

	std::vector<target_t> targets{};
	gather(cfg.players, cfg.buildings, cfg.ignore_teammates, targets);

	for (const auto& target : targets)
		add(target.entity, target.color);
}

void c_glow::gather(bool players, bool buildings, bool ignore_teammates, std::vector<target_t>& out)
{
	auto local = g_entities->local_player;

	out.clear();

	if (!local)
		return;

	std::vector<std::pair<c_base_handle, ImVec4>> parents{};

	auto handle = [&](c_entity* entity, bool is_player)
		{
			if (!entity || entity == local || entity->is_dormant())
				return;

			const int team = entity->m_team_num();

			if (ignore_teammates && team == local->m_team_num())
				return;

			auto color = get_team_color(team);

			if (!color)
				return;

			out.push_back({ entity, *color });

			if (is_player)
				parents.emplace_back(entity->get_ref_e_handle(), *color);
		};

	if (players)
	{
		for (auto entity : g_entities->get_group(e_ent_group::players))
		{
			if (entity && !entity->is_dead())
				handle(entity, true);
		}
	}

	if (buildings)
	{
		for (auto entity : g_entities->get_group(e_ent_group::buildings))
			handle(entity, false);
	}

	static const int move_parent_offset = netvars->get_netvar("DT_BaseEntity", "moveparent");

	if (parents.empty() || move_parent_offset <= 0)
		return;

	const int highest = g_tf2.entity_list->get_highest_ent_index();

	for (int i = 1; i <= highest; i++)
	{
		auto client_entity = g_tf2.entity_list->get_client_entity(i);

		if (!client_entity)
			continue;

		auto entity = client_entity->as<c_entity>();

		if (entity->is_dormant())
			continue;

		const auto parent = *reinterpret_cast<c_base_handle*>(reinterpret_cast<uptr>(entity) + move_parent_offset);

		if (parent == 0xFFFFFFFFu)
			continue;

		for (const auto& [handle_value, color] : parents)
		{
			if (handle_value != parent)
				continue;

			if (entity->should_draw())
				out.push_back({ entity, color });

			break;
		}
	}
}

void c_glow::render()
{
	if (!g_vars->glow.enabled)
		return;

	if (!g_tf2.engine_client->is_in_game() || g_tf2.engine_vgui->is_game_ui_visible())
		return;

	if (!g_entities || !g_entities->local_player)
		return;

	if (!initialize())
		return;

	collect();

	if (m_entities.empty())
		return;

	auto rc = g_tf2.material_system->get_render_context();

	if (!rc)
		return;

	const int w = m_width;
	const int h = m_height;
	const int t = (std::clamp)(g_vars->glow.thickness.value, 1, 3);

	float original_color[3]{};
	g_tf2.render_view->get_color_modulation(original_color);
	const float original_blend = g_tf2.render_view->get_blend();

	const float white[3]{ 1.0f, 1.0f, 1.0f };

	stencil_state_t disabled{};

	stencil_state_t mask{};
	mask.enable = true;
	mask.reference = 1;
	mask.compare = STENCILCOMPARISONFUNCTION_ALWAYS;
	mask.pass_op = STENCILOPERATION_REPLACE;
	mask.fail_op = STENCILOPERATION_KEEP;
	mask.zfail_op = STENCILOPERATION_REPLACE;
	mask.apply(rc);

	g_tf2.render_view->set_blend(1.0f);
	g_tf2.render_view->set_color_modulation(white);

	m_rendering = true;

	rc->override_color_write_enable(true, false);
	rc->override_alpha_write_enable(true, false);

	for (auto& glow : m_entities)
		glow.entity->draw_model(STUDIO_RENDER | STUDIO_NOSHADOWS);

	rc->override_color_write_enable(false, false);
	rc->override_alpha_write_enable(false, false);

	disabled.apply(rc);

	g_tf2.studio_render->forced_material_override(m_glow_color);

	rc->push_render_target_and_viewport();
	rc->set_render_target(m_buffer);
	rc->viewport(0, 0, w, h);
	rc->clear_color4ub(0, 0, 0, 0);
	rc->clear_buffers(true, false, false);

	for (auto& glow : m_entities)
	{
		g_tf2.render_view->set_blend(glow.alpha);
		g_tf2.render_view->set_color_modulation(glow.color);
		glow.entity->draw_model(STUDIO_RENDER | STUDIO_NOSHADOWS);
	}

	rc->pop_render_target_and_viewport();

	m_rendering = false;

	stencil_state_t outline{};
	outline.enable = true;
	outline.write_mask = 0x0;
	outline.test_mask = 0xFF;
	outline.reference = 0;
	outline.compare = STENCILCOMPARISONFUNCTION_EQUAL;
	outline.apply(rc);

	const int offsets[4][2] = { { -t, -t }, { -t, t }, { t, -t }, { t, t } };

	for (const auto& offset : offsets)
	{
		rc->draw_screen_space_rectangle(m_add_to_screen, offset[0], offset[1], w, h,
			0.0f, 0.0f, static_cast<float>(w - 1), static_cast<float>(h - 1), w, h);
	}

	disabled.apply(rc);

	g_tf2.studio_render->forced_material_override(nullptr);
	g_tf2.render_view->set_color_modulation(original_color);
	g_tf2.render_view->set_blend(original_blend);

	rc->release();
}
