#include "window.h"
#include "theme.h"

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

	window_initialize(pWin, parent);

	bool darkmode = is_dark_mode_on();
	sync_color_theme(darkmode);
	pWin->renderer = renderer_create(pWin->handle, darkmode);

	return pWin;
}

size_t window_add(Window* window, Component* comp) {
	VecPush(&window->ctx.ui, comp);
	return window->ctx.ui.count - 1;
}