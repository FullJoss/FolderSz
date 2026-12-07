#pragma once
#include "components/base.h"
#include "renderer.h"
#include "threadManager.h"
#include "vector.h"

typedef struct WindowContext WindowContext;

struct WindowContext {
	Vec_CompPtr ui;
	void* data;
};

typedef struct Window {
	void* handle;
	Renderer* renderer;
	unsigned width;
	unsigned height;
	float dpi_coef;

	bool mouse_track;

	ThrdWorker worker;
	WindowContext ctx;
} Window;