#pragma once

#include "../typedefs.h"

class overlay_text_t;

// todo: move
struct color_t
{
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
};

class i_v_debug_overlay
{
public:
	virtual void add_entity_text_overlay(int ent_index, int line_offset, float duration, int r, int g, int b, int a, const char* format, ...) = 0;
	virtual void add_box_overlay(const Vector& origin, const Vector& mins, const Vector& max, QAngle const& orientation, int r, int g, int b, int a, float duration) = 0;
	virtual void add_triangle_overlay(const Vector& p1, const Vector& p2, const Vector& p3, int r, int g, int b, int a, bool no_depth_test, float duration) = 0;
	virtual void add_line_overlay(const Vector& origin, const Vector& dest, int r, int g, int b, bool no_depth_test, float duration) = 0;
	virtual void add_text_overlay(const Vector& origin, float duration, const char* format, ...) = 0;
	virtual void add_text_overlay(const Vector& origin, int line_offset, float duration, const char* format, ...) = 0;
	virtual void add_screen_text_overlay(float x_pos, float y_pos, float duration, int r, int g, int b, int a, const char* text) = 0;
	virtual void add_swept_box_overlay(const Vector& start, const Vector& end, const Vector& mins, const Vector& max, const QAngle& angles, int r, int g, int b, int a, float duration) = 0;
	virtual void add_grid_overlay(const Vector& origin) = 0;
	virtual int screen_position(const Vector& point, Vector& screen) = 0;
	virtual int screen_position(float x_pos, float y_pos, Vector& screen) = 0;
	virtual overlay_text_t* get_first(void) = 0;
	virtual overlay_text_t* get_next(overlay_text_t* current) = 0;
	virtual void clear_dead_overlays(void) = 0;
	virtual void clear_all_overlays() = 0;
	virtual void add_text_overlay_rgb(const Vector& origin, int line_offset, float duration, float r, float g, float b, float alpha, const char* format, ...) = 0;
	virtual void add_text_overlay_rgb(const Vector& origin, int line_offset, float duration, int r, int g, int b, int a, const char* format, ...) = 0;
	virtual void add_line_overlay_alpha(const Vector& origin, const Vector& dest, int r, int g, int b, int a, bool no_depth_test, float duration) = 0;
	virtual void add_box_overlay2(const Vector& origin, const Vector& mins, const Vector& max, QAngle const& orientation, const color_t& face_color, const color_t& edge_color, float duration) = 0;
};