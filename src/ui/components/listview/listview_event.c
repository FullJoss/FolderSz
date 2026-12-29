#include "components/listview/defs.h"
#include "components/listview/event.h"
#include "components/listview/priv.h"
#include "components/listview/ui.h"

static ActionResult listview_on_mouse_left_down(ListView* lv, CompContext* ctx);
static ActionResult listview_on_mouse_left_up(ListView* listView, CompContext* ctx);
static ActionResult listview_on_mouse_dbl_click(ListView* lv, CompContext* ctx);
static ActionResult listview_on_mouse_move(ListView* lv, CompContext* ctx);
static ActionResult listview_on_mouse_out(ListView* lv, CompContext* ctx);
static ActionResult listview_on_mouse_wheel(ListView* lv, CompContext* ctx);
static ActionResult listview_on_key_down(ListView* lv, CompContext* ctx);

ListView listview_create(LV_Column* column, size_t column_count, size_t sizeItem, CallbackDrawLVItem funcDrawItem) {
    static VTableComponent vtbl = {
        .on_click_down = listview_on_mouse_left_down,
        .on_click_up = listview_on_mouse_left_up,
        .on_dbl_click = listview_on_mouse_dbl_click,
        .on_key_down = listview_on_key_down,
        .on_mouse_in = NULL,
        .on_mouse_move = listview_on_mouse_move,
        .on_mouse_out = listview_on_mouse_out,
        .on_mouse_wheel = listview_on_mouse_wheel,
        .on_paint = listview_draw
    };

    ListView lv = { 0 };
    lv.b.type = COMP_TYPE_LISTVIEW;
    lv.b.vtbl = &vtbl;
    lv.columns.ptr = column;
    lv.columns.count = column_count;
    lv.columns.idx_hover = -1;
    lv.columns.idx_sort = -1;
    lv.rows.idx_hover = -1;
    lv.rows.idx_select = -1;
    lv.rows.size_item = sizeItem;
    lv.on_draw_item = funcDrawItem;


    return lv;
}

static ActionResult listview_on_mouse_left_down(ListView* lv, CompContext* ctx) {
    PointF mouse = ctx->mouse;
    // Title Header
    if (pt_in_rectF(&lv->headRect, mouse)) {
        lv->columns.idx_sort = search_column_x_collision(&lv->columns, mouse.x, lv->headRect.left);
        lv->ascendingSort = !lv->ascendingSort;
        sort(lv);

        return ACT_RESULT_REDRAW;
    }

    // Items Area
    if (pt_in_rectF(&lv->itemsArea, mouse)) {
        select_item(lv, mouse.y);

        return ACT_RESULT_REDRAW;
    }

    // Scroll
    if (!lv->rows.ptr || !lv->enableScroll)
        return ACT_RESULT_NOTHING;

    if (pt_in_rectF(&lv->sbTrack, mouse)) {
        ActionResult rAction = ACT_RESULT_REDRAW;

        lv->isDraggingScroll = true;
        RectF thumb = get_thumb(lv);
        if (pt_in_rectF(&thumb, mouse)) {
            lv->dragYOffset = mouse.y - thumb.top;
            rAction |= ACT_RESULT_TRACK_MOUSE_START;
        }
        else {
            lv->scrollPos = get_next_scroll(lv, mouse.y);
        }

        return rAction;
    }

    return ACT_RESULT_NOTHING;
}

void listview_add_col(LV_Column* column, wchar_t* name, float widthRatio, CallbackSort sortFunction) {
    column->name = name;
    column->widthPercent = widthRatio;
    column->FuncComparison = sortFunction;
}


static ActionResult listview_on_mouse_left_up(ListView* listView, CompContext* ctx) {
    if (listView->isDraggingScroll) {
        listView->isDraggingScroll = false;
        return ACT_RESULT_TRACK_MOUSE_STOP;
    }
    return ACT_RESULT_NOTHING;
}

static ActionResult listview_on_mouse_dbl_click(ListView* lv, CompContext* ctx) {
    PointF mouse = ctx->mouse;
    if (pt_in_rectF(&lv->itemsArea, mouse)) {
        int current_idx = lv->rows.idx_select;
        select_item(lv, mouse.y);
        if (current_idx == lv->rows.idx_select)
        {
            lv->on_dbl_click_item(lv, ctx->win_ctx);
        }

        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

static ActionResult listview_on_mouse_move(ListView* lv, CompContext* ctx) {
    PointF mouse = ctx->mouse;
    // Item
    int newIHover = search_item_by_coord(lv, mouse.y);
    if (newIHover != lv->rows.idx_hover)
    {
        lv->rows.idx_hover = newIHover;
        return ACT_RESULT_REDRAW;
    }

    // Column Header
    if (pt_in_rectF(&lv->headRect, mouse))
    {
        int i_col = search_column_x_collision(&lv->columns, mouse.x, lv->headRect.left);
        if (i_col != lv->columns.idx_hover)
        {
            lv->columns.idx_hover = i_col;
            return ACT_RESULT_REDRAW;
        }
    }
    else if (lv->columns.idx_hover != -1) {
        lv->columns.idx_hover = -1;
        return ACT_RESULT_REDRAW;
    }

    // Scroll Mode : ON
    if (lv->isDraggingScroll && lv->enableScroll) {
        float newScrollPos = get_next_scroll(lv, mouse.y);
        if (newScrollPos != lv->scrollPos) {
            lv->scrollPos = newScrollPos;
            return ACT_RESULT_REDRAW;
        }
    }

    return ACT_RESULT_NOTHING;
}

static ActionResult listview_on_mouse_out(ListView* lv, CompContext* ctx) {
    lv->rows.idx_hover = -1;
    lv->columns.idx_hover = -1;
    return ACT_RESULT_NOTHING;
}

static ActionResult listview_on_mouse_wheel(ListView* lv, CompContext* ctx) {
    if (!lv || !lv->enableScroll) return ACT_RESULT_NOTHING;

    int linesToScroll = 1;
    float scrollSensitivity = linesToScroll * ROW_HEIGHT;
    float pixelScrollAmount = ctx->wheel * scrollSensitivity;

    float newScrollPos = lv->scrollPos - pixelScrollAmount;

    newScrollPos = CLAMP(newScrollPos, 0, lv->maxScrollPos);

    if (newScrollPos != lv->scrollPos) {
        lv->scrollPos = newScrollPos;
        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

static ActionResult listview_on_key_down(ListView* lv, CompContext* ctx) {
    wchar_t key = 0;
    uint64_t keycode = ctx->key;
    if (keycode >= 'A' && keycode <= 'Z')
    {
        wchar_t key = (wchar_t)keycode;
        if (find_row_by_key(lv, key)) {
            return ACT_RESULT_REDRAW;
        }
        else {
            return ACT_RESULT_PLAY_SONG_BEEP;
        }
    } else {
        select_row_by_key(lv, keycode, ctx->win_ctx);
        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

void listview_sort(ListView* lv) {
    if (lv->columns.idx_sort < 0) lv->columns.idx_sort = 0;
    sort(lv);
}

void listview_update(ListView* lv, void* data, unsigned count) {
    // reinitialize
    lv->rows.idx_hover= -1;
    lv->rows.idx_select = -1;
    lv->columns.idx_hover = -1;
    lv->scrollPos = .0f;

    if (count <= 0) {
        lv->rows.count = 0;
    }
    else if (data) {
        // Transfert
        lv->rows.ptr = data;
        lv->rows.count = count;
       
        // Calcul 
        float totalContentH = lv->rows.count * (ROW_HEIGHT + ROW_GAP);
        float viewH = rectF_height(&lv->itemsArea);
        float thumbHeight = (viewH * viewH) / totalContentH;
        float maxScrollPos = totalContentH - viewH;

        lv->sbThumbHeight = max(thumbHeight, MIN_THUMB_HEIGHT);
        lv->maxScrollPos = max(0.0f, maxScrollPos);
        lv->maxThumbY = viewH - lv->sbThumbHeight;
        lv->enableScroll = lv->maxScrollPos > 0;

        if (lv->columns.idx_sort >= 0)
        {
            sort(lv);
        }
        else {
            copyRawToVec(data, count, &lv->sortedRows, lv->rows.size_item);
        }
    }
}

void listview_update_sub_rect(ListView* lv) {
    for (size_t i = 0; i < lv->columns.count; i++) {
        LV_Column* col = lv->columns.ptr + i;
        col->width = rectF_width(&lv->b.bounds) * col->widthPercent;

        col->padding.left = 12.0f;
    }

    lv->headRect = lv->b.bounds;
    lv->headRect.bottom = lv->b.bounds.top + COL_HEADER_HEIGHT;

    lv->itemsArea = lv->b.bounds;
    lv->itemsArea.top += COL_HEADER_HEIGHT;
    lv->itemsArea.right -= SCROLLBAR_WIDTH;
    
    lv->sbTrack = lv->itemsArea;
    lv->sbTrack.left = lv->b.bounds.right - SCROLLBAR_WIDTH;
    lv->sbTrack.right = lv->b.bounds.right;
}