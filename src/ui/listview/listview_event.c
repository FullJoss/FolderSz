#include "listview/defs.h"
#include "listview/event.h"
#include "listview/priv.h"

ActionResult listview_on_mouse_left_down(ListView* lv, PointF mouse) {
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

ActionResult listview_on_mouse_left_up(ListView* listView) {
    if (listView->isDraggingScroll) {
        listView->isDraggingScroll = false;
        return ACT_RESULT_TRACK_MOUSE_STOP;
    }
    return ACT_RESULT_NOTHING;
}

ActionResult listview_on_mouse_dbl_click(ListView* lv, PointF mouse) {
    if (pt_in_rectF(&lv->itemsArea, mouse)) {
        int current_idx = lv->rows.idx_select;
        select_item(lv, mouse.y);
        if (current_idx == lv->rows.idx_select)
        {
            lv->on_dbl_click_item(lv, current_idx);
        }

        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

ActionResult listview_on_mouse_move(ListView* lv, PointF mouse) {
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

ActionResult listview_on_mouse_wheel(ListView* lv, PointF mouse, float wheelDelta) {
    if (!lv || !lv->enableScroll) return ACT_RESULT_NOTHING;

    int linesToScroll = 3;
    int scrollSensitivity = linesToScroll * ROW_HEIGHT;
    int pixelScrollAmount = wheelDelta * scrollSensitivity;

    int newScrollPos = lv->scrollPos - pixelScrollAmount;

    newScrollPos = CLAMP(newScrollPos, 0, lv->maxScrollPos);

    if (newScrollPos != lv->scrollPos) {
        lv->scrollPos = newScrollPos;
        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

ActionResult listview_on_key_down(ListView* lv, uint64_t keycode) {
    wchar_t key = 0;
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
        select_row_by_key(lv, keycode);
        return ACT_RESULT_REDRAW;
    }

    return ACT_RESULT_NOTHING;
}

void listview_update(ListView* lv, LV_Row_Vec* newlist) {
    // reinitialize
    lv->rows.idx_hover= -1;
    lv->rows.idx_select = -1;
    lv->columns.idx_hover = -1;
    lv->scrollPos = .0f;

    unsigned nb_elem = (unsigned)newlist->count;

    if (nb_elem <= 0) {
        lv->rows.count = 0;
    }
    else if (newlist) {
        // Transfert
        lv->rows.ptr = newlist->data;
        lv->rows.count = nb_elem;

        // Calcul 
        float totalContentH = lv->rows.count * (ROW_HEIGHT + ROW_GAP);
        float viewH = rectF_height(&lv->itemsArea);
        float thumbHeight = (viewH * viewH) / totalContentH;
        float maxScrollPos = totalContentH - viewH;

        lv->sbThumbHeight = max(thumbHeight, MIN_THUMB_HEIGHT);
        lv->maxScrollPos = max(0.0f, maxScrollPos);
        lv->maxThumbY = viewH - lv->sbThumbHeight;
        lv->enableScroll = lv->maxScrollPos > 0;

        sort(lv);
    }
}