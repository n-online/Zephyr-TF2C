#pragma once

#include "../../typedefs.h"
#include "../../memory.h"

enum e_stencil_operation
{
	STENCILOPERATION_KEEP = 1,
	STENCILOPERATION_ZERO = 2,
	STENCILOPERATION_REPLACE = 3,
};

enum e_stencil_comparison
{
	STENCILCOMPARISONFUNCTION_NEVER = 1,
	STENCILCOMPARISONFUNCTION_EQUAL = 3,
	STENCILCOMPARISONFUNCTION_NOTEQUAL = 6,
	STENCILCOMPARISONFUNCTION_ALWAYS = 8,
};

inline constexpr int STUDIO_RENDER = 0x1;
inline constexpr int STUDIO_NOSHADOWS = 0x80;

inline constexpr int RT_SIZE_LITERAL = 8;
inline constexpr int IMAGE_FORMAT_RGB888 = 2;
inline constexpr int MATERIAL_RT_DEPTH_SHARED = 0;
inline constexpr unsigned int TEXTUREFLAGS_CLAMPS = 0x4;
inline constexpr unsigned int TEXTUREFLAGS_CLAMPT = 0x8;
inline constexpr unsigned int TEXTUREFLAGS_EIGHTBITALPHA = 0x2000;
inline constexpr unsigned int CREATERENDERTARGETFLAGS_HDR = 0x1;

class i_material;
class key_values;
class i_client_renderable;
struct model_t;

struct model_render_info_t
{
	Vector origin;
	QAngle angles;
	i_client_renderable* renderable;
	const model_t* model;
	const matrix3x4* model_to_world;
	const matrix3x4* lighting_offset;
	const Vector* lighting_origin;
	int flags;
	int entity_index;
	int skin;
	int body;
	int hitboxset;
	unsigned short instance;
};

static_assert(offsetof(model_render_info_t, renderable) == 0x18);
static_assert(offsetof(model_render_info_t, entity_index) == 0x44);

class i_v_model_render {};

class i_texture
{
public:
	int get_actual_width() { return memory::find_vfunc<int(__fastcall*)(void*)>(this, 3)(this); }
	int get_actual_height() { return memory::find_vfunc<int(__fastcall*)(void*)>(this, 4)(this); }
	void increment_reference_count() { memory::find_vfunc<void(__fastcall*)(void*)>(this, 10)(this); }
};

class i_mat_render_context
{
public:
	void release() { memory::find_vfunc<int(__fastcall*)(void*)>(this, 1)(this); }

	void set_render_target(i_texture* texture) { memory::find_vfunc<void(__fastcall*)(void*, i_texture*)>(this, 6)(this, texture); }
	void depth_range(float z_near, float z_far) { memory::find_vfunc<void(__fastcall*)(void*, float, float)>(this, 11)(this, z_near, z_far); }
	void clear_buffers(bool color, bool depth, bool stencil = false) { memory::find_vfunc<void(__fastcall*)(void*, bool, bool, bool)>(this, 12)(this, color, depth, stencil); }
	void viewport(int x, int y, int w, int h) { memory::find_vfunc<void(__fastcall*)(void*, int, int, int, int)>(this, 38)(this, x, y, w, h); }
	void clear_color4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { memory::find_vfunc<void(__fastcall*)(void*, unsigned char, unsigned char, unsigned char, unsigned char)>(this, 73)(this, r, g, b, a); }

	void draw_screen_space_rectangle(i_material* material, int dest_x, int dest_y, int width, int height, float src_x0, float src_y0, float src_x1, float src_y1, int src_w, int src_h)
	{
		using fn = void(__fastcall*)(void*, i_material*, int, int, int, int, float, float, float, float, int, int, void*, int, int);
		memory::find_vfunc<fn>(this, 103)(this, material, dest_x, dest_y, width, height, src_x0, src_y0, src_x1, src_y1, src_w, src_h, nullptr, 1, 1);
	}

	void push_render_target_and_viewport() { memory::find_vfunc<void(__fastcall*)(void*)>(this, 108)(this); }
	void pop_render_target_and_viewport() { memory::find_vfunc<void(__fastcall*)(void*)>(this, 109)(this); }

	void set_stencil_enable(bool enable) { memory::find_vfunc<void(__fastcall*)(void*, bool)>(this, 117)(this, enable); }
	void set_stencil_fail_operation(int op) { memory::find_vfunc<void(__fastcall*)(void*, int)>(this, 118)(this, op); }
	void set_stencil_zfail_operation(int op) { memory::find_vfunc<void(__fastcall*)(void*, int)>(this, 119)(this, op); }
	void set_stencil_pass_operation(int op) { memory::find_vfunc<void(__fastcall*)(void*, int)>(this, 120)(this, op); }
	void set_stencil_compare_function(int fn) { memory::find_vfunc<void(__fastcall*)(void*, int)>(this, 121)(this, fn); }
	void set_stencil_reference_value(int ref) { memory::find_vfunc<void(__fastcall*)(void*, int)>(this, 122)(this, ref); }
	void set_stencil_test_mask(unsigned int mask) { memory::find_vfunc<void(__fastcall*)(void*, unsigned int)>(this, 123)(this, mask); }
	void set_stencil_write_mask(unsigned int mask) { memory::find_vfunc<void(__fastcall*)(void*, unsigned int)>(this, 124)(this, mask); }

	void override_alpha_write_enable(bool override_enable, bool enable) { memory::find_vfunc<void(__fastcall*)(void*, bool, bool)>(this, 193)(this, override_enable, enable); }
	void override_color_write_enable(bool override_enable, bool enable) { memory::find_vfunc<void(__fastcall*)(void*, bool, bool)>(this, 194)(this, override_enable, enable); }
};

struct stencil_state_t
{
	bool enable = false;
	int fail_op = STENCILOPERATION_KEEP;
	int zfail_op = STENCILOPERATION_KEEP;
	int pass_op = STENCILOPERATION_KEEP;
	int compare = STENCILCOMPARISONFUNCTION_ALWAYS;
	int reference = 0;
	unsigned int test_mask = 0xFFFFFFFF;
	unsigned int write_mask = 0xFFFFFFFF;

	void apply(i_mat_render_context* rc) const
	{
		rc->set_stencil_enable(enable);
		rc->set_stencil_fail_operation(fail_op);
		rc->set_stencil_zfail_operation(zfail_op);
		rc->set_stencil_pass_operation(pass_op);
		rc->set_stencil_compare_function(compare);
		rc->set_stencil_reference_value(reference);
		rc->set_stencil_test_mask(test_mask);
		rc->set_stencil_write_mask(write_mask);
	}
};

class i_material_system
{
public:
	i_material* create_material(const char* name, key_values* kv)
	{
		return memory::find_vfunc<i_material* (__fastcall*)(void*, const char*, key_values*)>(this, 70)(this, name, kv);
	}

	i_material* find_material(const char* name, const char* group, bool complain = true, const char* prefix = nullptr)
	{
		return memory::find_vfunc<i_material* (__fastcall*)(void*, const char*, const char*, bool, const char*)>(this, 71)(this, name, group, complain, prefix);
	}

	i_texture* find_texture(const char* name, const char* group, bool complain = true, int flags = 0)
	{
		return memory::find_vfunc<i_texture* (__fastcall*)(void*, const char*, const char*, bool, int)>(this, 79)(this, name, group, complain, flags);
	}

	i_texture* create_named_render_target_texture_ex(const char* name, int w, int h, int size_mode, int format, int depth, unsigned int texture_flags, unsigned int rt_flags)
	{
		using fn = i_texture * (__fastcall*)(void*, const char*, int, int, int, int, int, unsigned int, unsigned int);
		return memory::find_vfunc<fn>(this, 85)(this, name, w, h, size_mode, format, depth, texture_flags, rt_flags);
	}

	i_mat_render_context* get_render_context()
	{
		return memory::find_vfunc<i_mat_render_context* (__fastcall*)(void*)>(this, 98)(this);
	}
};

class i_studio_render
{
public:
	void forced_material_override(i_material* material, int type = 0)
	{
		memory::find_vfunc<void(__fastcall*)(void*, i_material*, int)>(this, 33)(this, material, type);
	}
};

class i_v_render_view
{
public:
	void set_blend(float blend) { memory::find_vfunc<void(__fastcall*)(void*, float)>(this, 4)(this, blend); }
	float get_blend() { return memory::find_vfunc<float(__fastcall*)(void*)>(this, 5)(this); }
	void set_color_modulation(const float* color) { memory::find_vfunc<void(__fastcall*)(void*, const float*)>(this, 6)(this, color); }
	void get_color_modulation(float* color) { memory::find_vfunc<void(__fastcall*)(void*, float*)>(this, 7)(this, color); }
};
