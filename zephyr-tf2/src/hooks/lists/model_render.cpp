#include "../hooks.h"

#include "../../cheat/visuals/chams/chams.h"

SafetyHookInline dme{}, drc{};

void __fastcall hooks::model_render::draw_model_execute(void* this_ptr, const void* state, const model_render_info_t* info, matrix3x4* bone_to_world)
{
	auto original = [&]()
		{
			dme.thiscall<void>(this_ptr, state, info, bone_to_world);
		};

	if (info && f::chams.draw_model_execute(info->entity_index, info->flags, original))
		return;

	original();
}

void __fastcall hooks::model_render::draw_render_cache(void* this_ptr, bool shadow_depth)
{
	if (!shadow_depth && g_sigs->current_view_id && *reinterpret_cast<int*>(g_sigs->current_view_id) == 0)
		f::chams.render();

	drc.thiscall<void>(this_ptr, shadow_depth);
}

void hooks::model_render::startup()
{
	if (!g_tf2.model_render || !g_sigs->particle_draw_render_cache || !g_sigs->current_view_id)
		return;

	dme = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.model_render, 19), draw_model_execute);
	drc = safetyhook::create_inline(reinterpret_cast<void*>(g_sigs->particle_draw_render_cache), reinterpret_cast<void*>(&draw_render_cache));
}

void hooks::model_render::shutdown()
{
	drc = {};
	dme = {};
}
