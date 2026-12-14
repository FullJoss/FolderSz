#pragma once
#include "components/listview/defs.h"
#include "geometry.h"
#include <stdint.h>

ListView listview_create(LV_Column* column, size_t column_count, size_t sizeItem, CallbackDrawLVItem funcDrawItem);
void listview_add_col(LV_Column* column, wchar_t* name, float widthRatio, CallbackSort sortFunction);

void listview_sort(ListView* lv);
void listview_update(ListView* lv, void* data, unsigned count);
void listview_update_sub_rect(ListView* lv);
