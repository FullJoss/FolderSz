#pragma once
#include "components/listview/defs.h"
#include "components/listview/priv.h"

static inline void drawHeaderTitle(Renderer* r, LV_Columns* columns, RectF bounds, int indexHover, int indexSort, bool isAscending);
static inline void drawScrollBar(Renderer* r, ListView* lv, int viewHeight, int totalContentHeight);
static inline void moveRectHorizontal(RectF* rect, const RectF limit, float width, float value);
static inline IndexRange getIndexRange(ListView* lv, RectF* rcPaint);

static inline void drawScrollBar(Renderer* r, ListView* lv, int viewHeight, int totalContentHeight) {
    renderer_fill_rect(r, lv->sbTrack, IC_LV_TRACK);

    RectF sbThumb = get_thumb(lv);
    renderer_fill_rect(r, sbThumb, IC_LV_THUMB);

    if (lv->isDraggingScroll)
        renderer_draw_rect(r, sbThumb, IC_LV_THUMB_DRAG, -1.0f);
}

static inline void drawHeaderTitle(Renderer* r, LV_Columns* columns, RectF bounds, int indexHover, int indexSort, bool isAscending) {

    if (!columns || !columns->ptr || columns->count == 0) return;

    RectF headerZone = bounds;
    headerZone.bottom = bounds.top + COL_HEADER_HEIGHT;

    renderer_fill_rect(r, headerZone, IC_LV_HEAD);

    const float padding_left = 20;
    float lastX = headerZone.left;

    RectF titleZone = headerZone;
    RectF textZone = headerZone;

    for (int i = 0; i < columns->count; i++) {
        LV_Column* column = columns->ptr + i;

        moveRectHorizontal(&titleZone, bounds, column->width, lastX);
        moveRectHorizontal(&textZone, bounds, column->width, lastX + column->padding.left);

        if (i == indexHover)
            renderer_fill_rect(r, titleZone, IC_LV_HEAD_HOVER);

        renderer_draw_rect(r, titleZone, IC_LV_BORDER, 1.0f);

        if (i == indexSort) {
            float xCenter = titleZone.right - padding_left;
            float yCenter = titleZone.top + rectF_height(&titleZone) / 2.0f;
            renderer_draw_arrow(r, xCenter, yCenter, isAscending, IC_LV_ROW_SELECT_BORDER);
        }

        renderer_text(r, column->name, textZone, IC_TEXT);
        lastX += column->width;
    }
}

static inline IndexRange getIndexRange(ListView* lv, RectF* rcPaint) {
    int paintTopVirtual = (rcPaint->top - lv->itemsArea.top) + lv->scrollPos;
    int paintBottomVirtual = (rcPaint->bottom - lv->itemsArea.top) + lv->scrollPos;

    int fullRowHeight = ROW_HEIGHT + ROW_GAP;

    int startIndex = paintTopVirtual / fullRowHeight;

    // integer division rounding up
    unsigned endIndex = (paintBottomVirtual + fullRowHeight - 1) / fullRowHeight;

    if (startIndex < 0) startIndex = 0;
    if (endIndex >= lv->rows.count) endIndex = lv->rows.count - 1;

    IndexRange r = { startIndex, endIndex };
    return r;
}

static inline void moveRectHorizontal(RectF* rect, const RectF limit, float width, float value) {
    rect->left = value;
    rect->right = value + width;

    rect->left = max(rect->left, limit.left);
    rect->right = min(rect->right, limit.right);
}

static inline void updateLvRect(ListView* lv) {
    RectF area = lv->itemsArea;
    RectF bounds = lv->b.bounds;

    // RectF
    lv->itemsArea = (RectF){
        bounds.left,
        bounds.top + COL_HEADER_HEIGHT,
        bounds.right - SCROLLBAR_WIDTH,
        bounds.bottom
    };
    lv->headRect = (RectF){
        bounds.left,
        bounds.top,
        bounds.right,
        bounds.top + COL_HEADER_HEIGHT
    };
    lv->sbTrack = (RectF){
        area.right,
        area.top,
        bounds.right,
        area.bottom
    };
}