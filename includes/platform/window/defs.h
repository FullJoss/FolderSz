#pragma once
#include "components/base.h"
#include "renderer.h"
#include "worker.h"

typedef struct WindowContext WindowContext;
typedef struct Window Window;

struct WindowContext {
	Window* window;
	void* user_data;
	Vec_CompPtr ui;
};

struct Window {
	void* handle;
	Renderer* renderer;
	Worker* worker;
	wchar_t* title;

	RectF rdirty;

	unsigned width;
	unsigned height;
	float dpi_coef;

	bool mouse_track;

	WindowContext ctx;
};