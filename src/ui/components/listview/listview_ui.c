#include "components/listview/ui.h"
#include "components/listview/priv.h"
#include "renderer.h"

#include "components/listview/ui_internal.h"

void listview_draw(ListView* lv, Renderer* r) {
    renderer_fill_rect(r, lv->b.bounds, IC_LV_BACKGROUND);

    void** rows = lv->sortedRows.data;
    size_t nb_row = lv->sortedRows.count;

    if (rows && nb_row > 0)
    {
        int totalContentHeight = (int)nb_row * (ROW_HEIGHT + ROW_GAP);
        float viewHeight = rectF_height(&lv->itemsArea);

        RectF rowBounds = { 0 };
        rowBounds.left = lv->itemsArea.left;
        rowBounds.right = lv->itemsArea.right;

        renderer_clip_rect_push(r, lv->itemsArea);

        //IndexRange i_range = getIndexRange(lv, &rcPaint);
        for (int i = 0; i < lv->rows.count; i++) {
            rowBounds.top = lv->itemsArea.top + (i * (ROW_HEIGHT + ROW_GAP)) - lv->scrollPos;
            rowBounds.bottom = rowBounds.top + ROW_HEIGHT;

            if (rowBounds.bottom < lv->itemsArea.top) continue;
            if (rowBounds.top > lv->itemsArea.bottom) break;
            
            if (i == lv->rows.idx_select) {
                renderer_fill_rect(r, rowBounds, IC_LV_ROW_SELECT);
                rowBounds.left += 1.0f;
                rowBounds.right -= 1.0f;
                renderer_draw_rect(r, rowBounds, IC_LV_ROW_SELECT_BORDER, 1.0f);
                rowBounds.left -= 1.0f;
                rowBounds.right += 1.0f;
            }
            else if (i == lv->rows.idx_hover)
                renderer_fill_rect(r, rowBounds, IC_LV_ROW_HOVER);

            lv->on_draw_item(r, &lv->columns, rows[i], &rowBounds);
        }

        renderer_clip_rect_pop(r);

        if (totalContentHeight > viewHeight) {
            drawScrollBar(r, lv, viewHeight, totalContentHeight);
        }
    }

    renderer_draw_rect(r, lv->b.bounds, IC_LV_BORDER, 1.0f);

    drawHeaderTitle(r, &lv->columns, lv->headRect, lv->columns.idx_hover, lv->columns.idx_sort, lv->ascendingSort);
}
