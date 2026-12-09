#pragma once
#include "window/defs.h"
#include "geometry.h"
#include <wchar.h>

Window* win_create(const wchar_t* title, unsigned width, unsigned height);
int win_run(Window* window);

void window_invalidate(Window* window);
void window_beep(Window* window);
void window_track_mouse_start(Window* window);
void window_track_mouse_stop(Window* window);
void window_set_title(Window* window, wchar_t* title);

size_t window_add(Window* window, Component* comp);