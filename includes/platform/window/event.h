#pragma once
#include "window/defs.h"
#include <stdint.h>


void win_on_create(Window* window);
void win_on_mouse_move(Window* window, PointF mouse);
void win_on_set_dpi(Window* window, int dpiX, int dpiY);
void win_on_mouse_down_left(Window* window, PointF point);
void win_on_mouse_up_left(Window* window, PointF mouse);
void win_on_key_down(Window* window, uint64_t keycode);
void win_on_dbl_clk_left(Window* window, PointF mouse);
void win_on_mouse_wheel(Window* window, float deltaWheel);
void win_on_set_setting(Window* window);
void win_on_mouse_leave(Window* window);
void win_on_paint(Window* window);
void win_on_destroy(Window* window);