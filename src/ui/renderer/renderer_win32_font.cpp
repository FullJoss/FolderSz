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
static inline void hashLimitSelf();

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

    font->pDWriteFactory->CreateEllipsisTrimmingSign(font->pTextFormat, &font->pEllipsis);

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
    if (font->pTextFormat)
    {
        font->pTextFormat->Release();
        font->pTextFormat = NULL;
    }
    if (font->pEllipsis) {
        font->pEllipsis->Release();
        font->pEllipsis = NULL;
    }
}

IDWriteTextLayout* get_font_layout(Font* font, wchar_t* text, RectF* rect, bool centered) {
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

        if (!newLayout.ptr) 
            return NULL;
        
        if (centered) 
            newLayout.ptr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);

        newLayout.ptr->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

        DWRITE_TRIMMING trimming = {};
        trimming.granularity = DWRITE_TRIMMING_GRANULARITY_CHARACTER;
        newLayout.ptr->SetTrimming(&trimming, font->pEllipsis);

        hashLimitSelf();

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

static inline void hashLimitSelf() {
    size_t count = hash_count(m_playout);
    if (count >= 256)
    {
        for (size_t i = 0; i < count;i++) {
            if (m_playout[i].ptr)
            {
                m_playout[i].ptr->Release();
                m_playout[i].ptr = NULL;
            }
        }

        hash_clear(m_playout);
    }
}

#endif