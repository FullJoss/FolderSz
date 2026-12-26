#pragma once
#include "window/defs.h"
#include "geometry.h"
#include <wchar.h>

Window* win_create(const wchar_t* title, unsigned width, unsigned height);
Window* win_child_create(const wchar_t* title, unsigned width, unsigned height, Window* parent);

int window_run(Window* window, bool* shouldRun);
void window_initialize(Window* window, Window* parent);
void window_hide(Window* window);
void window_invalidate(Window* window, RectF* rdirty);
void window_beep(Window* window);
void window_track_mouse_start(Window* window);
void window_track_mouse_stop(Window* window);
void window_set_title(Window* window, wchar_t* title);
bool window_execute_file(Window* window, wchar_t* filepath);
void window_resize(Window* window, unsigned w, unsigned h);

size_t window_add(Window* window, Component* comp);