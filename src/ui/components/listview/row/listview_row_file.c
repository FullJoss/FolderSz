#include "components/listview/row/file.h"

static void format_size(uint64_t bytes, wchar_t* buf, size_t buf_len);

void lv_draw_row_file(Renderer* r, LV_Columns* cols, void* rowraw, RectF* bounds) {
    // Icon File
    ElementFile* row = (ElementFile*)rowraw;
    float icon_size = 18.0f;
    float icon_padd_left = 8.0f;
    float icon_y = bounds->top + (rectF_height(bounds) - icon_size) / 2.0f;
    RectF rect_icon = { 
        bounds->left + icon_padd_left, 
        icon_y,
        bounds->left + icon_padd_left + icon_size,
        icon_y + icon_size
    };
    renderer_draw_os_image(r, rect_icon, row->indexIcon);

    // Text
    RectF textBounds = { 0 };
    textBounds.top = bounds->top;
    textBounds.bottom = bounds->bottom;

    const float paddingLeft = 8.0f;
    float x = paddingLeft + icon_size + 8.0f;
    const float gap = 16.0f;
    for (size_t col = 0; col < cols->count; col++) {
        float width = cols->ptr[col].width;
        if (col == 0)
            width -= paddingLeft + icon_size + 8.0f;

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
        swprintf(buf, buf_len, L"%llu octets", bytes);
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