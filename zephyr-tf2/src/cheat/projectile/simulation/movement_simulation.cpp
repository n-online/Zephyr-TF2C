#include "movement_simulation.h"

#include <cstring>

namespace
{
    constexpr c_base_handle null_handle = 0xFFFFFFFFu;

    float get_speed_2d(const vec3& v)
    {
        return sqrtf(v.x * v.x + v.y * v.y);
    }
}

void c_movement_simulation::prepare_player()
{

}

void c_movement_simulation::setup_move_data()
{

}

bool c_movement_simulation::initialize(c_entity* player)
{
     return false;
}

void c_movement_simulation::restore()
{

}

void c_movement_simulation::run_tick()
{

}
