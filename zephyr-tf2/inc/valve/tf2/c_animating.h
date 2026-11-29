#pragma once
#include "c_entity.h"

class i_material;
class key_values;
struct vcollide_t;
struct model_t;
class c_game_trace;
struct cplane_t;
using trace_t = c_game_trace;
struct virtualmodel_t;
using byte = unsigned char;
struct virtualterrainparams_t;
class c_phys_collide;
using mdl_handle_t = unsigned short;
class c_utl_buffer;
class i_client_renderable;

class CStudioHdr;

struct mstudiobbox_t
{
    int bone;
    int group;
    vec3 bbmin;
    vec3 bbmax;
    int szhitboxnameindex;
    int unused[3];
    float radius;
    int unused2[4];
};

struct mstudiohitboxset_t
{
    int sznameindex;
    inline char* psz_name() { return (sznameindex) ? (char*)(((byte*)this) + sznameindex) : nullptr; }
    int numhitboxes;
    int hitboxindex;
    inline mstudiobbox_t* pHitbox(int i) const { return (mstudiobbox_t*)(((byte*)this) + hitboxindex) + i; }
};

struct studiohdr2_t
{
    int numsrcbonetransform;
    int srcbonetransformindex;
    int illumpositionattachmentindex;
    inline int illum_position_attachment_index() const { return illumpositionattachmentindex; }
    float fl_max_eye_deflection;
    inline float max_eye_deflection() const { return fl_max_eye_deflection != 0.0f ? fl_max_eye_deflection : 0.866f; }
    int linearboneindex;
    int sznameindex;
    inline char* psz_name() { return (sznameindex) ? (char*)(((byte*)this) + sznameindex) : nullptr; }
    int m_n_bone_flex_driver_count;
    int m_n_bone_flex_driver_index;
    int reserved[56];
};

struct studiohdr_t
{
    int id;
    int version;
    int checksum;
    inline const char* psz_name(void) const { return name; }
    char name[64];
    int length;
    vec3 eyeposition;
    vec3 illumposition;
    vec3 hull_min;
    vec3 hull_max;
    vec3 view_bbmin;
    vec3 view_bbmax;
    int flags;
    int numbones;
    int boneindex;
    int numbonecontrollers;
    int bonecontrollerindex;
    int numhitboxsets;
    int hitboxsetindex;

    inline mstudiohitboxset_t* pHitboxSet(int i) const
    {
        return (mstudiohitboxset_t*)(((byte*)this) + hitboxsetindex) + i;
    };

    inline mstudiobbox_t* pHitbox(int i, int set) const
    {
        mstudiohitboxset_t const* s = pHitboxSet(set);
        if (!s)
            return nullptr;

        return s->pHitbox(i);
    };

    inline int iHitboxCount(int set) const
    {
        mstudiohitboxset_t const* s = pHitboxSet(set);
        if (!s)
            return 0;

        return s->numhitboxes;
    };

    int numlocalanim;
    int localanimindex;
    int numlocalseq;
    int localseqindex;
    int activitylistversion;
    int eventsindexed;
    int numtextures;
    int textureindex;
    int numcdtextures;
    int cdtextureindex;
    int numskinref;
    int numskinfamilies;
    int skinindex;
    int numbodyparts;
    int bodypartindex;
    int numlocalattachments;
    int localattachmentindex;
    int numlocalnodes;
    int localnodeindex;
    int localnodenameindex;
    int numflexdesc;
    int flexdescindex;
    int numflexcontrollers;
    int flexcontrollerindex;
    int numflexrules;
    int flexruleindex;
    int numikchains;
    int ikchainindex;
    int nummouths;
    int mouthindex;
    int numlocalposeparameters;
    int localposeparamindex;
    int surfacepropindex;
    int keyvalueindex;
    int keyvaluesize;
    int numlocalikautoplaylocks;
    int localikautoplaylockindex;
    float mass;
    int contents;
    int numincludemodels;
    int includemodelindex;
    void* virtualModel;
    int szanimblocknameindex;
    int numanimblocks;
    int animblockindex;
    void* animblockModel;
    int bonetablebynameindex;
    void* pVertexBase;
    void* pIndexBase;
    byte constdirectionallightdot;
    byte rootLOD;
    byte numAllowedRootLODs;
    byte unused[1];
    int unused4;
    int numflexcontrollerui;
    int flexcontrolleruiindex;
    float flVertAnimFixedPointScale;
    int unused3[1];
    int studiohdr2index;
    studiohdr2_t* pStudioHdr2() const { return (studiohdr2_t*)(((byte*)this) + studiohdr2index); }
};

class i_model_load_callback
{
public:
    virtual void on_model_load_complete(const model_t* model) = 0;
};

class c_ref_counted_model_index
{
private:
    int index;
public:
    c_ref_counted_model_index() : index(-1) {}
    ~c_ref_counted_model_index() { set(-1); }

    c_ref_counted_model_index(const c_ref_counted_model_index& src) : index(-1) { set(src.index); }
    c_ref_counted_model_index& operator=(const c_ref_counted_model_index& src) { set(src.index); return *this; }

    explicit c_ref_counted_model_index(int i) : index(-1) { set(i); }
    c_ref_counted_model_index& operator=(int i) { set(i); return *this; }

    int get() const { return index; }
    void set(int i);
    void clear() { set(-1); }

    operator int() const { return index; }
};

class i_v_model_info
{
public:
    virtual ~i_v_model_info(void) {}
    virtual const model_t* get_model(int model_index) = 0;
    virtual int get_model_index(const char* name) const = 0;
    virtual const char* get_model_name(const model_t* model) const = 0;
    virtual vcollide_t* get_v_collide(const model_t* model) = 0;
    virtual vcollide_t* get_v_collide(int model_index) = 0;
    virtual void get_model_bounds(const model_t* model, vec3& mins, vec3& maxs) const = 0;
    virtual void get_model_render_bounds(const model_t* model, vec3& mins, vec3& maxs) const = 0;
    virtual int get_model_frame_count(const model_t* model) const = 0;
    virtual int get_model_type(const model_t* model) const = 0;
    virtual void* get_model_extra_data(const model_t* model) = 0;
    virtual bool model_has_material_proxy(const model_t* model) const = 0;
    virtual bool is_translucent(model_t const* model) const = 0;
    virtual bool is_translucent_two_pass(const model_t* model) const = 0;
    virtual void recompute_translucency(const model_t* model, int skin, int body, void* client_renderable, float instance_alpha_modulate = 1.0f) = 0;
    virtual int get_model_material_count(const model_t* model) const = 0;
    virtual void get_model_materials(const model_t* model, int count, i_material** materials) = 0;
    virtual bool is_model_vertex_lit(const model_t* model) const = 0;
    virtual const char* get_model_key_value_text(const model_t* model) = 0;
    virtual bool get_model_key_value(const model_t* model, c_utl_buffer& buf) = 0;
    virtual float get_model_radius(const model_t* model) = 0;
    virtual const studiohdr_t* find_model(const studiohdr_t* studio_hdr, void** cache, const char* model_name) const = 0;
    virtual const studiohdr_t* find_model(void* cache) const = 0;
    virtual virtualmodel_t* get_virtual_model(const studiohdr_t* studio_hdr) const = 0;
    virtual byte* get_anim_block(const studiohdr_t* studio_hdr, int block) const = 0;
    virtual void get_model_material_color_and_lighting(const model_t* model, vec3 const& origin, QAngle const& angles, trace_t* trace, vec3& lighting, vec3& mat_color) = 0;
    virtual void get_illumination_point(const model_t* model, i_client_renderable* renderable, vec3 const& origin, QAngle const& angles, vec3* lighting_center) = 0;
    virtual int get_model_contents(int model_index) = 0;
    virtual studiohdr_t* get_studiomodel(const model_t* mod) = 0;
    virtual int get_model_sprite_width(const model_t* model) const = 0;
    virtual int get_model_sprite_height(const model_t* model) const = 0;
    virtual void set_level_screen_fade_range(float min_size, float max_size) = 0;
    virtual void get_level_screen_fade_range(float* min_area, float* max_area) const = 0;
    virtual void set_view_screen_fade_range(float min_size, float max_size) = 0;
    virtual unsigned char compute_level_screen_fade(const vec3& abs_origin, float radius, float fade_scale) const = 0;
    virtual unsigned char compute_view_screen_fade(const vec3& abs_origin, float radius, float fade_scale) const = 0;
    virtual int get_autoplay_list(const studiohdr_t* studio_hdr, unsigned short** autoplay_list) const = 0;
    virtual c_phys_collide* get_collide_for_virtual_terrain(int index) = 0;
    virtual bool is_using_fb_texture(const model_t* model, int skin, int body, void* client_renderable) const = 0;
    virtual const model_t* find_or_load_model(const char* name) { return nullptr; }
    virtual void init_dynamic_models() {}
    virtual void shutdown_dynamic_models() {}
    virtual void add_dynamic_model(const char* name, int model_index = -1) {}
    virtual void reference_model(int model_index) {}
    virtual void unreference_model(int model_index) {}
    virtual void cleanup_dynamic_models(bool force = false) {}
    virtual mdl_handle_t get_cache_handle(const model_t* model) const = 0;
    virtual int get_brush_model_plane_count(const model_t* model) const = 0;
    virtual void get_brush_model_plane(const model_t* model, int index, cplane_t& plane, vec3* origin) const = 0;
    virtual int get_surfaceprops_for_virtual_terrain(int index) = 0;
    virtual void on_level_change() = 0;
    virtual int get_model_client_side_index(const char* name) const = 0;
    virtual int register_dynamic_model(const char* name, bool client_side) = 0;
    virtual bool is_dynamic_model_loading(int model_index) = 0;
    virtual void add_ref_dynamic_model(int model_index) = 0;
    virtual void release_dynamic_model(int model_index) = 0;
    virtual bool register_model_load_callback(int model_index, i_model_load_callback* callback, bool call_immediately_if_loaded = true) = 0;
    virtual void unregister_model_load_callback(int model_index, i_model_load_callback* callback) = 0;
};

class i_v_model_info_client : public i_v_model_info
{
public:
    virtual void on_dynamic_models_string_table_change(int string_index, const char* string, const void* data) = 0;
    virtual const model_t* find_or_load_model(const char* name) = 0;
};

class c_base_animating : public c_entity
{
public:
    netvar(m_n_sequence, int, "DT_BaseAnimating", "m_nSequence");
    netvar(m_n_force_bone, int, "DT_BaseAnimating", "m_nForceBone");
    netvar(m_vec_force, vec3, "DT_BaseAnimating", "m_vecForce");
    netvar(m_n_skin, int, "DT_BaseAnimating", "m_nSkin");
    netvar(m_n_body, int, "DT_BaseAnimating", "m_nBody");
    netvar(m_n_hitbox_set, int, "DT_BaseAnimating", "m_nHitboxSet");
    netvar(m_fl_model_scale, float, "DT_BaseAnimating", "m_flModelScale");
    netvar(m_fl_model_width_scale, float, "DT_BaseAnimating", "m_flModelWidthScale");
    netvar(m_fl_playback_rate, float, "DT_BaseAnimating", "m_flPlaybackRate");
    netvar(m_fl_encoded_controller, void*, "DT_BaseAnimating", "m_flEncodedController");
    netvar(m_b_client_side_animation, bool, "DT_BaseAnimating", "m_bClientSideAnimation");
    netvar(m_b_client_side_frame_reset, bool, "DT_BaseAnimating", "m_bClientSideFrameReset");
    netvar(m_n_new_sequence_parity, int, "DT_BaseAnimating", "m_nNewSequenceParity");
    netvar(m_n_reset_events_parity, int, "DT_BaseAnimating", "m_nResetEventsParity");
    netvar(m_n_muzzle_flash_parity, int, "DT_BaseAnimating", "m_nMuzzleFlashParity");
    netvar(m_h_lighting_origin, c_base_handle, "DT_BaseAnimating", "m_hLightingOrigin");
    netvar(m_h_lighting_origin_relative, c_base_handle, "DT_BaseAnimating", "m_hLightingOriginRelative");
    netvar(m_fl_cycle, float, "DT_BaseAnimating", "m_flCycle");
    netvar(m_fade_min_dist, float, "DT_BaseAnimating", "m_fadeMinDist");
    netvar(m_fade_max_dist, float, "DT_BaseAnimating", "m_fadeMaxDist");
    netvar(m_fl_fade_scale, float, "DT_BaseAnimating", "m_flFadeScale");

    int get_hitbox_group(int hitbox_index);
    int get_num_of_hitboxes();
    vec3 get_hitbox_pos(int hitbox_index);
    void get_hitbox_info(int hitbox_index, vec3* center, vec3* mins, vec3* maxs, matrix3x4* matrix);
    std::array<float, 24>& m_fl_pose_parameter();
    studiohdr_t* get_model_ptr();
    float frame_advance(float interval);
    void get_bone_position(int bone_index, vec3& origin, QAngle& angles);
};

class c_base_animating_overlay : public c_base_animating
{
public:

};

class c_currency_pack : public c_base_animating
{
public:
    netvar(m_b_distributed, bool, "DT_CurrencyPack", "m_bDistributed");
};