#pragma once
#include "geometry.h"
#include "theme.h"

typedef struct Renderer Renderer;

#ifdef __cplusplus
extern "C" {
#endif
	Renderer* renderer_create(void* hwnd, bool activeDarkMode);
	void renderer_dispose(Renderer* renderer);
	void renderer_begin_draw(Renderer* renderer);
	void renderer_end_draw(Renderer* renderer);
	void renderer_fill_rect(Renderer* renderer, RectF rect, ColorIndex color);
	void renderer_draw_rect(Renderer* renderer, RectF rect, ColorIndex color, float size);
	void renderer_text(Renderer* renderer, wchar_t* text, RectF rect, ColorIndex color);
	void renderer_text_centered(Renderer* renderer, wchar_t* text, RectF rect, ColorIndex color);
	void renderer_draw_os_image(Renderer* renderer, RectF rect, int indexIcon);
	void renderer_draw_arrow(Renderer* renderer, float xCenter, float yCenter, bool ascending, ColorIndex color);
	PointF renderer_get_dpi();

	void renderer_resize(Renderer* renderer, unsigned w, unsigned h);
	void renderer_clip_rect_push(Renderer* renderer, RectF rect);
	void renderer_clip_rect_pop(Renderer* renderer);
#ifdef __cplusplus
}
#endif
