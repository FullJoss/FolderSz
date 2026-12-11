#pragma once

#include <dwrite.h>
#include "geometry.h"

typedef struct Font Font;

struct Font {
    IDWriteFactory* pDWriteFactory;
    IDWriteTextFormat* pTextFormat;
    IDWriteInlineObject* pEllipsis;

    float font_size;
    float offsetY;
};

#define NB_CACHE_LAYOUT 512

bool font_init(Font* font, float size);
void font_dispose(Font* font);
IDWriteTextLayout* get_font_layout(Font* font, wchar_t* text, RectF* rect, bool centered);