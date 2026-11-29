#pragma once

#include "../../../../inc/link.h"

#include <vector>

class c_movement_simulation
{
public:
    bool initialize(c_entity* player);
    void restore();
    void run_tick(float time_to_target = 0.0f);
    void record(c_entity* player);

    const vec3& get_origin() const { return m_move_data.m_vec_abs_origin; }
    bool is_running() const { return m_running; }

private:
    void prepare_player();
    void setup_move_data();
    void store_fields();
    void restore_fields();
    void setup_strafe_prediction();
    bool get_record_yaw(int index, float& yaw) const;

    static constexpr int max_players = 65;
    static constexpr int max_records = 5;

    struct velocity_history_t
    {
        float simulation_time = 0.0f;
        int count = 0;
        vec3 velocity[max_records]{};
    };

    velocity_history_t m_history[max_players]{};

    float m_yaw_turn_rate = 0.0f;
    bool m_on_ground = false;

    c_entity* m_player = nullptr;
    c_move_data m_move_data{};
    std::vector<unsigned char> m_snapshot{};
    std::vector<unsigned char> m_fields{};
    bool m_running = false;
    bool m_ducked = false;
    float m_model_scale = 0.0f;

    bool m_saved_in_prediction = false;
    bool m_saved_first_time = false;
    float m_saved_frame_time = 0.0f;
};

singleton_feature(movement_simulation, c_movement_simulation);
