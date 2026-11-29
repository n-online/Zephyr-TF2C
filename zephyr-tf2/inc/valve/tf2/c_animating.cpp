#include "c_animating.h"

#include "../link.h"

int c_base_animating::get_hitbox_group(int hitbox_index)
{
    auto model = get_model();
    if (!model)
        return -1;

    auto hdr = g_tf2.model_info_client->get_studiomodel(model);
    if (!hdr)
        return -1;

    auto set = hdr->pHitboxSet(m_n_hitbox_set());
    if (!set)
        return -1;

    auto box = set->pHitbox(hitbox_index);
    if (!box)
        return -1;

    return box->group;
}

int c_base_animating::get_num_of_hitboxes()
{
    auto model = get_model();
    if (!model)
        return 0;

    auto hdr = g_tf2.model_info_client->get_studiomodel(model);
    if (!hdr)
        return 0;

    auto set = hdr->pHitboxSet(m_n_hitbox_set());
    if (!set)
        return 0;

    return set->numhitboxes;
}

vec3 c_base_animating::get_hitbox_pos(int hitbox_index)
{
    auto model = get_model();
    if (!model)
        return {};

    auto hdr = g_tf2.model_info_client->get_studiomodel(model);
    if (!hdr)
        return {};

    auto set = hdr->pHitboxSet(m_n_hitbox_set());
    if (!set)
        return {};

    if (hitbox_index < 0 || hitbox_index >= set->numhitboxes)
        return {};

    auto box = set->pHitbox(hitbox_index);
    if (!box)
        return {};

    if (box->bone < 0 || box->bone >= 128)
        return {};

    matrix3x4 bone_matrix[128] = {};

    if (!setup_bones(bone_matrix, 128, BONE_USED_BY_ANYTHING, g_tf2.global_vars->curtime))
        return {};

    const auto& mins = box->bbmin;
    const auto& maxs = box->bbmax;

    float x = (mins.x + maxs.x) * 0.5f;
    float y = (mins.y + maxs.y) * 0.5f;
    float z = (mins.z + maxs.z) * 0.5f;

    auto& m = bone_matrix[box->bone];

    return {
        m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
        m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
        m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3]
    };
}

void c_base_animating::get_hitbox_info(int hitbox_index, vec3* center, vec3* mins, vec3* maxs, matrix3x4* matrix)
{
    auto model = get_model();
    if (!model)
        return;

    auto hdr = g_tf2.model_info_client->get_studiomodel(model);
    if (!hdr)
        return;

    auto set = hdr->pHitboxSet(m_n_hitbox_set());
    if (!set || hitbox_index < 0 || hitbox_index >= set->numhitboxes)
        return;

    auto box = set->pHitbox(hitbox_index);
    if (!box || box->bone < 0 || box->bone >= 128)
        return;

    matrix3x4 bone_matrix[128] = {};
    if (!setup_bones(bone_matrix, 128, BONE_USED_BY_ANYTHING, g_tf2.global_vars->curtime))
        return;

    if (mins)
        *mins = box->bbmin;

    if (maxs)
        *maxs = box->bbmax;

    auto& m = bone_matrix[box->bone];

    if (center)
    {
        float x = (box->bbmin.x + box->bbmax.x) * 0.5f;
        float y = (box->bbmin.y + box->bbmax.y) * 0.5f;
        float z = (box->bbmin.z + box->bbmax.z) * 0.5f;

        *center = {
            m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
            m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
            m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3]
        };
    }

    if (matrix)
        *matrix = m;
}

std::array<float, 24>& c_base_animating::m_fl_pose_parameter() {
    static int offset = netvars->get_netvar("DT_BaseAnimating", "m_flPoseParameter");
    return *reinterpret_cast<std::array<float, 24>*>(reinterpret_cast<std::uintptr_t>(this) + offset);
}

studiohdr_t* c_base_animating::get_model_ptr() {
    static int offset = netvars->get_netvar("DT_BaseAnimating", "m_nMuzzleFlashParity") + 16;
    return *reinterpret_cast<studiohdr_t**>(reinterpret_cast<std::uintptr_t>(this) + offset);
}

float c_base_animating::frame_advance(float interval) {
    return reinterpret_cast<float(__fastcall*)(void*, float)>(g_sigs->c_base_animating_frame_advance)(this, interval);
}

void c_base_animating::get_bone_position(int bone_index, vec3& origin, QAngle& angles) {
    reinterpret_cast<void(__fastcall*)(void*, int, vec3&, QAngle&)>(g_sigs->c_base_animating_get_bone_position)(this, bone_index, origin, angles);
}