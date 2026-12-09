#ifdef _WIN32
#include "ui/renderer/win32/font.h"
#include <stdint.h>

static IDWriteTextLayout* arr_ptr_layout[NB_CACHE_LAYOUT] = { 0 };

static inline float getFontOffsetY(IDWriteFactory* factory, IDWriteTextFormat* txtFormat);
static inline size_t getIndexCache(Font* font, wchar_t* text);

bool font_init(Font* font, float size) {
    font->font_size = size;

    HRESULT hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&font->pDWriteFactory)
    );

    if (FAILED(hr)) return false;

    hr = font->pDWriteFactory->CreateTextFormat(
        L"Segoe UI",
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        font->font_size,
        L"fr-FR",
        &font->pTextFormat
    );

    if (FAILED(hr)) return false;

    IDWriteFactory* factory = font->pDWriteFactory;
    IDWriteTextFormat* txtFormat = font->pTextFormat;

    txtFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    txtFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

    font->offsetY = getFontOffsetY(factory, txtFormat);

    return true;
}

void font_dispose(Font* font) {
    if (font->pDWriteFactory)
    {
        font->pDWriteFactory->Release();
        font->pDWriteFactory = NULL;
    }
}

IDWriteTextLayout* get_font_layout(Font* font, wchar_t* text, RectF* rect) {
    size_t idx = getIndexCache(font, text);
    
    if (!arr_ptr_layout[idx])
    {
        font->pDWriteFactory->CreateTextLayout(
            text,
            wcslen(text),
            font->pTextFormat,
            rectF_width(rect),
            rectF_height(rect),
            &arr_ptr_layout[idx]
        );
    }

    return arr_ptr_layout[idx];
}

static inline size_t getIndexCache(Font* font, wchar_t* text) {
    uint64_t hash = 14695981039346656037ULL;
    const uint64_t prime = 1099511628211ULL;

    const uint8_t* fontBytes = (const uint8_t*)&font;
    for (size_t i = 0; i < sizeof(font); ++i) {
        hash ^= fontBytes[i];
        hash *= prime;
    }

    if (text) {
        const uint8_t* bytes = (const uint8_t*)text;
        for (size_t i = 0; text[i / 2] != L'\0'; ++i) {
            hash ^= bytes[i];
            hash *= prime;
        }
    }

    return hash % NB_CACHE_LAYOUT;
}

static inline float getFontOffsetY(IDWriteFactory* factory, IDWriteTextFormat* txtFormat) {
    IDWriteTextLayout* tmpLayout = nullptr;
    factory->CreateTextLayout(L"H", 1, txtFormat, 100.0f, 100.0f, &tmpLayout);

    tmpLayout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

    DWRITE_OVERHANG_METRICS overhangs;
    tmpLayout->GetOverhangMetrics(&overhangs);

    float capTop = -overhangs.top;
    float capBottom = 100.0f + overhangs.bottom;

    tmpLayout->Release();

    return (capTop + capBottom) / 2.0f;
}

#endif