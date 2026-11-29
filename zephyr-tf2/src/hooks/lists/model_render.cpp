#include "../hooks.h"

#include "../../cheat/visuals/chams/chams.h"

SafetyHookInline dme{};

void __fastcall hooks::model_render::draw_model_execute(void* this_ptr, const void* state, const model_render_info_t* info, matrix3x4* bone_to_world)
{
	auto original = [&]()
		{
			dme.thiscall<void>(this_ptr, state, info, bone_to_world);
		};

	if (info && f::chams.draw_model_execute(info->entity_index, original))
		return;

	original();
}

void hooks::model_render::startup()
{
	if (!g_tf2.model_render)
		return;

	dme = safetyhook::create_inline(memory::vfunc_ptr(g_tf2.model_render, 19), draw_model_execute);
}

void hooks::model_render::shutdown()
{
	dme = {};
}
