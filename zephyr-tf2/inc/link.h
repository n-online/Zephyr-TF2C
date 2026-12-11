#pragma once

#include "typedefs.h"
#include "valve/sdk.h"
#include "console/console.h"
#include "drawsystem/drawsystem.h"
#include "entities/entities.h"
#include "math/math.h"
#include "config/config.h"

class c_ctx
{
public:
    std::atomic_int cursor_status = ATOMIC_VAR_INIT(2);

    bool menu_open = false;

    int screen_width = 0;
    int screen_height = 0;

    bool get_render_state();
    void set_render_state(bool state);

private:
    bool do_optimized_render = false;
};

struct hitbox_box_t
{
    vec3 origin{};
    vec3 mins{};
    vec3 maxs{};
    vec3 angles{};
};

class c_tf2
{
public:
    c_hl_client* hl_client = nullptr;
    c_engine_client* engine_client = nullptr;
    client_mode_shared* client_mode = nullptr;
    c_input_system* input_system = nullptr;
    i_client_entity_list* entity_list = nullptr;
    c_global_vars_base* global_vars = nullptr;
    i_v_model_info_client* model_info_client = nullptr;
    c_surface* surface = nullptr;
    c_engine_trace* engine_trace = nullptr;
    c_game_movement* game_movement = nullptr;
    i_move_helper* move_helper = nullptr;
    c_prediction* prediction = nullptr;
    i_engine_vgui* engine_vgui = nullptr;
    i_v_debug_overlay* debug_overlay = nullptr;
    i_physics* p_physics = nullptr;
    i_physics_collision* p_physics_collision = nullptr;
    i_game_event_manager2* game_event_manager = nullptr;
    i_cvar* cvar = nullptr;
    i_material_system* material_system = nullptr;
    i_studio_render* studio_render = nullptr;
    i_v_render_view* render_view = nullptr;
    i_v_model_render* model_render = nullptr;
    c_client_state* client_state = nullptr;

    void get_interfaces();

    key_values* create_key_values(const char* name);
    void key_values_set_string(key_values* kv, const char* key, const char* value);
    void get_signatures();

    bool w2s(const vec3& origin, vec2& project);

    bool calc_bbox(c_entity* entity, vec2& pos, vec2& size);
    ImColor health_color(int health, int max_health);

    int* random_seed();

    float get_latency();
    float attrib_hook_value(float value, const char* name, void* entity);

    void fix_movement(c_user_cmd* cmd, const QAngle& target_angle);
    void draw_hitbox_matrix(c_entity* entity, const color_t& col, float time);
    std::vector<hitbox_box_t> get_hitbox_boxes(c_entity* entity);
    void draw_boxes(const std::vector<hitbox_box_t>& boxes, const color_t& col, float time);

    // wish i could put these somewhere else, but it's the only place that fits
    inline float tick_interval() { return this->global_vars->interval_per_tick; }
    inline int time_to_ticks(float dt) { return static_cast<int>(0.5f + dt / tick_interval()); }
    inline float ticks_to_time(int t) { return tick_interval() * t; }
};

class c_signatures {
public:
    uptr c_base_animating_frame_advance;
    uptr c_base_animating_get_bone_position;
    uptr random_seed;
    uptr prediction_copy_transfer_data;
    uptr c_base_combat_weapon_has_ammo;
    uptr c_weapon_get_spread_angles;
    uptr c_weapon_update_all_viewmodel_addons;
    uptr c_weapon_melee_calc_is_attack_critical_helper;
    uptr c_weapon_calc_is_attack_critical_helper;
    uptr c_weapon_get_appropriate_world_or_view_model;
    uptr c_weapon_gun_get_weapon_spread;
    uptr alloc_pooled_string;
    uptr tf_calculate_max_speed;
    uptr c_base_player_calc_view;
    uptr key_values_alloc;
    uptr key_values_ctor;
    uptr key_values_set_string;
    uptr particle_draw_render_cache;
    uptr current_view_id;

    IDirect3DDevice9** d3d_device{};
};

class c_config {
public:
    struct {
        c_config_var<bool> enabled{ "aimbot.enabled", false };
        c_config_var<int>  key{ "aimbot.key",     0 };

        struct {
            c_config_var<bool>  enabled{ "aimbot.hitscan.enabled",          false };
            c_config_var<bool>  auto_shoot{ "aimbot.hitscan.auto_shoot",       false };
            c_config_var<bool>  target_players{ "aimbot.hitscan.target_players",   true };
            c_config_var<bool>  target_buildings{ "aimbot.hitscan.target_buildings", true };
            c_config_var<bool>  ignore_friends{ "aimbot.hitscan.ignore_friends",   false };
            c_config_var<bool>  ignore_cloaked{ "aimbot.hitscan.ignore_cloaked",   true };
            c_config_var<bool>  draw_hitbox{ "aimbot.hitscan.draw_hitbox",      true };
            c_config_var<bool>  draw_aim_angle{ "aimbot.hitscan.draw_aim_angle",   true };
            c_config_var<float> fov{ "aimbot.hitscan.fov",              5.0f };

            struct { c_config_var<int> value{ "aimbot.hitscan.bone.value", 1 }; } bone;
        } hitscan;

        struct {
            c_config_var<bool>  enabled{ "aimbot.projectile.enabled",                  false };
            c_config_var<bool>  target_players{ "aimbot.projectile.target_players",           true };
            c_config_var<bool>  target_buildings{ "aimbot.projectile.target_buildings",         true };
            c_config_var<bool>  ignore_friends{ "aimbot.projectile.ignore_friends",           false };
            c_config_var<bool>  ignore_cloaked{ "aimbot.projectile.ignore_cloaked",           false };
            c_config_var<float> fov{ "aimbot.projectile.fov",                      5.0f };
            c_config_var<bool>  auto_shoot{ "aimbot.projectile.auto_shoot",               true };
            c_config_var<bool>  multipoint{ "aimbot.projectile.multipoint",               true };
            c_config_var<int>   aim_position{ "aimbot.projectile.aim_position",             3 };
            c_config_var<int>   movement_method{ "aimbot.projectile.movement_method",          1 };
            c_config_var<bool>  ground_strafe_prediction{ "aimbot.projectile.ground_strafe_prediction", true };
            c_config_var<bool>  air_strafe_prediction{ "aimbot.projectile.air_strafe_prediction",    true };
            c_config_var<int>   max_targets{ "aimbot.projectile.max_targets",              4 };
            c_config_var<float> max_simulation_time{ "aimbot.projectile.max_simulation_time",       2.0f };
            c_config_var<float> hitchance{ "aimbot.projectile.hitchance",                0.0f };
        } projectile;

        struct {
            c_config_var<bool>  enabled{ "aimbot.melee.enabled",          false };
            c_config_var<bool>  target_players{ "aimbot.melee.target_players",   true };
            c_config_var<bool>  target_buildings{ "aimbot.melee.target_buildings", true };
            c_config_var<bool>  ignore_friends{ "aimbot.melee.ignore_friends",   false };
            c_config_var<bool>  ignore_cloaked{ "aimbot.melee.ignore_cloaked",   false };
            c_config_var<bool>  auto_swing{ "aimbot.melee.auto_swing",       false };
            c_config_var<bool>  predict_swing{ "aimbot.melee.predict_swing",    false };
            c_config_var<float> predict_amount{ "aimbot.melee.predict_amount",   0.2f };
            c_config_var<float> fov{ "aimbot.melee.fov",              5.0f };

            struct { c_config_var<int> value{ "aimbot.melee.bone.value", 1 }; } bone;
        } melee;

        struct {
            c_config_var<bool>   draw_hitbox{ "aimbot.draw.draw_hitbox",    true };
            c_config_var<bool>   draw_aim_angle{ "aimbot.draw.draw_aim_angle", true };
            c_config_var<bool>   draw_path{ "aimbot.draw.draw_path",      true };
            c_config_var<bool>   path_bbox{ "aimbot.draw.path_bbox",      true };
            c_config_var<int>    path_style{ "aimbot.draw.path_style",     0 };
            c_config_var<float>  path_duration{ "aimbot.draw.path_duration",  10.0f };
            c_config_var<ImVec4> path_color{ "aimbot.draw.path_color",     ImVec4(1.0f, 1.0f, 1.0f, 1.0f) };
            c_config_var<bool>   draw_projectile_path{ "aimbot.draw.draw_projectile_path", false };
            c_config_var<ImVec4> projectile_path_color{ "aimbot.draw.projectile_path_color", ImVec4(1.0f, 0.5f, 0.0f, 1.0f) };
        } draw;

    } aimbot;

    struct {
        struct {
            c_config_var<bool> box{ "esp.players.box",        false };
            c_config_var<bool> name{ "esp.players.name",       false };
            c_config_var<bool> healthbar{ "esp.players.healthbar",  false };
            c_config_var<bool> distance{ "esp.players.distance",   false };
            c_config_var<bool> team_check{ "esp.players.team_check", false };
        } players;

        struct {
            c_config_var<bool> box{ "esp.buildings.box",        false };
            c_config_var<bool> name{ "esp.buildings.name",       false };
            c_config_var<bool> healthbar{ "esp.buildings.healthbar",  false };
            c_config_var<bool> distance{ "esp.buildings.distance",   false };
            c_config_var<bool> team_check{ "esp.buildings.team_check", false };
        } buildings;
    } esp;

    struct {
        c_config_var<bool> bunnyhop{ "movement.bunnyhop", true };

        c_config_var<bool>  auto_strafe{ "movement.auto_strafe", false };
        c_config_var<float> auto_strafe_turn_scale{ "movement.auto_strafe_turn_scale", 0.5f };
        c_config_var<float> auto_strafe_max_delta{ "movement.auto_strafe_max_delta", 180.0f };
    } movement;

    struct {
        c_config_var<bool>   enabled{ "glow.enabled", false };
        c_config_var<bool>   players{ "glow.players", true };
        c_config_var<bool>   buildings{ "glow.buildings", true };
        c_config_var<bool>   ignore_teammates{ "glow.ignore_teammates", true };
        c_config_var<int>    thickness{ "glow.thickness", 1 };
        c_config_var<ImVec4> red_color{ "glow.red_color", ImVec4(1.0f, 0.3f, 0.3f, 1.0f) };
        c_config_var<ImVec4> blu_color{ "glow.blu_color", ImVec4(0.55f, 0.78f, 1.0f, 1.0f) };
        c_config_var<ImVec4> green_color{ "glow.green_color", ImVec4(0.35f, 0.9f, 0.35f, 1.0f) };
        c_config_var<ImVec4> yellow_color{ "glow.yellow_color", ImVec4(1.0f, 0.85f, 0.25f, 1.0f) };
    } glow;

    struct {
        c_config_var<bool> enabled{ "chams.enabled", false };
        c_config_var<bool> players{ "chams.players", true };
        c_config_var<bool> buildings{ "chams.buildings", true };
        c_config_var<bool> ignore_teammates{ "chams.ignore_teammates", true };
        c_config_var<bool> through_walls{ "chams.through_walls", true };
        c_config_var<float> alpha{ "chams.alpha", 1.0f };
    } chams;

    struct {
        c_config_var<bool> no_punch{ "removals.no_punch", false };
    } removals;

    struct {
        c_config_var<bool> auto_det{ "automations.auto_det", false };
        c_config_var<int> auto_det_range{ "automations.auto_det_range", 100 };
    } automations;

    struct {
        c_config_var<bool> preserve{ "killfeed.preserve", false };
        c_config_var<int> icon{ "killfeed.icon", 0 };
        c_config_var<int> overlays{ "killfeed.overlays", 0 };
        c_config_var<int> domination{ "killfeed.domination", 0 };
    } killfeed;

    struct {
        c_config_var<bool>   optimized_rendering{ "gui.optimized_rendering", false };
        c_config_var<ImVec4> accent_color{ "gui.accent_color",        ImVec4(2.0f / 255.0f, 105.0f / 255.0f, 52.0f / 255.0f, 1.0f) };
    } gui;
};

singleton(ctx, c_ctx);
singleton(g_sigs, c_signatures);
singleton(g_vars, c_config);
singleton(g_console, c_console);
singleton(g_draw_add, c_render);
singleton(drawsystem, c_drawsystem);
singleton(g_draw, c_render_threaded);

inline c_tf2 g_tf2{};