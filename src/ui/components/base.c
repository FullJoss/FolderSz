#include "components/base.h"


ActionResult comp_mouse_move(Component* comp, CompContext* ctx) {
    StateComponent newstate = COMP_STATE_IDLE;
    ActionResult result = ACT_RESULT_NOTHING;
	PointF mouse = ctx->mouse;

    if (pt_in_rectF(&comp->bounds, mouse) || comp->state == COMP_STATE_PRESS) {
        newstate = comp->state == COMP_STATE_PRESS ? COMP_STATE_PRESS : COMP_STATE_HOVER;
        if (comp->vtbl->on_mouse_move)
            result = comp->vtbl->on_mouse_move(comp, ctx);
    } 

    if (comp->state != newstate) {
        comp->state = newstate;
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