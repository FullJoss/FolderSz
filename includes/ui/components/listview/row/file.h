#pragma once
#include "components/listview/defs.h"
#include "window/defs.h"
#include "type.h"

void lv_row_file_draw(Renderer* r, LV_Columns* cols, void* rowraw, RectF* bounds);
void lv_row_file_dbl_click(ListView* lv, WindowContext* ctx);
static inline wchar_t* lv_row_file_name(void* rowraw) {
    ElementFile* e = rowraw;
    return e->name;
}