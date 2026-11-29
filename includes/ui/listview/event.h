#include "listview/defs.h"
#include "geometry.h"
#include <stdint.h>

ActionResult listview_on_mouse_left_down(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_left_up(ListView* listView);
ActionResult listview_on_mouse_dbl_click(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_move(ListView* listView, PointF mouse);
ActionResult listview_on_mouse_wheel(ListView* listView, PointF mouse, float wheelDelta);
ActionResult listview_on_key_down(ListView* listView, uint64_t keycode);

void listview_update(ListView* lv, LV_Row_Vec* newlist);
