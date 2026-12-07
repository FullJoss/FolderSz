#include "window.h"
#include "window/event.h"
#include "cache/defs.h"
#include "cache/io.h"
#include "threadManager.h"

static void dispatchActionResult(Window* window, ActionResult action);

void win_on_create(Window* window) {
    unsigned nbCache = cache_io_load();

    /*Component* comp = window->ctx.ui.data[2];
    if (comp->type == COMP_TYPE_PROGRESS_BAR)
    {
        ProgressBar* pPrBrCache = (ProgressBar*)comp;

        float percentFillCache = (float)nbCache / MAX_CACHE_ENTRIES;

        unsigned blocSizeFirst = sizeof(int) * MAX_BITMASK_ENTRIES;
        unsigned blocSizeSecond = sizeof(int);
        unsigned blocSizeThirst = sizeof(CacheEntry) * nbCache;
        unsigned totalCacheSize = blocSizeFirst + blocSizeSecond + blocSizeThirst;

        pPrBrCache->value = percentFillCache;

        wchar_t buffer[32];
        StrFormatByteSizeW(totalCacheSize, buffer, _countof(buffer));
        swprintf_s(pPrBrCache->text, 32, L"Cache size %s", buffer);
    }*/

    CreateWorker(&window->worker);
}
void win_on_set_dpi(Window* window, int dpiX, int dpiY) {

}
void win_on_set_setting(Window* window) {

}
void win_on_mouse_leave(Window* window) {

}
void win_on_mouse_move(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        actionList |= comp_mouse_move(comp, mouse);
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_wheel(Window* window, float deltaWheel) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_mouse_wheel(comp, deltaWheel);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_dbl_clk_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_dbl_click(comp, mouse);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_key_down(Window* window, uint64_t keycode) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_key_down(comp, keycode);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_down_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (pt_in_rectF(&comp->bounds, mouse)) {
            actionList |= comp_mouse_down_left(comp, mouse);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_up_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        actionList |= comp_mouse_up_left(comp, mouse);
    }

    dispatchActionResult(window, actionList);
}
void win_on_paint(Window* window) {
    renderer_begin_draw(window->renderer);
    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        comp_paint(comp, window->renderer);
    }
    renderer_end_draw(window->renderer);
}
void win_on_destroy(Window* window) {

}



static void dispatchActionResult(Window* window, ActionResult action) {
    if (action == ACT_RESULT_NOTHING) return;

    if (action & ACT_RESULT_REDRAW) {
        window_invalidate(window);
    }
    if (action & ACT_RESULT_PLAY_SONG_BEEP) {
        window_beep(window);
    }
    if (action & ACT_RESULT_TRACK_MOUSE_START) {
        window_track_mouse_start(window);
    }
    if (action & ACT_RESULT_TRACK_MOUSE_STOP) {
        window_track_mouse_stop(window);
    }
}