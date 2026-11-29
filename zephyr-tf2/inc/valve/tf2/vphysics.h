#pragma once

#include "c_engine_trace.h"

using matrix3x4_t = matrix3x4;

using create_interface_fn = void* (*)(const char* name, int* return_code);

enum init_return_val_t
{
	init_failed = 0,
	init_ok,
	init_last_val
};

class i_app_system
{
public:
	virtual bool connect(create_interface_fn factory) = 0;
	virtual void disconnect() = 0;
	virtual void* query_interface(const char* p_interface_name) = 0;
	virtual init_return_val_t init() = 0;
	virtual void shutdown() = 0;
};

using angular_impulse = vec3;

class i_physics_shadow_controller;
class hl_shadow_control_params_t;
class i_physics_friction_snapshot;
class c_phys_collide;

class i_physics_object
{
public:
	virtual ~i_physics_object(void) {}

	virtual bool			is_static() const = 0;
	virtual bool			is_asleep() const = 0;
	virtual bool			is_trigger() const = 0;
	virtual bool			is_fluid() const = 0;
	virtual bool			is_hinged() const = 0;
	virtual bool			is_collision_enabled() const = 0;
	virtual bool			is_gravity_enabled() const = 0;
	virtual bool			is_drag_enabled() const = 0;
	virtual bool			is_motion_enabled() const = 0;
	virtual bool			is_moveable() const = 0;
	virtual bool			is_attached_to_constraint(bool b_external_only) const = 0;

	virtual void			enable_collisions(bool enable) = 0;

	virtual void			enable_gravity(bool enable) = 0;

	virtual void			enable_drag(bool enable) = 0;

	virtual void			enable_motion(bool enable) = 0;

	virtual void			set_game_data(void* p_game_data) = 0;
	virtual void* get_game_data(void) const = 0;

	virtual void			set_game_flags(unsigned short user_flags) = 0;
	virtual unsigned short	get_game_flags(void) const = 0;
	virtual void			set_game_index(unsigned short game_index) = 0;
	virtual unsigned short	get_game_index(void) const = 0;

	virtual void			set_callback_flags(unsigned short callback_flags) = 0;

	virtual unsigned short	get_callback_flags(void) const = 0;

	virtual void			wake(void) = 0;
	virtual void			sleep(void) = 0;

	virtual void			recheck_collision_filter() = 0;

	virtual void			recheck_contact_points() = 0;

	virtual void			set_mass(float mass) = 0;
	virtual float			get_mass(void) const = 0;

	virtual float			get_inv_mass(void) const = 0;
	virtual Vector			get_inertia(void) const = 0;
	virtual Vector			get_inv_inertia(void) const = 0;
	virtual void			set_inertia(const Vector& inertia) = 0;

	virtual void			set_damping(const float* speed, const float* rot) = 0;
	virtual void			get_damping(float* speed, float* rot) const = 0;

	virtual void			set_drag_coefficient(float* p_drag, float* p_angular_drag) = 0;
	virtual void			set_buoyancy_ratio(float ratio) = 0;

	virtual int				get_material_index() const = 0;
	virtual void			set_material_index(int material_index) = 0;

	virtual unsigned int	get_contents() const = 0;
	virtual void			set_contents(unsigned int contents) = 0;

	virtual float			get_sphere_radius() const = 0;
	virtual float			get_energy() const = 0;
	virtual Vector			get_mass_center_local_space() const = 0;

	virtual void			set_position(const Vector& world_position, const QAngle& angles, bool is_teleport) = 0;
	virtual void			set_position_matrix(const matrix3x4_t& matrix, bool is_teleport) = 0;

	virtual void			get_position(Vector* world_position, QAngle* angles) const = 0;
	virtual void			get_position_matrix(matrix3x4_t* position_matrix) const = 0;

	virtual void			set_velocity(const Vector* velocity, const angular_impulse* angular_velocity) = 0;

	virtual void			set_velocity_instantaneous(const Vector* velocity, const angular_impulse* angular_velocity) = 0;

	virtual void			get_velocity(Vector* velocity, angular_impulse* angular_velocity) const = 0;

	virtual void			add_velocity(const Vector* velocity, const angular_impulse* angular_velocity) = 0;

	virtual void			get_velocity_at_point(const Vector& world_position, Vector* p_velocity) const = 0;

	virtual void			get_implicit_velocity(Vector* velocity, angular_impulse* angular_velocity) const = 0;

	virtual void			local_to_world(Vector* world_position, const Vector& local_position) const = 0;
	virtual void			world_to_local(Vector* local_position, const Vector& world_position) const = 0;

	virtual void			local_to_world_vector(Vector* world_vector, const Vector& local_vector) const = 0;

	virtual void			world_to_local_vector(Vector* local_vector, const Vector& world_vector) const = 0;

	virtual void			apply_force_center(const Vector& force_vector) = 0;
	virtual void			apply_force_offset(const Vector& force_vector, const Vector& world_position) = 0;

	virtual void			apply_torque_center(const angular_impulse& torque) = 0;

	virtual void			calculate_force_offset(const Vector& force_vector, const Vector& world_position, Vector* center_force, angular_impulse* center_torque) const = 0;

	virtual void			calculate_velocity_offset(const Vector& force_vector, const Vector& world_position, Vector* center_velocity, angular_impulse* center_angular_velocity) const = 0;

	virtual float			calculate_linear_drag(const Vector& unit_direction) const = 0;
	virtual float			calculate_angular_drag(const Vector& object_space_rotation_axis) const = 0;

	virtual bool			get_contact_point(Vector* contact_point, i_physics_object** contact_object) const = 0;

	virtual void			set_shadow(float max_speed, float max_angular_speed, bool allow_physics_movement, bool allow_physics_rotation) = 0;
	virtual void			update_shadow(const Vector& target_position, const QAngle& target_angles, bool temp_disable_gravity, float time_offset) = 0;

	virtual int				get_shadow_position(Vector* position, QAngle* angles) const = 0;
	virtual i_physics_shadow_controller* get_shadow_controller(void) const = 0;
	virtual void			remove_shadow_controller() = 0;

	virtual float			compute_shadow_control(const hl_shadow_control_params_t& params, float seconds_to_arrival, float dt) = 0;

	virtual const c_phys_collide* get_collide(void) const = 0;
	virtual const char* get_name() const = 0;

	virtual void			become_trigger() = 0;
	virtual void			remove_trigger() = 0;

	virtual void			become_hinged(int local_axis) = 0;

	virtual void			remove_hinged() = 0;

	virtual i_physics_friction_snapshot* create_friction_snapshot() = 0;
	virtual void destroy_friction_snapshot(i_physics_friction_snapshot* p_snapshot) = 0;

	virtual void			output_debug_info() const = 0;

	void* m_p_game_data{};
	void* m_p_object{};
	const c_phys_collide* m_p_collide{};
	i_physics_shadow_controller* m_p_shadow{};
	Vector m_drag_basis{};
	Vector m_ang_drag_basis{};
	bool m_shadow_temp_gravity_disable : 5{};
	bool m_has_touched_dynamic : 1{};
	bool m_asleep_since_creation : 1{};
	bool m_force_silent_delete : 1{};
	unsigned char m_sleep_state : 2{};
	unsigned char m_hinged_axis : 3{};
	unsigned char m_collide_type : 3{};
	unsigned short m_game_index{};
	unsigned short m_material_index{};
	unsigned short m_active_index{};
	unsigned short m_callbacks{};
	unsigned short m_game_flags{};
	unsigned int m_contents_mask{};
	float m_volume{};
	float m_buoyancy_ratio{};
	float m_drag_coefficient{};
	float m_ang_drag_coefficient{};
};

struct object_params_t
{
	Vector* mass_center_override{};
	float mass{};
	float inertia{};
	float damping{};
	float rot_damping{};
	float rot_inertia_limit{};
	const char* p_name{};
	void* p_game_data{};
	float volume{};
	float drag_coefficient{};
	bool enable_collisions{};
};

class ivp_surface_manager;

class i_phys_collide
{
public:
	virtual ~i_phys_collide() {}
	virtual ivp_surface_manager* create_surface_manager(short&) const = 0;
	virtual void get_all_ledges(void* ledges) const = 0;
	virtual unsigned int get_serialization_size() const = 0;
	virtual unsigned int serialize_to_buffer(char* p_dest, bool b_swap = false) const = 0;
	virtual int get_vcollide_index() const = 0;
	virtual Vector get_mass_center() const = 0;
	virtual void set_mass_center(const Vector& mass_center) = 0;
	virtual Vector get_orthographic_areas() const = 0;
	virtual void set_orthographic_areas(const Vector& areas) = 0;
	virtual float get_sphere_radius() const = 0;
	virtual void output_debug_info() const = 0;
};

class ivp_compact_surface;
class collide_map_t;

class c_phys_collide : public i_phys_collide
{
public:

	virtual const ivp_compact_surface* get_compact_surface() const { return NULL; }
	virtual Vector get_orthographic_areas() const { return Vector(1, 1, 1); }
	virtual float get_sphere_radius() const { return 0; }
	virtual void compute_orthographic_areas(float epsilon) {}
	virtual void set_orthographic_areas(const Vector& areas) {}
	virtual const collide_map_t* get_collide_map() const { return NULL; }
};

class c_phys_convex;
class c_polyhedron;
class c_phys_polysoup;
class i_convex_info;
class truncated_cone_t;
class iv_physics_key_parser;
class virtual_mesh_params_t;

struct convert_convex_params_t
{
	bool build_outer_convex_hull{};
	bool build_drag_axis_areas{};
	bool build_optimized_trace_tables{};
	float drag_area_epsilon{};
	c_phys_convex* p_forced_outer_hull{};

	void defaults()
	{
		drag_area_epsilon = 0.25f;
		build_outer_convex_hull = false;
		build_drag_axis_areas = false;
		build_optimized_trace_tables = false;
		p_forced_outer_hull = NULL;
	}
};

class i_collision_query
{
public:
	virtual ~i_collision_query() {}

	virtual int		convex_count(void) = 0;

	virtual int		triangle_count(int convex_index) = 0;

	virtual unsigned int get_game_data(int convex_index) = 0;

	virtual void	get_triangle_verts(int convex_index, int triangle_index, Vector* verts) = 0;

	virtual void	set_triangle_verts(int convex_index, int triangle_index, const Vector* verts) = 0;

	virtual int		get_triangle_material_index(int convex_index, int triangle_index) = 0;

	virtual void	set_triangle_material_index(int convex_index, int triangle_index, int index_7bits) = 0;
};

class i_physics_collision
{
public:
	virtual ~i_physics_collision(void) {}

	virtual c_phys_convex* convex_from_verts(Vector** p_verts, int vert_count) = 0;

	virtual c_phys_convex* convex_from_planes(float* p_planes, int plane_count, float merge_distance) = 0;

	virtual float			convex_volume(c_phys_convex* p_convex) = 0;

	virtual float			convex_surface_area(c_phys_convex* p_convex) = 0;

	virtual void			set_convex_game_data(c_phys_convex* p_convex, unsigned int game_data) = 0;

	virtual void			convex_free(c_phys_convex* p_convex) = 0;
	virtual c_phys_convex* bbox_to_convex(const Vector& mins, const Vector& maxs) = 0;

	virtual c_phys_convex* convex_from_convex_polyhedron(const c_polyhedron& convex_polyhedron) = 0;

	virtual void			convexes_from_convex_polygon(const Vector& v_poly_normal, const Vector* p_points, int i_point_count, c_phys_convex** p_output) = 0;

	virtual c_phys_polysoup* polysoup_create(void) = 0;

	virtual void			polysoup_destroy(c_phys_polysoup* p_soup) = 0;

	virtual void			polysoup_add_triangle(c_phys_polysoup* p_soup, const Vector& a, const Vector& b, const Vector& c, int material_index_7bits) = 0;

	virtual c_phys_collide* convert_polysoup_to_collide(c_phys_polysoup* p_soup, bool use_mopp) = 0;

	virtual c_phys_collide* convert_convex_to_collide(c_phys_convex** p_convex, int convex_count) = 0;
	virtual c_phys_collide* convert_convex_to_collide_params(c_phys_convex** p_convex, int convex_count, const convert_convex_params_t& convert_params) = 0;

	virtual void			destroy_collide(c_phys_collide* p_collide) = 0;

	virtual int				collide_size(c_phys_collide* p_collide) = 0;

	virtual int				collide_write(char* p_dest, c_phys_collide* p_collide, bool b_swap = false) = 0;

	virtual c_phys_collide* unserialize_collide(char* p_buffer, int size, int index) = 0;

	virtual float			collide_volume(c_phys_collide* p_collide) = 0;

	virtual float			collide_surface_area(c_phys_collide* p_collide) = 0;

	virtual Vector			collide_get_extent(const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles, const Vector& direction) = 0;

	virtual void			collide_get_aabb(Vector* p_mins, Vector* p_maxs, const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles) = 0;

	virtual void			collide_get_mass_center(c_phys_collide* p_collide, Vector* p_out_mass_center) = 0;
	virtual void			collide_set_mass_center(c_phys_collide* p_collide, const Vector& mass_center) = 0;

	virtual Vector			collide_get_orthographic_areas(const c_phys_collide* p_collide) = 0;
	virtual void			collide_set_orthographic_areas(c_phys_collide* p_collide, const Vector& areas) = 0;

	virtual int				collide_index(const c_phys_collide* p_collide) = 0;

	virtual c_phys_collide* bbox_to_collide(const Vector& mins, const Vector& maxs) = 0;
	virtual int				get_convexes_used_in_collideable(const c_phys_collide* p_collideable, c_phys_convex** p_output_array, int i_output_array_limit) = 0;

	virtual void trace_box(const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs, const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles, trace_t* ptr) = 0;
	virtual void trace_box(const ray_t& ray, const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles, trace_t* ptr) = 0;
	virtual void trace_box(const ray_t& ray, unsigned int contents_mask, i_convex_info* p_convex_info, const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles, trace_t* ptr) = 0;

	virtual void trace_collide(const Vector& start, const Vector& end, const c_phys_collide* p_sweep_collide, const QAngle& sweep_angles, const c_phys_collide* p_collide, const Vector& collide_origin, const QAngle& collide_angles, trace_t* ptr) = 0;

	virtual bool			is_box_intersecting_cone(const Vector& box_abs_mins, const Vector& box_abs_maxs, const truncated_cone_t& cone) = 0;

	virtual void			v_collide_load(vcollide_t* p_output, int solid_count, const char* p_buffer, int size, bool swap = false) = 0;

	virtual void			v_collide_unload(vcollide_t* p_v_collide) = 0;

	virtual iv_physics_key_parser* v_physics_key_parser_create(const char* p_key_data) = 0;

	virtual void			v_physics_key_parser_destroy(iv_physics_key_parser* p_parser) = 0;

	virtual int				create_debug_mesh(c_phys_collide const* p_collision_model, Vector** out_verts) = 0;

	virtual void			destroy_debug_mesh(int vert_count, Vector* out_verts) = 0;

	virtual i_collision_query* create_query_model(c_phys_collide* p_collide) = 0;

	virtual void			destroy_query_model(i_collision_query* p_query) = 0;

	virtual i_physics_collision* thread_context_create(void) = 0;
	virtual void			thread_context_destroy(i_physics_collision* p_thread_context) = 0;

	virtual c_phys_collide* create_virtual_mesh(const virtual_mesh_params_t& params) = 0;
	virtual bool			supports_virtual_mesh() = 0;

	virtual bool			get_bbox_cache_size(int* p_cached_size, int* p_cached_count) = 0;

	virtual c_polyhedron* polyhedron_from_convex(c_phys_convex* const p_convex, bool b_use_temp_polyhedron) = 0;

	virtual void			output_debug_info(const c_phys_collide* p_collide) = 0;
	virtual unsigned int	read_stat(int stat_id) = 0;
};

class c_physics_environment;

class c_physics_object : public i_physics_object
{
public:

};

inline object_params_t g_phys_default_object_params =
{
	NULL,
	1.0,
	1.0,
	0.1f,
	0.1f,
	0.05f,
	"DEFAULT",
	NULL,
	0.f,
	1.0f,
	true,
};

class iv_physics_debug_overlay;
class i_physics_fluid_controller;
class fluid_params_t;
class i_physics_spring;
class spring_params_t;
class i_physics_constraint;
class i_physics_constraint_group;
class constraint_ragdoll_params_t;
class constraint_hinge_params_t;
class constraint_fixed_params_t;
class constraint_sliding_params_t;
class constraint_ballsocket_params_t;
class constraint_pulley_params_t;
class constraint_length_params_t;
class constraint_group_params_t;
class i_physics_player_controller;
class i_physics_motion_controller;
class i_motion_event;
class vehicle_params_t;
class i_physics_vehicle_controller;
class i_physics_game_trace;
class i_physics_collision_solver;
class i_physics_collision_event;
class i_physics_object_event;
class i_physics_constraint_event;
class phys_save_params_t;
class phys_pre_restore_params_t;
class phys_restore_params_t;
class i_physics_trace_filter;
class physics_stats_t;
class i_physics_object_pair_hash;
class i_physics_collision_set;

inline const float k_fl_max_velocity = 2000.0f;
inline const float k_fl_max_angular_velocity = 360.0f * 10.0f;

inline const float default_min_friction_mass = 10.0f;
inline const float default_max_friction_mass = 2500.0f;

struct physics_performance_params_t
{
	int		max_collisions_per_object_per_timestep;
	int		max_collision_checks_per_timestep;
	float	max_velocity;
	float	max_angular_velocity;
	float	look_ahead_time_objects_vs_world;
	float	look_ahead_time_objects_vs_object;
	float	min_friction_mass;
	float	max_friction_mass;

	void defaults()
	{
		max_collisions_per_object_per_timestep = 6;
		max_collision_checks_per_timestep = 250;
		max_velocity = k_fl_max_velocity;
		max_angular_velocity = k_fl_max_angular_velocity;
		look_ahead_time_objects_vs_world = 1.0f;
		look_ahead_time_objects_vs_object = 0.5f;
		min_friction_mass = default_min_friction_mass;
		max_friction_mass = default_max_friction_mass;
	}
};

class i_physics_environment
{
public:
	virtual ~i_physics_environment(void) {}

	virtual void set_debug_overlay(create_interface_fn debug_overlay_factory) = 0;
	virtual iv_physics_debug_overlay* get_debug_overlay(void) = 0;

	virtual void			set_gravity(const Vector& gravity_vector) = 0;
	virtual void			get_gravity(Vector* p_gravity_vector) const = 0;

	virtual void			set_air_density(float density) = 0;
	virtual float			get_air_density(void) const = 0;

	virtual i_physics_object* create_poly_object(const c_phys_collide* p_collision_model, int material_index, const Vector& position, const QAngle& angles, object_params_t* p_params) = 0;

	virtual i_physics_object* create_poly_object_static(const c_phys_collide* p_collision_model, int material_index, const Vector& position, const QAngle& angles, object_params_t* p_params) = 0;

	virtual i_physics_object* create_sphere_object(float radius, int material_index, const Vector& position, const QAngle& angles, object_params_t* p_params, bool is_static) = 0;

	virtual void destroy_object(i_physics_object*) = 0;

	virtual i_physics_fluid_controller* create_fluid_controller(i_physics_object* p_fluid_object, fluid_params_t* p_params) = 0;

	virtual void destroy_fluid_controller(i_physics_fluid_controller*) = 0;

	virtual i_physics_spring* create_spring(i_physics_object* p_object_start, i_physics_object* p_object_end, spring_params_t* p_params) = 0;
	virtual void destroy_spring(i_physics_spring*) = 0;

	virtual i_physics_constraint* create_ragdoll_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_ragdoll_params_t& ragdoll) = 0;
	virtual i_physics_constraint* create_hinge_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_hinge_params_t& hinge) = 0;
	virtual i_physics_constraint* create_fixed_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_fixed_params_t& fixed) = 0;
	virtual i_physics_constraint* create_sliding_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_sliding_params_t& sliding) = 0;
	virtual i_physics_constraint* create_ballsocket_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_ballsocket_params_t& ballsocket) = 0;
	virtual i_physics_constraint* create_pulley_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_pulley_params_t& pulley) = 0;
	virtual i_physics_constraint* create_length_constraint(i_physics_object* p_reference_object, i_physics_object* p_attached_object, i_physics_constraint_group* p_group, const constraint_length_params_t& length) = 0;

	virtual void destroy_constraint(i_physics_constraint*) = 0;

	virtual i_physics_constraint_group* create_constraint_group(const constraint_group_params_t& group_params) = 0;
	virtual void destroy_constraint_group(i_physics_constraint_group* p_group) = 0;

	virtual i_physics_shadow_controller* create_shadow_controller(i_physics_object* p_object, bool allow_translation, bool allow_rotation) = 0;
	virtual void						destroy_shadow_controller(i_physics_shadow_controller*) = 0;

	virtual i_physics_player_controller* create_player_controller(i_physics_object* p_object) = 0;
	virtual void						destroy_player_controller(i_physics_player_controller*) = 0;

	virtual i_physics_motion_controller* create_motion_controller(i_motion_event* p_handler) = 0;
	virtual void						destroy_motion_controller(i_physics_motion_controller* p_controller) = 0;

	virtual i_physics_vehicle_controller* create_vehicle_controller(i_physics_object* p_vehicle_body_object, const vehicle_params_t& params, unsigned int n_vehicle_type, i_physics_game_trace* p_game_trace) = 0;
	virtual void						destroy_vehicle_controller(i_physics_vehicle_controller*) = 0;

	virtual void			set_collision_solver(i_physics_collision_solver* p_solver) = 0;

	virtual void			simulate(float delta_time) = 0;

	virtual bool			is_in_simulation() const = 0;

	virtual float			get_simulation_timestep() const = 0;
	virtual void			set_simulation_timestep(float timestep) = 0;

	virtual float			get_simulation_time() const = 0;
	virtual void			reset_simulation_clock() = 0;

	virtual float			get_next_frame_time(void) const = 0;

	virtual void			set_collision_event_handler(i_physics_collision_event* p_collision_events) = 0;
	virtual void			set_object_event_handler(i_physics_object_event* p_object_events) = 0;
	virtual	void			set_constraint_event_handler(i_physics_constraint_event* p_constraint_events) = 0;

	virtual void			set_quick_delete(bool b_quick) = 0;

	virtual int				get_active_object_count() const = 0;
	virtual void			get_active_objects(i_physics_object** p_output_object_list) const = 0;
	virtual const i_physics_object** get_object_list(int* p_output_object_count) const = 0;
	virtual bool			transfer_object(i_physics_object* p_object, i_physics_environment* p_destination_environment) = 0;

	virtual void			cleanup_delete_list(void) = 0;
	virtual void			enable_delete_queue(bool enable) = 0;

	virtual bool			save(const phys_save_params_t& params) = 0;
	virtual void			pre_restore(const phys_pre_restore_params_t& params) = 0;
	virtual bool			restore(const phys_restore_params_t& params) = 0;
	virtual void			post_restore() = 0;

	virtual bool is_collision_model_used(c_phys_collide* p_collide) const = 0;

	virtual void trace_ray(const ray_t& ray, unsigned int f_mask, i_physics_trace_filter* p_trace_filter, trace_t* p_trace) = 0;
	virtual void sweep_collideable(const c_phys_collide* p_collide, const Vector& vec_abs_start, const Vector& vec_abs_end,
		const QAngle& vec_angles, unsigned int f_mask, i_physics_trace_filter* p_trace_filter, trace_t* p_trace) = 0;

	virtual void get_performance_settings(physics_performance_params_t* p_output) const = 0;
	virtual void set_performance_settings(const physics_performance_params_t* p_settings) = 0;

	virtual void read_stats(physics_stats_t* p_output) = 0;
	virtual void clear_stats() = 0;

	virtual unsigned int	get_object_serialize_size(i_physics_object* p_object) const = 0;
	virtual void			serialize_object_to_buffer(i_physics_object* p_object, unsigned char* p_buffer, unsigned int buffer_size) = 0;
	virtual i_physics_object* unserialize_object_from_buffer(void* p_game_data, unsigned char* p_buffer, unsigned int buffer_size, bool enable_collisions) = 0;

	virtual void enable_constraint_notify(bool b_enable) = 0;
	virtual void debug_check_contacts(void) = 0;
};

class i_physics : public i_app_system
{
public:
	virtual	i_physics_environment* create_environment(void) = 0;
	virtual void destroy_environment(i_physics_environment*) = 0;
	virtual i_physics_environment* get_active_environment_by_index(int index) = 0;

	virtual i_physics_object_pair_hash* create_object_pair_hash() = 0;
	virtual void						destroy_object_pair_hash(i_physics_object_pair_hash* p_hash) = 0;

	virtual i_physics_collision_set* find_or_create_collision_set(unsigned int id, int max_element_count) = 0;
	virtual i_physics_collision_set* find_collision_set(unsigned int id) = 0;
	virtual void						destroy_all_collision_sets() = 0;
};