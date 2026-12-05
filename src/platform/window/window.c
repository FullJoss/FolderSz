#include "window.h"

void win_reserve_comp(Window* win, size_t nElement) {
    VecUpdateCapacity(&win->ctx.ui, nElement);
}
void win_push_comp(Window* win, Component* comp) {
    VecPush(&win->ctx.ui, comp);
}
