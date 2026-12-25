#pragma once
#include "geometry.h"
#include "renderer.h"

typedef struct {
    wchar_t text[32];
    RectF bounds;
    float value;
} ProgressBar;

void progressBar_paint(ProgressBar* prBr, Renderer* renderer);