#include "components/listview/row/file.h"
#include "window.h"
#include "dialog.h"
#include "event.h"

static void format_size(uint64_t bytes, wchar_t* buf, size_t buf_len);
static void BackParentDirectory(wchar_t* path);
static inline size_t LastAntiSlashSearch(wchar_t* path, size_t len);
static inline void CutPath(wchar_t* path, size_t index);
static inline void ExploreOrExecute(HWND hwnd, ElementFile* elem, wchar_t* buffer, ListView* lv);

void lv_row_file_draw(Renderer* r, LV_Columns* cols, void* rowraw, RectF* bounds) {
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


void lv_row_file_dbl_click(ListView* lv, WindowContext* ctx) {
    if (lv->rows.idx_select < 0 || lv->rows.idx_select >= lv->rows.count)
        return;

    ElementFile* elem = lv->sortedRows.data[lv->rows.idx_select];

    if (elem->flags & (ElementCache | ElementPartition)) {
        return;
    }

    static wchar_t buffer[MAX_PATH];
    static wchar_t bufferCurrentPath[MAX_PATH];
    wcscpy_s(bufferCurrentPath, MAX_PATH, ctx->window->title);

    if (elem->flags & ElementParentDirectory) {
        BackParentDirectory(bufferCurrentPath);
        StartScanFolder(ctx->window, bufferCurrentPath, lv);
        return;
    }

    PathCombineW(buffer, bufferCurrentPath, elem->name);

    ExploreOrExecute(elem, lv, ctx->window, buffer);
}

static void BackParentDirectory(wchar_t* path) {
    size_t len = wcslen(path);

    const size_t minLen = wcslen(L"C:\\");

    if (len <= minLen) return;

    while (len > minLen && path[len - 1] == L'\\') {
        len--;
    }

    size_t iLastSlash = LastAntiSlashSearch(path, len);

    if (iLastSlash > 0) {
        CutPath(path, iLastSlash);
    }
}

static inline size_t LastAntiSlashSearch(wchar_t* path, size_t len) {
    for (size_t i = len; i > 0; i--) {
        if (path[i] == L'\\') {
            return i;
        }
    }

    return 0;
}

static inline void ExploreOrExecute(ElementFile* elem, ListView* lv, Window* window, wchar_t* buffer) {
    if (elem->flags & ElementDirectory) {

        if (elem->flags & ElementSystem) {
            bool user_has_accepted = messageBox_confirm(L"This is a system folder, do you want to continue?", false);
            if (!user_has_accepted) return;
        }
        StartScanFolder(window, buffer, lv);
    }
    else {
        if (!window_execute_file(window, buffer)) {
            messageBox_error(L"Error to open this file", L"Execution error");
        }
    }
}

static inline void CutPath(wchar_t* path, size_t index) {
    if (index == 2 && path[1] == L':') {
        path[3] = L'\0';
    }
    else {
        path[index] = L'\0';
    }
}

static void format_size(uint64_t bytes, wchar_t* buf, size_t buf_len) {
    if (bytes < 1024U) {
        swprintf(buf, buf_len, L"%llu octets", bytes);
    }
    else if (bytes < 1024U * 1024U) {
        swprintf(buf, buf_len, L"%.1f Ko", bytes / 1024.0);
    }
    else if (bytes < 1024U * 1024U * 1024U) {
        swprintf(buf, buf_len, L"%.1f Mo", bytes / (1024.0 * 1024.0));
    }
    else {
        swprintf(buf, buf_len, L"%.2f Go", bytes / (1024.0 * 1024.0 * 1024.0));
    }
}