#include "link.h"

bool c_ctx::get_render_state() {
    return this->do_optimized_render;
}

void c_ctx::set_render_state(bool state) {
    this->do_optimized_render = state;
}

void c_tf2::get_interfaces()
{
    hl_client = memory::find_interface<c_hl_client*>("client.dll", "VClient017");
    engine_client = memory::find_interface<c_engine_client*>("engine.dll", "VEngineClient014");
    input_system = memory::find_interface<c_input_system*>("inputsystem.dll", "InputSystemVersion001");
    model_info_client = memory::find_interface<i_v_model_info_client*>("engine.dll", "VModelInfoClient006");
    entity_list = memory::find_interface<i_client_entity_list*>("client.dll", "VClientEntityList003");
    surface = memory::find_interface<c_surface*>("vguimatsurface.dll", "VGUI_Surface030");
    engine_trace = memory::find_interface<c_engine_trace*>("engine.dll", "EngineTraceClient003");
    game_movement = memory::find_interface<c_game_movement*>("client.dll", "GameMovement001");
    prediction = memory::find_interface<c_prediction*>("client.dll", "VClientPrediction001");
    engine_vgui = memory::find_interface<i_engine_vgui*>("engine.dll", "VEngineVGui002");
    debug_overlay = memory::find_interface<i_v_debug_overlay*>("engine.dll", "VDebugOverlay003");
    p_physics = memory::find_interface<i_physics*>("vphysics.dll", "VPhysics031");
    p_physics_collision = memory::find_interface<i_physics_collision*>("vphysics.dll", "VPhysicsCollision007");
    game_event_manager = memory::find_interface<i_game_event_manager2*>("engine.dll", "GAMEEVENTSMANAGER002");
    cvar = memory::find_interface<i_cvar*>("vstdlib.dll", "VEngineCvar004");
    material_system = memory::find_interface<i_material_system*>("materialsystem.dll", "VMaterialSystem082");
    studio_render = memory::find_interface<i_studio_render*>("studiorender.dll", "VStudioRender025");
    render_view = memory::find_interface<i_v_render_view*>("engine.dll", "VEngineRenderView014");
    model_render = memory::find_interface<i_v_model_render*>("engine.dll", "VEngineModel016");

    client_mode = reinterpret_cast<client_mode_shared*>(memory::rel2abs(memory::find_pattern<uptr, 3>("client.dll", "48 89 05 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 05 ? ? ? ? 0F 57 C0 0F 11 05 ? ? ? ? 0F 11 05 ? ? ? ? 0F 11 05")));
    global_vars = reinterpret_cast<c_global_vars_base*>(memory::rel2abs(memory::find_pattern<uptr, 3>("engine.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8B CA")));
    move_helper = reinterpret_cast<i_move_helper*>(memory::rel2abs(memory::find_pattern<uptr, 10>("client.dll", "48 89 05 ? ? ? ? 48 8D 05 ? ? ? ? 0F 11 35")));
    client_state = reinterpret_cast<c_client_state*>(memory::rel2abs(memory::find_pattern<uptr, 3>("engine.dll", "48 8D 0D ? ? ? ? E8 ? ? ? ? F3 0F 5E 05")));
}

void c_tf2::get_signatures()
{
    g_sigs->c_base_animating_frame_advance = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 57 48 81 EC ? ? ? ? 44 0F 29 54 24");
    g_sigs->c_base_animating_get_bone_position = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 8B DA 49 8B F1");
    g_sigs->random_seed = memory::find_pattern<uptr, 3>("client.dll", "0F B6 1D ? ? ? ? 89 5C 24 ? F3 0F 10 47 ?");
    g_sigs->prediction_copy_transfer_data = memory::find_pattern<uptr>("client.dll", "56 57 53 48 83 EC ? 4C 89 CE FF 05");

    g_sigs->c_base_combat_weapon_has_ammo = memory::find_pattern<uptr>("client.dll", "40 53 48 83 EC ? 83 B9 ? ? ? ? ? 48 8B D9 75 ? 83 B9 ? ? ? ? ? 74 ? 48 8B 01");

    g_sigs->c_weapon_get_spread_angles = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 30 0F 29 74 24 ? 48 8B DA 48 8B F9");
    g_sigs->c_weapon_update_all_viewmodel_addons = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B F8");
    g_sigs->c_weapon_melee_calc_is_attack_critical_helper = memory::find_pattern<uptr>("client.dll", "40 57 48 83 EC ? 48 8B 05 ? ? ? ? 48 8B F9 83 78 ? ? 75");
    g_sigs->c_weapon_calc_is_attack_critical_helper = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 55 56 57 48 81 EC ? ? ? ? 0F 29 74 24");
    g_sigs->c_weapon_get_appropriate_world_or_view_model = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B C8 C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 33 D2 4C 8D 05 ? ? ? ? E8 ? ? ? ? 48 8B F8 48 85 C0 74 ? 48 8B CB");
    g_sigs->c_weapon_gun_get_weapon_spread = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 ? 57 48 83 EC 20 4C 63 41 ?");

    g_sigs->alloc_pooled_string = memory::find_pattern<uptr>("client.dll", "4C 8B C1 48 8B D1 48 8D 0D ? ? ? ? E9 ? ? ? ? CC");
    g_sigs->tf_calculate_max_speed = memory::find_pattern<uptr>("client.dll", "88 54 24 ? 57 41 55 41 56 48 81 EC ? ? ? ?");
    g_sigs->c_base_player_calc_view = memory::find_pattern<uptr>("client.dll", "40 57 48 83 EC ? 44 8B 91");
    g_sigs->key_values_alloc = memory::find_pattern<uptr>("client.dll", "40 53 48 83 EC 20 48 8B D9 FF 15 ? ? ? ? 48 8B C8 48 8B 10 4C 8B 42 08");
    g_sigs->key_values_ctor = memory::find_pattern<uptr>("client.dll", "40 53 48 83 EC 20 48 8B D9 C7 01 FF FF FF FF C6 41 20 00");
    g_sigs->key_values_set_string = memory::find_pattern<uptr>("client.dll", "48 89 5C 24 18 55 48 83 EC 20 49");
    g_sigs->particle_draw_render_cache = memory::find_pattern<uptr>("client.dll", "48 8B C4 88 50 ? 48 89 48 ? 55 57");

    g_sigs->d3d_device = reinterpret_cast<IDirect3DDevice9**>(memory::rel2abs(memory::find_pattern<uptr, 3>("shaderapidx9.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 33 F6")));

    if (const auto view_id_ref = memory::find_pattern<uptr>("client.dll", "89 2D ? ? ? ? FF 50 18 48 8B 03"))
        g_sigs->current_view_id = memory::rel2abs(view_id_ref + 2);
}

bool c_tf2::w2s(const vec3& origin, vec2& project)
{
    const auto& matrix = g_tf2.engine_client->world_to_screen_matrix();

    const auto w = glm::dot(vec3(matrix[3].x, matrix[3].y, matrix[3].z), origin) + matrix[3].w;

    if (w <= 0.001f)
        return false;

    const vec2 clip_space(
        glm::dot(vec3(matrix[0].x, matrix[0].y, matrix[0].z), origin) + matrix[0].w,
        glm::dot(vec3(matrix[1].x, matrix[1].y, matrix[1].z), origin) + matrix[1].w);

    const vec2 normalized_space = clip_space / w;

    project.x = 0.5f * (1.0f + normalized_space.x) * static_cast<float>(ctx->screen_width);
    project.y = 0.5f * (1.0f - normalized_space.y) * static_cast<float>(ctx->screen_height);

    return true;
}

bool c_tf2::calc_bbox(c_entity* entity, vec2& pos, vec2& size)
{
    if (!entity)
        return false;

    const auto& transform = entity->renderable_to_world_transform();
    const auto mins = entity->m_mins();
    const auto maxs = entity->m_maxs();

    const vec3 corners[8] =
    {
        { mins.x, mins.y, mins.z },
        { mins.x, maxs.y, mins.z },
        { maxs.x, maxs.y, mins.z },
        { maxs.x, mins.y, mins.z },
        { maxs.x, maxs.y, maxs.z },
        { mins.x, maxs.y, maxs.z },
        { mins.x, mins.y, maxs.z },
        { maxs.x, mins.y, maxs.z }
    };

    vec2 screen_min(FLT_MAX, FLT_MAX);
    vec2 screen_max(-FLT_MAX, -FLT_MAX);

    for (const auto& corner : corners)
    {
        const float world_x = transform[0][0] * corner.x + transform[0][1] * corner.y + transform[0][2] * corner.z + transform[0][3];
        const float world_y = transform[1][0] * corner.x + transform[1][1] * corner.y + transform[1][2] * corner.z + transform[1][3];
        const float world_z = transform[2][0] * corner.x + transform[2][1] * corner.y + transform[2][2] * corner.z + transform[2][3];

        const vec3 world(world_x, world_y, world_z);

        vec2 screen;
        if (!w2s(world, screen))
            return false;

        screen_min.x = (std::min)(screen_min.x, screen.x);
        screen_min.y = (std::min)(screen_min.y, screen.y);
        screen_max.x = (std::max)(screen_max.x, screen.x);
        screen_max.y = (std::max)(screen_max.y, screen.y);
    }

    pos = screen_min;
    size = screen_max - screen_min;

    if (entity->get_class_id() == e_class_ids::CTFPlayer)
    {
        const float inset = size.x / 8.f;
        pos.x += inset;
        size.x -= inset * 2.f;
    }

    if (size.x <= 0.f || size.y <= 0.f)
        return false;

    return pos.x <= ctx->screen_width && pos.x + size.x >= 0.f && pos.y <= ctx->screen_height && pos.y + size.y >= 0.f;
}

ImColor c_tf2::health_color(int health, int max_health)
{
    if (max_health <= 0)
        return ImColor(255, 0, 0);

    const float t = std::clamp(static_cast<float>(health) / max_health, 0.f, 1.f);

    return ImColor::HSV(t * 0.333333f, 0.9f, 1.f);
}

int* c_tf2::random_seed()
{
    static int* dest = reinterpret_cast<int*>(memory::rel2abs(g_sigs->random_seed));
    return dest;
}

void c_tf2::fix_movement(c_user_cmd* cmd, const QAngle& target_angle)
{
    if (!cmd)
        return;

    vec3 move(cmd->forwardmove, cmd->sidemove, cmd->upmove);

    float move_yaw = std::atan2(move.y, move.x) * (180.0f / 3.14159265f);
    float speed = std::sqrt(move.x * move.x + move.y * move.y);

    float yaw = (target_angle.y - cmd->viewangles.y + move_yaw) * (3.14159265f / 180.0f);

    cmd->forwardmove = std::cos(yaw) * speed;
    cmd->sidemove = std::sin(yaw) * speed;
}

// jod blessed this function
std::vector<hitbox_box_t> c_tf2::get_hitbox_boxes(c_entity* entity)
{
    std::vector<hitbox_box_t> boxes;

    if (!entity)
        return boxes;

    auto animating = entity->as<c_base_animating>();
    if (!animating)
        return boxes;

    auto model = animating->get_model();
    if (!model)
        return boxes;

    auto hdr = model_info_client->get_studiomodel(model);
    if (!hdr)
        return boxes;

    int set_index = animating->m_n_hitbox_set();
    if (set_index < 0 || set_index >= hdr->numhitboxsets)
        return boxes;

    auto set = hdr->pHitboxSet(set_index);
    if (!set || set->numhitboxes <= 0 || set->numhitboxes > 256)
        return boxes;

    matrix3x4 bones[128] = {};
    if (!animating->setup_bones(bones, 128, BONE_USED_BY_ANYTHING, global_vars->curtime))
        return boxes;

    for (int n = 0; n < set->numhitboxes; ++n)
    {
        auto box = set->pHitbox(n);
        if (!box || box->bone < 0 || box->bone >= 128)
            continue;

        hitbox_box_t out{};
        math::matrix_angles(bones[box->bone], out.angles);
        math::get_matrix_origin(bones[box->bone], out.origin);
        out.mins = box->bbmin;
        out.maxs = box->bbmax;
        boxes.push_back(out);
    }

    return boxes;
}

void c_tf2::draw_boxes(const std::vector<hitbox_box_t>& boxes, const color_t& col, float time)
{
    for (const auto& box : boxes)
        debug_overlay->add_box_overlay(box.origin, box.mins, box.maxs, box.angles, col.r, col.g, col.b, col.a, time);
}

void c_tf2::draw_hitbox_matrix(c_entity* entity, const color_t& col, float time)
{
    draw_boxes(get_hitbox_boxes(entity), col, time);
}

float c_tf2::get_latency()
{
    if (!engine_client)
        return 0.0f;

    void* channel = engine_client->get_net_channel_info();

    if (!channel)
        return 0.0f;

    using fn = float(__thiscall*)(void*, int);

    auto get_latency_fn = memory::find_vfunc<fn>(channel, 9);

    return get_latency_fn(channel, 0) + get_latency_fn(channel, 1);
}

key_values* c_tf2::create_key_values(const char* name)
{
    if (!g_sigs->key_values_alloc || !g_sigs->key_values_ctor)
        return nullptr;

    using alloc_fn = void* (__fastcall*)(size_t);
    using ctor_fn = key_values* (__fastcall*)(void*, const char*);

    void* memory = reinterpret_cast<alloc_fn>(g_sigs->key_values_alloc)(0x40);

    if (!memory)
        return nullptr;

    return reinterpret_cast<ctor_fn>(g_sigs->key_values_ctor)(memory, name);
}

void c_tf2::key_values_set_string(key_values* kv, const char* key, const char* value)
{
    if (!kv || !g_sigs->key_values_set_string)
        return;

    using fn = void(__fastcall*)(key_values*, const char*, const char*);
    reinterpret_cast<fn>(g_sigs->key_values_set_string)(kv, key, value);
}

float c_tf2::attrib_hook_value(float value, const char* name, void* entity)
{
    constexpr uptr attributes_offset = 0xB8;
    constexpr int apply_attribute_float_index = 16;

    if (!g_sigs->alloc_pooled_string || !entity || !name)
        return value;

    void* iface = *reinterpret_cast<void**>(reinterpret_cast<uptr>(entity) + attributes_offset);

    if (!iface)
        return value;

    void* manager = memory::find_vfunc<void* (__fastcall*)(void*)>(iface, 0)(iface);

    if (!manager)
        return value;

    using alloc_fn = const char* (__fastcall*)(const char*);
    using apply_fn = float(__fastcall*)(void*, float, void*, const char*, void*);

    const char* pooled = reinterpret_cast<alloc_fn>(g_sigs->alloc_pooled_string)(name);

    return memory::find_vfunc<apply_fn>(manager, apply_attribute_float_index)(manager, value, entity, pooled, nullptr);
}