#pragma once
#include "components/listview/defs.h"
#include <stdint.h>

RectF get_thumb(ListView* lv);
float get_next_scroll(ListView* lv, float ymouse);
bool find_row_by_key(ListView* lv, wchar_t key);
void sort(ListView* lv);
void select_item(ListView* lv, int y);
void select_row_by_key(ListView* lv, uint64_t keycode, WindowContext* winCtx);
int search_item_by_coord(ListView* lv, float ymouse);
int search_column_x_collision(LV_Columns* columns, float xmouse, float initial);
void copyRawToVec(void* raw, size_t n, Vec_Ptr* vec, size_t sizeElement);