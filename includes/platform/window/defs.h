#pragma once
#include "components/base.h"
#include "renderer.h"
#include "worker.h"

typedef struct WindowContext WindowContext;
typedef struct Window Window;

struct WindowContext {
	Window* window;
	Vec_CompPtr ui;
	void* user_data;
};

struct Window {
	void* handle;
	Renderer* renderer;
	Worker* worker;

	unsigned width;
	unsigned height;
	float dpi_coef;

	bool mouse_track;

	WindowContext ctx;
};