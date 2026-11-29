#pragma once
#include "../typedefs.h"
#include <cmath>

namespace math
{
    inline constexpr float pi = 3.14159265358979323846f;
    inline constexpr float rad_to_deg = 180.0f / pi;
    inline constexpr float deg_to_rad = pi / 180.0f;

    inline float clamp_angle(float angle)
    {
        while (angle > 180.0f) angle -= 360.0f;
        while (angle < -180.0f) angle += 360.0f;
        return angle;
    }

    inline void clamp_angles(vec3& angles)
    {
        angles.x = (std::clamp)(clamp_angle(angles.x), -89.0f, 89.0f);
        angles.y = clamp_angle(angles.y);
        angles.z = 0.0f;
    }

    inline vec3 calc_angle(const vec3& src, const vec3& dst)
    {
        vec3 delta = dst - src;

        vec3 angles{};
        angles.x = -atan2f(delta.z, sqrtf(delta.x * delta.x + delta.y * delta.y)) * rad_to_deg;
        angles.y = atan2f(delta.y, delta.x) * rad_to_deg;
        angles.z = 0.0f;

        return angles;
    }

    inline float calc_fov(const vec3& view_angles, const vec3& aim_angles)
    {
        vec3 delta{};
        delta.x = clamp_angle(aim_angles.x - view_angles.x);
        delta.y = clamp_angle(aim_angles.y - view_angles.y);

        return sqrtf(delta.x * delta.x + delta.y * delta.y);
    }

    inline void vector_angles(const vec3& forward, vec3& angles)
    {
        if (forward.y == 0.0f && forward.x == 0.0f)
        {
            angles.x = (forward.z > 0.0f) ? 90.0f : 270.0f;
            angles.y = 0.0f;
        }
        else
        {
            angles.y = atan2f(forward.y, forward.x) * rad_to_deg;
            if (angles.y < 0.0f)
                angles.y += 360.0f;

            float dist = sqrtf(forward.x * forward.x + forward.y * forward.y);
            angles.x = atan2f(-forward.z, dist) * rad_to_deg;
            if (angles.x < 0.0f)
                angles.x += 360.0f;
        }

        angles.z = 0.0f;
    }

    inline void angle_vectors(const vec3& angles, vec3* forward, vec3* right = nullptr, vec3* up = nullptr)
    {
        // mossad technology
        float sp = sinf(angles.x * deg_to_rad);
        float cp = cosf(angles.x * deg_to_rad);
        float sy = sinf(angles.y * deg_to_rad);
        float cy = cosf(angles.y * deg_to_rad);

        if (forward)
        {
            forward->x = cp * cy;
            forward->y = cp * sy;
            forward->z = -sp;
        }

        if (right || up)
        {
            float sr = sinf(angles.z * deg_to_rad);
            float cr = cosf(angles.z * deg_to_rad);

            if (right)
            {
                right->x = -sr * sp * cy + cr * sy;
                right->y = -sr * sp * sy - cr * cy;
                right->z = -sr * cp;
            }

            if (up)
            {
                up->x = cr * sp * cy + sr * sy;
                up->y = cr * sp * sy - sr * cy;
                up->z = cr * cp;
            }
        }
    }

    inline void angle_matrix(const vec3& angles, matrix3x4& matrix)
    {
        vec3 forward{}, right{}, up{};
        angle_vectors(angles, &forward, &right, &up);

        matrix[0][0] = forward.x; matrix[0][1] = -right.x; matrix[0][2] = up.x; matrix[0][3] = 0.0f;
        matrix[1][0] = forward.y; matrix[1][1] = -right.y; matrix[1][2] = up.y; matrix[1][3] = 0.0f;
        matrix[2][0] = forward.z; matrix[2][1] = -right.z; matrix[2][2] = up.z; matrix[2][3] = 0.0f;
    }

    inline void concat_transforms(const matrix3x4& a, const matrix3x4& b, matrix3x4& out)
    {
        for (int i = 0; i < 3; ++i)
        {
            out[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
            out[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
            out[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
            out[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3];
        }
    }

    inline void matrix_angles(const matrix3x4& matrix, vec3& angles)
    {
        float forward_x = matrix[0][0];
        float forward_y = matrix[1][0];
        float forward_z = matrix[2][0];
        float left_x = matrix[0][1];
        float left_y = matrix[1][1];
        float left_z = matrix[2][1];
        float up_z = matrix[2][2];

        float xy_dist = sqrtf(forward_x * forward_x + forward_y * forward_y);

        if (xy_dist > 0.001f)
        {
            angles.y = atan2f(forward_y, forward_x) * rad_to_deg;
            angles.x = atan2f(-forward_z, xy_dist) * rad_to_deg;
            angles.z = atan2f(left_z, up_z) * rad_to_deg;
        }
        else
        {
            angles.y = atan2f(-left_x, left_y) * rad_to_deg;
            angles.x = atan2f(-forward_z, xy_dist) * rad_to_deg;
            angles.z = 0.0f;
        }
    }

    inline void get_matrix_origin(const matrix3x4& matrix, vec3& origin)
    {
        origin.x = matrix[0][3];
        origin.y = matrix[1][3];
        origin.z = matrix[2][3];
    }

    inline vec3 remap_val_clamped(float val, float a, float b, float c, float d)
    {
        if (a == b)
            return (val >= b) ? vec3(d, 0, 0) : vec3(c, 0, 0);

        float t = (std::clamp)((val - a) / (b - a), 0.0f, 1.0f);
        return vec3(c + (d - c) * t, 0, 0);
    }
    inline float remap_clamped(float val, float a, float b, float c, float d)
    {
        if (a == b)
            return val >= b ? d : c;

        const float t = (std::clamp)((val - a) / (b - a), 0.0f, 1.0f);
        return c + (d - c) * t;
    }

    inline vec3 velocity_to_angles(const vec3& direction)
    {
        float yaw = 0.0f;
        float pitch = 0.0f;

        if (direction.y == 0.0f && direction.x == 0.0f)
        {
            pitch = direction.z > 0.0f ? 270.0f : 90.0f;
        }
        else
        {
            yaw = atan2f(direction.y, direction.x) * rad_to_deg;
            pitch = atan2f(-direction.z, sqrtf(glm::dot(direction, direction))) * rad_to_deg;

            if (yaw < 0.0f)
                yaw += 360.0f;

            if (pitch < 0.0f)
                pitch += 360.0f;
        }

        return vec3(pitch, yaw, 0.0f);
    }

    inline vec3 angle_to_forward(const vec3& angles)
    {
        vec3 forward{};
        angle_vectors(angles, &forward);
        return forward;
    }
}