#pragma once
#include "geometry.h"
#include "window.h"
#include "components/base.h"

typedef struct Thumbnail Thumbnail;

struct Thumbnail {
	Component b;
	wchar_t* text;
	void* handle;
	ActionResult(*event)(Thumbnail*, WindowContext* userData);
};

Thumbnail thumbnail_create(Window* destination, void* hexplorer, wchar_t* text, float x, float y, float width, float height);
void thumbnail_dispose(Thumbnail* thmb);