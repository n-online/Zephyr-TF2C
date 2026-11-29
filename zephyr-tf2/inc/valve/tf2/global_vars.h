#pragma once

class c_save_restore_data;

class c_global_vars_base
{
public:
    float realtime;
    int frame_count;
    float absolute_frametime;
    float curtime;
    float frame_time;
    int max_clients;
    int tick_count;
    float interval_per_tick;
    float interpolation_amount;
    int sim_ticks_this_frame;
    int network_protocol;
    c_save_restore_data* save_data;
    bool client;
    int timestamp_networking_base;
    int timestamp_randomize_window;
};