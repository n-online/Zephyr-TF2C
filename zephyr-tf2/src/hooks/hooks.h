#pragma once

#include "../../inc/link.h"

#include <d3d9.h>
#include <intrin.h>

#include <safetyhook/safetyhook.hpp>

#include "wndproc.h"

namespace hooks
{
	namespace client
	{
		void __fastcall cl_move(void* this_ptr, float accumulated_extra_samples, bool final_tick);
		void __fastcall frame_stage_notify(void* this_ptr, frame_stage stage);
		bool __fastcall create_move(void* this_ptr, float sample_time, c_user_cmd* cmd);
		void __fastcall calc_view(void* this_ptr, vec3& eye_origin, QAngle& eye_angles, float& z_near, float& z_far, float& fov);
		bool __fastcall do_post_screen_space_effects(void* this_ptr, const void* setup);

		void	startup();
		void    shutdown();
	}

	namespace model_render
	{
		void __fastcall draw_model_execute(void* this_ptr, const void* state, const model_render_info_t* info, matrix3x4* bone_to_world);
		void __fastcall draw_render_cache(void* this_ptr, bool shadow_depth);

		void	startup();
		void    shutdown();
	}

	namespace death_notice
	{
		void __fastcall retire_death_notices(void* this_ptr);
		void __fastcall fire_game_event(void* this_ptr, i_game_event* event);

		void	startup();
		void    shutdown();
	}

	namespace surface
	{
		void __fastcall set_cursor(void* this_ptr, unsigned long cursor);
		void __fastcall lock_cursor(void* this_ptr);

		void	startup();
		void	shutdown();
	}

	namespace directx
	{
		HRESULT WINAPI present(IDirect3DDevice9* device, const RECT* src, const RECT* dest, HWND window,
			const RGNDATA* dirty);

		void	startup();
		void	shutdown();
	}
}

class c_hook_manager {
public:
	void startup_hooks();
	void shutdown_hooks();
};