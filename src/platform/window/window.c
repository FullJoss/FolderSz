#include "window.h"

Window* win_create(const wchar_t* title, unsigned width, unsigned height) {
	return win_child_create(title, width, height, NULL);
}

Window* win_child_create(const wchar_t* title, unsigned width, unsigned height, Window* parent) {
	Window* pWin = calloc(1, sizeof(Window));
	if (!pWin) return NULL;

	pWin->title = title;
	pWin->width = width;
	pWin->height = height;
	pWin->ctx.window = pWin;
	pWin->isActive = true;

	window_initialize(pWin, parent);

	return pWin;
}

size_t window_add(Window* window, Component* comp) {
	VecPush(&window->ctx.ui, comp);
	return window->ctx.ui.count - 1;
}