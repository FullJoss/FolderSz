#include "window.h"
#include "window/event.h"
#include "cache/defs.h"
#include "cache/io.h"
#include "worker.h"

static void dispatchActionResult(Window* window, ActionResult action);

void win_on_create(Window* window) {
    cache_io_load();
    window->worker = worker_create();
    window->rdirty = (RectF){
        0.0f, 0.0f,
        (float)(window->width),
        (float)(window->height)
    };
}
void win_on_set_dpi(Window* window, int dpiX, int dpiY) {

}
void win_on_set_setting(Window* window) {

}
void win_on_mouse_leave(Window* window) {

}
void win_on_mouse_move(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
            .win_ctx = &window->ctx,
            .mouse = mouse
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        actionList |= comp_mouse_move(comp, &ctx);
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_wheel(Window* window, float deltaWheel) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
        .win_ctx = &window->ctx,
        .wheel = deltaWheel
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_mouse_wheel(comp, &ctx);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_dbl_clk_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
        .win_ctx = &window->ctx,
        .mouse = mouse
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_dbl_click(comp, &ctx);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_key_down(Window* window, uint64_t keycode) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
        .win_ctx = &window->ctx,
        .key = keycode
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (comp->state == COMP_STATE_HOVER) {
            actionList |= comp_key_down(comp, &ctx);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_down_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
           .win_ctx = &window->ctx,
           .mouse = mouse
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (pt_in_rectF(&comp->bounds, mouse)) {
           
            actionList |= comp_mouse_down_left(comp, &ctx);
        }
    }

    dispatchActionResult(window, actionList);
}
void win_on_mouse_up_left(Window* window, PointF mouse) {
    ActionResult actionList = ACT_RESULT_NOTHING;
    CompContext ctx = {
           .win_ctx = &window->ctx,
           .mouse = mouse
    };

    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
       
        actionList |= comp_mouse_up_left(comp, &ctx);
    }

    dispatchActionResult(window, actionList);
}
void win_on_paint(Window* window) {
    renderer_begin_draw(window->renderer);
    for (size_t i = 0; i < window->ctx.ui.count; i++) {
        Component* comp = window->ctx.ui.data[i];
        if (rectF_intersect(&window->rdirty, &comp->bounds))
        {
            comp_paint(comp, window->renderer);
        }
    }
    renderer_end_draw(window->renderer);
}

void win_on_destroy(Window* window) {
    if (window->worker && window->worker->state == WORKER_IDLE) {
        cache_io_save();
    }
}



static void dispatchActionResult(Window* window, ActionResult action) {
    if (action == ACT_RESULT_NOTHING) return;

    if (action & ACT_RESULT_REDRAW) {
        window_invalidate(window, NULL);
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