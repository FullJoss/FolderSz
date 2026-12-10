#ifdef _WIN32
#include "ui/renderer/win32/font.h"
#include "hash/fnv1a.h"
#include "hash/raw.h"
#include <stdint.h>

struct HashPLayout {
    uint64_t hash;
    IDWriteTextLayout* ptr;
};

static HashPLayout* m_playout = NULL;

static inline float getFontOffsetY(IDWriteFactory* factory, IDWriteTextFormat* txtFormat);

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

    m_playout = (HashPLayout*)hash_alloc(8, sizeof(HashPLayout));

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
    uint64_t hash = fnv1a_str(text);
    HashPLayout* elem = NULL;
    if (!hash_is_full(m_playout)) {
        elem = (HashPLayout*)hash_get(m_playout, hash);
    }
    if (elem == NULL)
    {
        HashPLayout newLayout = { hash, NULL };

        font->pDWriteFactory->CreateTextLayout(
            text,
            wcslen(text),
            font->pTextFormat,
            rectF_width(rect),
            rectF_height(rect),
            &newLayout.ptr
        );

        if (hash_count(m_playout) >= 256)
        {
            for (size_t i = 0; i < hash_count(m_playout);i++) {
                if (m_playout[i].ptr)
                {
                    m_playout[i].ptr->Release();
                    m_playout[i].ptr = NULL;
                }
            }

            hash_clear(m_playout);
        }

        m_playout = (HashPLayout*)hash_put(m_playout, &newLayout);

        return newLayout.ptr;
    }

    return elem->ptr;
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