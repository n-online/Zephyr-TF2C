#pragma once

#include "../../typedefs.h"
#include "definitions.h"
#include "client_entity.h"

class c_entity;
class i_collideable;
class c_trace_list_data;
class c_phys_collide;

template <class t>
class c_utl_vector;

struct cplane_t
{
	vec3 normal{};
	float dist{};
	byte type{};
	byte signbits{};
	byte pad[2]{};
};

struct csurface_t
{
	const char* name;
	short surface_props;
	unsigned short flags;
};

struct alignas(16) vector_aligned : vec3
{
	float w{};

	vector_aligned() = default;

	vector_aligned(const vec3& other) : vec3(other) {}

	vector_aligned& operator=(const vec3& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}
};

inline float length_sqr(const vec3& v)
{
	return glm::dot(v, v);
}

struct ray_t
{
	vector_aligned start{};
	vector_aligned delta{};
	vector_aligned start_offset{};
	vector_aligned extents{};
	bool is_ray{};
	bool is_swept{};

	void init(const vec3& ray_start, const vec3& ray_end)
	{
		delta = ray_end - ray_start;
		is_swept = length_sqr(delta) != 0.0f;
		extents = vec3(0.0f);
		is_ray = true;
		start_offset = vec3(0.0f);
		start = ray_start;
	}

	void init(const vec3& ray_start, const vec3& ray_end, const vec3& mins, const vec3& maxs)
	{
		delta = ray_end - ray_start;
		is_swept = length_sqr(delta) != 0.0f;
		extents = (maxs - mins) * 0.5f;
		is_ray = length_sqr(extents) < 1e-6f;
		start_offset = (mins + maxs) * 0.5f;
		start = ray_start + start_offset;
		start_offset *= -1.0f;
	}

	vec3 inv_delta() const
	{
		vec3 result{};

		for (int axis = 0; axis < 3; ++axis)
			result[axis] = delta[axis] != 0.0f ? 1.0f / delta[axis] : 3.402823e+38f;

		return result;
	}
};

class c_base_trace
{
public:
	bool is_disp_surface() const { return (disp_flags & DISPSURF_FLAG_SURFACE) != 0; }
	bool is_disp_surface_walkable() const { return (disp_flags & DISPSURF_FLAG_WALKABLE) != 0; }
	bool is_disp_surface_buildable() const { return (disp_flags & DISPSURF_FLAG_BUILDABLE) != 0; }
	bool is_disp_surface_prop1() const { return (disp_flags & DISPSURF_FLAG_SURFPROP1) != 0; }
	bool is_disp_surface_prop2() const { return (disp_flags & DISPSURF_FLAG_SURFPROP2) != 0; }

	vec3 start_pos{};
	vec3 end_pos{};
	cplane_t plane{};
	float fraction{};
	int contents{};
	unsigned short disp_flags{};
	bool all_solid{};
	bool start_solid{};
};

class c_game_trace : public c_base_trace
{
public:
	bool did_hit() const
	{
		return fraction < 1.0f || all_solid || start_solid;
	}

	float fraction_left_solid{};
	csurface_t surface{};
	int hit_group{};
	short physics_bone{};
	c_entity* ent{};
	int hitbox{};
};

using trace_t = c_game_trace;

enum e_trace_type
{
	trace_everything = 0,
	trace_world_only,
	trace_entities_only,
	trace_everything_filter_props
};

class i_trace_filter
{
public:
	virtual bool should_hit_entity(i_handle_entity* entity, int contents_mask) = 0;
	virtual e_trace_type get_trace_type() const = 0;
};

class c_trace_filter : public i_trace_filter
{
public:
	virtual e_trace_type get_trace_type() const
	{
		return trace_everything;
	}
};

class c_trace_filter_entities_only : public i_trace_filter
{
public:
	virtual e_trace_type get_trace_type() const
	{
		return trace_entities_only;
	}
};

class c_trace_filter_world_only : public i_trace_filter
{
public:
	bool should_hit_entity(i_handle_entity* entity, int contents_mask)
	{
		return false;
	}

	virtual e_trace_type get_trace_type() const
	{
		return trace_world_only;
	}
};

class c_trace_filter_world_and_props_only : public i_trace_filter
{
public:
	bool should_hit_entity(i_handle_entity* entity, int contents_mask)
	{
		return false;
	}

	virtual e_trace_type get_trace_type() const
	{
		return trace_everything;
	}
};

class c_trace_filter_hit_all : public c_trace_filter
{
public:
	virtual bool should_hit_entity(i_handle_entity* entity, int contents_mask)
	{
		return true;
	}
};

class c_trace_filter_skip_entity : public c_trace_filter
{
public:
	c_trace_filter_skip_entity(i_handle_entity* entity)
		: m_skip(entity) {
	}

	bool should_hit_entity(i_handle_entity* entity, int contents_mask) override
	{
		return entity != m_skip;
	}

private:
	i_handle_entity* m_skip;
};

class i_entity_enumerator
{
public:
	virtual bool enum_entity(i_handle_entity* handle_entity) = 0;
};

class c_engine_trace
{
public:
	virtual int get_point_contents(const vec3& abs_position, i_handle_entity** entity = nullptr) = 0;
	virtual int get_point_contents_collideable(i_collideable* collide, const vec3& abs_position) = 0;
	virtual void clip_ray_to_entity(const ray_t& ray, unsigned int mask, i_handle_entity* entity, trace_t* trace) = 0;
	virtual void clip_ray_to_collideable(const ray_t& ray, unsigned int mask, i_collideable* collide, trace_t* trace) = 0;
	virtual void trace_ray(const ray_t& ray, unsigned int mask, i_trace_filter* trace_filter, trace_t* trace) = 0;
	virtual void setup_leaf_and_entity_list_ray(const ray_t& ray, c_trace_list_data& trace_data) = 0;
	virtual void setup_leaf_and_entity_list_box(const vec3& box_min, const vec3& box_max, c_trace_list_data& trace_data) = 0;
	virtual void trace_ray_against_leaf_and_entity_list(const ray_t& ray, c_trace_list_data& trace_data, unsigned int mask, i_trace_filter* trace_filter, trace_t* trace) = 0;
	virtual void sweep_collideable(i_collideable* collide, const vec3& abs_start, const vec3& abs_end, const QAngle& angles, unsigned int mask, i_trace_filter* trace_filter, trace_t* trace) = 0;
	virtual void enumerate_entities_ray(const ray_t& ray, bool triggers, i_entity_enumerator* enumerator) = 0;
	virtual void enumerate_entities_box(const vec3& abs_mins, const vec3& abs_maxs, i_entity_enumerator* enumerator) = 0;
	virtual i_collideable* get_collideable(i_handle_entity* entity) = 0;
	virtual int get_stat_by_index(int index, bool clear) = 0;
	virtual void get_brushes_in_aabb(const vec3& mins, const vec3& maxs, c_utl_vector<int>* output, int contents_mask = 0xFFFFFFFF) = 0;
	virtual c_phys_collide* get_collidable_from_displacements_in_aabb(const vec3& mins, const vec3& maxs) = 0;
	virtual bool get_brush_info(int brush, c_utl_vector<vec4>* planes_out, int* contents_out) = 0;
	virtual bool point_outside_world(const vec3& test_point) = 0;
	virtual int get_leaf_containing_point(const vec3& test_point) = 0;
};
