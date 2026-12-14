#include "components/base.h"


ActionResult comp_mouse_move(Component* comp, CompContext* ctx) {
    ActionResult result = ACT_RESULT_NOTHING;

    StateComponent state = comp->state;
    StateComponent next = state;         

    bool inside = (state == COMP_STATE_PRESS) || pt_in_rectF(&comp->bounds, ctx->mouse);

    if (inside) {
        if (state == COMP_STATE_IDLE) {
            next = COMP_STATE_HOVER;
            if (comp->vtbl->on_mouse_in)
                result = comp->vtbl->on_mouse_in(comp, ctx);
        }
        else if (comp->vtbl->on_mouse_move) {
            result = comp->vtbl->on_mouse_move(comp, ctx);
        }
    }
    else if (state == COMP_STATE_HOVER) {
        next = COMP_STATE_IDLE;
        if (comp->vtbl->on_mouse_out)
            result = comp->vtbl->on_mouse_out(comp, ctx);
    }

    if (next != state) {
        comp->state = next;
        result |= ACT_RESULT_REDRAW;
    }

    return result;
}

ActionResult comp_mouse_down_left(Component* comp, CompContext* ctx) {
    comp->state = COMP_STATE_PRESS;
    if (comp->vtbl->on_click_down)
        return comp->vtbl->on_click_down(comp, ctx);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_mouse_up_left(Component* comp, CompContext* ctx) {
    ActionResult req = ACT_RESULT_NOTHING;
    PointF mouse = ctx->mouse;
    if (comp->state == COMP_STATE_PRESS) {
        req = ACT_RESULT_REDRAW;
        comp->state = pt_in_rectF(&comp->bounds, mouse) ? COMP_STATE_HOVER : COMP_STATE_IDLE;
        if (comp->vtbl->on_click_up) req |= comp->vtbl->on_click_up(comp, ctx);
    }
    return req;
}

ActionResult comp_key_down(Component* comp, CompContext* ctx) {
    if (comp->state == COMP_STATE_HOVER && comp->vtbl->on_key_down)
        return comp->vtbl->on_key_down(comp, ctx);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_dbl_click(Component* comp, CompContext* ctx) {
    comp->state = COMP_STATE_IDLE;
    if (comp->vtbl->on_dbl_click)
        return ((comp->vtbl->on_dbl_click(comp, ctx)) | ACT_RESULT_REDRAW);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_mouse_wheel(Component* comp, CompContext* ctx) {
    if (comp->vtbl->on_mouse_wheel)
        return comp->vtbl->on_mouse_wheel(comp, ctx);
    return ACT_RESULT_NOTHING;
}

void comp_paint(Component* comp, Renderer* renderer) {
    if (comp->vtbl->on_paint)
        comp->vtbl->on_paint(comp, renderer);
}