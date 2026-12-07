#include "components/base.h"


ActionResult comp_mouse_move(Component* comp, PointF mouse) {
    StateComponent newstate = COMP_STATE_IDLE;
    ActionResult result = ACT_RESULT_NOTHING;

    if (pt_in_rectF(&comp->bounds, mouse)) {
        newstate = COMP_STATE_HOVER;
        if (comp->vtbl->on_mouse_move)
            result = comp->vtbl->on_mouse_move(comp, mouse);
    } 

    if (comp->state != newstate) {
        comp->state = newstate;
        result |= ACT_RESULT_REDRAW;
    }

    return result;
}

ActionResult comp_mouse_down_left(Component* comp, PointF mouse) {
    comp->state = COMP_STATE_PRESS;
    if (comp->vtbl->on_click_down)
        return comp->vtbl->on_click_down(comp);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_mouse_up_left(Component* comp, PointF mouse) {
    ActionResult req = ACT_RESULT_NOTHING;
    if (comp->state == COMP_STATE_PRESS) {
        req = ACT_RESULT_REDRAW;
        comp->state = pt_in_rectF(&comp->bounds, mouse) ? COMP_STATE_HOVER : COMP_STATE_IDLE;
        if (comp->vtbl->on_click_up) req |= comp->vtbl->on_click_up(comp);
    }
    return req;
}

ActionResult comp_key_down(Component* comp, uint64_t key) {
    if (comp->state == COMP_STATE_HOVER && comp->vtbl->on_key_down)
        return comp->vtbl->on_key_down(comp, key);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_dbl_click(Component* comp, PointF mouse) {
    comp->state = COMP_STATE_IDLE;
    if (comp->vtbl->on_dbl_click)
        return ((comp->vtbl->on_dbl_click(comp, mouse)) | ACT_RESULT_REDRAW);
    return ACT_RESULT_NOTHING;
}

ActionResult comp_mouse_wheel(Component* comp, float wheel) {
    if (comp->vtbl->on_mouse_wheel)
        return comp->vtbl->on_mouse_wheel(comp, wheel);
    return ACT_RESULT_NOTHING;
}

void comp_paint(Component* comp, Renderer* renderer) {
    if (comp->vtbl->on_paint)
        comp->vtbl->on_paint(comp, renderer);
}