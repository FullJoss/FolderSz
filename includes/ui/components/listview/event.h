#pragma once
#include "components/listview/defs.h"
#include "geometry.h"
#include <stdint.h>

ActionResult listview_on_mouse_left_down(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_left_up(ListView* listView);
ActionResult listview_on_mouse_dbl_click(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_move(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_wheel(ListView* listView, PointF mouse, float wheelDelta);
ActionResult listview_on_key_down(ListView* listView, uint64_t keycode);

void listview_update(ListView* lv, void* data, unsigned count);
void listview_update_sub_rect(ListView* lv);
ListView listview_create(LV_Column* column, size_t column_count);