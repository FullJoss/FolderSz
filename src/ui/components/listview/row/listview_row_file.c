#include "components/listview/row/file.h"

static void format_size(uint64_t bytes, wchar_t* buf, size_t buf_len);

void lv_draw_row_file(Renderer* r, LV_Columns* cols, void* rowraw, RectF* bounds) {
    // Icon File
    ElementFile* row = (ElementFile*)rowraw;
    renderer_draw_os_image(r, (*bounds), row->indexIcon);

    // Text
    RectF textBounds = { 0 };
    textBounds.top = bounds->top;
    textBounds.bottom = bounds->bottom;

    const float paddingLeft = 8.0f + 5.0f;
    float x = paddingLeft + ICON_SIZE;
    const float gap = 16.0f;
    for (int col = 0; col < cols->count; col++) {
        float width = cols->ptr[col].width;
        if (col == 0)
            width -= paddingLeft + ICON_SIZE;

        textBounds.left = bounds->left + x;
        textBounds.right = bounds->left + x + width;

        ColorIndex text_color = row->flags & ElementDirWithoutSize ? IC_TEXT_MUTED : IC_TEXT;
        
        switch(col)
        {
        case 0:
            renderer_text(r, row->name, textBounds, text_color);
            break;
        case 1:
        {
            wchar_t buffer[32];
            format_size(row->size, buffer, 32);
            renderer_text(r, buffer, textBounds, text_color);
            break;
        }
        }

        x += width + gap;
    }
}

static void format_size(uint64_t bytes, wchar_t* buf, size_t buf_len) {
    if (bytes < 1024) {
        swprintf(buf, buf_len, L"%llu o", bytes);
    }
    else if (bytes < 1024 * 1024) {
        swprintf(buf, buf_len, L"%.1f Ko", bytes / 1024.0);
    }
    else if (bytes < 1024 * 1024 * 1024) {
        swprintf(buf, buf_len, L"%.1f Mo", bytes / (1024.0 * 1024.0));
    }
    else {
        swprintf(buf, buf_len, L"%.2f Go", bytes / (1024.0 * 1024.0 * 1024.0));
    }
}