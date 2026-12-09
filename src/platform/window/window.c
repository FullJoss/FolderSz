#include "window.h"

size_t window_add(Window* window, Component* comp) {
	VecPush(&window->ctx.ui, comp);
	return window->ctx.ui.count - 1;
}