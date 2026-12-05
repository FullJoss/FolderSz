#pragma once
#include "components/listview/defs.h"

typedef enum
{
    ElementInvalid = 0,
    ElementDirectory = 1 << 0,
    ElementSystem = 1 << 1,
    ElementPartition = 1 << 2,
    ElementCache = 1 << 3,
    ElementParentDirectory = (1 << 4),
    ElementDirWithoutSize = (1 << 5),
} ElementFlags;

typedef struct {
	LV_Row_Base base;
	int i_hIcon;
    ElementFlags flags;
} LV_Row_File;

void lv_draw_row_file(Renderer* r, LV_Columns* cols, void* rowraw, RectF* bounds) {
    // Icon File
    LV_Row_File* row = (LV_Row_File*)rowraw;
    renderer_draw_os_image(r, (*bounds), row->i_hIcon);

    // Text
    RectF textBounds = { 0 };
    textBounds.top = bounds->top;
    textBounds.bottom = bounds->bottom;

    const float paddingLeft = 8.0f + 5.0f;
    float x = paddingLeft + ICON_SIZE;
    const float gap = 16.0f;
    for (int i = 0; i < cols->count; i++) {
        float width = cols->ptr[i].width;
        if (i == 0)
            width -= paddingLeft + ICON_SIZE;

        textBounds.left = bounds->left + x;
        textBounds.right = bounds->left + x + width;

        ColorIndex text_color = row->flags & ElementDirWithoutSize ? IC_TEXT_MUTED : IC_TEXT;
        wchar_t* text_row = row->base.text + row->base.idx_text_column[i];

        renderer_draw_text(r, text_row, textBounds, text_color);

        x += width + gap;
    }
}