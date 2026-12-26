#ifdef _WIN32
#include "renderer.h"
#include "renderer/win32/font.h"
#include "hash/raw.h"

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <stdint.h>
#include <cmath>
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")

struct Renderer {
    ID2D1Factory* factory;
    ID2D1HwndRenderTarget* target;
    ID2D1SolidColorBrush* brush;

    Font font;
    
    D2D1_COLOR_F colors[IC_COUNT];
};

struct HashHICON {
    uint64_t hash;
    ID2D1Bitmap* pBmp;
};

static PointF dpi = { 96.0f, 96.0f };
static HashHICON* arr_hicon = NULL;
static HIMAGELIST g_hImgList = NULL;

static inline void drawText(Renderer* renderer, IDWriteTextLayout* layout, RectF rect, ColorIndex color);

extern "C"
{
    static inline void FillVarColorDark(D2D1_COLOR_F* colors);
    static inline void FillVarColorLight(D2D1_COLOR_F* colors);
    static inline ID2D1Bitmap* get_HICON(Renderer* r, int indexIcon);

    Renderer* renderer_create(void* handleWindow, bool activeDarkMode)
    {
        HWND hwnd = (HWND)handleWindow;
        if (!hwnd)
            return NULL;

        Renderer* renderer = (Renderer*)malloc(sizeof(Renderer));
        if (!renderer)
            return NULL;

        HRESULT hr = S_OK;
        RECT rc = {};
        D2D1_SIZE_U size = {};
        SHFILEINFOW sfi = { 0 };

        D2D1_FACTORY_OPTIONS options = {};
        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps = {};

        hr = D2D1CreateFactory(
            D2D1_FACTORY_TYPE_SINGLE_THREADED,
            __uuidof(ID2D1Factory),
            &options,
            reinterpret_cast<void**>(&renderer->factory)
        );

        if (FAILED(hr))
            goto error_init;

        GetClientRect(hwnd, &rc);

        size = D2D1::SizeU(
            rc.right - rc.left,
            rc.bottom - rc.top
        );

        hwndProps = D2D1::HwndRenderTargetProperties(
            hwnd,
            size,
            D2D1_PRESENT_OPTIONS_IMMEDIATELY
        );

        hr = renderer->factory->CreateHwndRenderTarget(
            D2D1::RenderTargetProperties(),
            hwndProps,
            &renderer->target
        );

        if (FAILED(hr))
            goto error_init;

        hr = renderer->target->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::White),
            &renderer->brush
        );

        if (FAILED(hr))
            goto error_init;

        if (activeDarkMode) {
            FillVarColorDark(renderer->colors);
        }
        else {
            FillVarColorLight(renderer->colors);
        }

        renderer->target->GetDpi(&dpi.x, &dpi.y);

        if (!g_hImgList) {
            g_hImgList = (HIMAGELIST)SHGetFileInfoW(
                L"C:\\",
                FILE_ATTRIBUTE_DIRECTORY,
                &sfi,
                sizeof(sfi),
                SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES
            );
        }

        font_init(&renderer->font, 14.0f);
        arr_hicon = (HashHICON*)hash_alloc(8, sizeof(HashHICON));

        return renderer;

error_init:
        renderer_dispose(renderer);
        return NULL;
    }

    void renderer_dispose(Renderer* renderer)
    {
        if (!renderer)
            return;

        if (renderer->brush)
        {
            renderer->brush->Release();
            renderer->brush = NULL;
        }

        if (renderer->target)
        {
            renderer->target->Release();
            renderer->target = NULL;
        }

        if (renderer->factory)
        {
            renderer->factory->Release();
            renderer->factory = NULL;
        }

        font_dispose(&renderer->font);

        free(renderer);
        renderer = NULL;
    }

    void renderer_begin_draw(Renderer* renderer) {
        renderer->target->BeginDraw();
        renderer->target->Clear(renderer->colors[IC_WINDOW_COLOR]);
    }

    void renderer_end_draw(Renderer* renderer) {
        if (renderer->target->EndDraw() != S_OK) {
            MessageBeep(0);
        }
    }

    void renderer_fill_rect(Renderer* renderer, RectF rect, ColorIndex color) {
        D2D1_RECT_F rectF = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
        renderer->brush->SetColor(renderer->colors[color]);
        renderer->target->FillRectangle(&rectF, renderer->brush);
    }

    void renderer_clip_rect_push(Renderer* renderer, RectF rect) {
        D2D1_RECT_F rectF = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
        renderer->target->PushAxisAlignedClip(
            &rectF,
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE
        );
    }

    void renderer_clip_rect_pop(Renderer* renderer) {
        renderer->target->PopAxisAlignedClip();
    }

    void renderer_draw_rect(Renderer* renderer, RectF rect, ColorIndex color, float size) {
        float usize = std::fabs(size);
        float o = (size < 0.0f) ? usize : 0.0f;
        D2D1_RECT_F rectF = { rect.left + o, rect.top + o, rect.right - o, rect.bottom - o };
        
        renderer->brush->SetColor(renderer->colors[color]);
        renderer->target->DrawRectangle(&rectF, renderer->brush, usize, NULL);
    }

    void renderer_text(Renderer* renderer, wchar_t* text, RectF rect, ColorIndex color) {
        IDWriteTextLayout* layout = get_font_layout(&renderer->font, text, &rect, false);
        drawText(renderer, layout, rect, color);
    }

    void renderer_text_centered(Renderer* renderer, wchar_t* text, RectF rect, ColorIndex color) {
        IDWriteTextLayout* layout = get_font_layout(&renderer->font, text, &rect, true);
        drawText(renderer, layout, rect, color);
    }

    void renderer_draw_os_image(Renderer* renderer, RectF rect, int indexIcon) {
        D2D1_RECT_F rectF = { rect.left, rect.top, rect.right, rect.bottom };
        ID2D1Bitmap* icon = get_HICON(renderer, indexIcon);
        renderer->target->DrawBitmap(icon, &rectF, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }

    void renderer_resize(Renderer* renderer, unsigned w, unsigned h) {
        D2D1_SIZE_U size = { w, h };
        renderer->target->Resize(size);
    }

    void renderer_draw_arrow(
        Renderer* r,
        float centerX,   // Centre horizontal de la colonne
        float centerY,   // Centre vertical de la flèche
        bool ascending,  // true = flèche vers le haut (^), false = vers le bas (v)
        ColorIndex color
    ) {
        const float halfWidth = 4.0f;  // Demi-largeur de la flèche (8px au total)
        const float halfHeight = 2.0f; // Demi-hauteur de la flèche (4px au total)

        // Si ascending (tri croissant), la pointe est en haut (-halfHeight)
        float tipY = ascending ? (centerY - halfHeight) : (centerY + halfHeight);
        float baseY = ascending ? (centerY + halfHeight) : (centerY - halfHeight);

        D2D1_POINT_2F left = D2D1::Point2F(centerX - halfWidth, baseY);
        D2D1_POINT_2F tip = D2D1::Point2F(centerX, tipY);
        D2D1_POINT_2F right = D2D1::Point2F(centerX + halfWidth, baseY);

        // Dessine les deux segments du chevron avec une épaisseur de 1.5px
        r->brush->SetColor(r->colors[color]);
        r->target->DrawLine(left, tip, r->brush, 1.5f);
        r->target->DrawLine(tip, right, r->brush, 1.5f);
    }


    static inline ID2D1Bitmap* get_HICON(Renderer* r, int indexIcon) {
        if (indexIcon < 0)
            return NULL;
        
        HashHICON* hsh = reinterpret_cast<HashHICON*>(hash_get(arr_hicon, indexIcon));

        if (hsh)
            return hsh->pBmp;

        HashHICON nhsh = { 0 };
        nhsh.hash = indexIcon;

        int w = 0, h = 0;
        ImageList_GetIconSize(g_hImgList, &w, &h);
        
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        DWORD* pixels = nullptr;
        HDC hdcScreen = GetDC(nullptr);
        HDC hdcMem = CreateCompatibleDC(hdcScreen);
        if (!hdcMem) 
            return NULL;
        HBITMAP hBmp = CreateDIBSection(hdcScreen, &bi, DIB_RGB_COLORS, (void**)&pixels, nullptr, 0);
        if (!hBmp) {
            DeleteDC(hdcMem);
            return NULL;
        }
        HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);

        // 2. Dessiner l'icône Windows dans notre buffer mémoire
        ImageList_DrawEx(g_hImgList, indexIcon, hdcMem, 0, 0, w, h, CLR_NONE, CLR_NONE, ILD_TRANSPARENT);

        // 3. Prémultiplier l'alpha (requis par Direct2D pour la transparence)
        for (int i = 0; i < w * h; ++i) {
            BYTE* px = (BYTE*)&pixels[i];
            BYTE a = px[3];          // Canal Alpha
            px[0] = (px[0] * a) / 255; // Bleu prémultiplié
            px[1] = (px[1] * a) / 255; // Vert prémultiplié
            px[2] = (px[2] * a) / 255; // Rouge prémultiplié
        }

        D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)
        );
        r->target->CreateBitmap(D2D1::SizeU(w, h), pixels, w * 4, &props, &nhsh.pBmp);

        SelectObject(hdcMem, oldBmp);
        DeleteObject(hBmp);
        DeleteDC(hdcMem);
        ReleaseDC(nullptr, hdcScreen);

        arr_hicon = (HashHICON*)hash_put(arr_hicon, &nhsh);

        return nhsh.pBmp;
    }

    PointF renderer_get_dpi() {
        return dpi;
    }
}

static inline void drawText(Renderer* renderer, IDWriteTextLayout* layout, RectF rect, ColorIndex color) {
    float centreRectY = (rect.top + rect.bottom) / 2.0f;
    float x = rect.left;
    float y = centreRectY - renderer->font.offsetY;

    renderer->brush->SetColor(renderer->colors[color]);
    renderer->target->DrawTextLayout(D2D1::Point2F(x, y), layout, renderer->brush);
}

static inline void FillVarColorDark(D2D1_COLOR_F *colors) {

    colors[IC_WINDOW_COLOR] = {28/255.0f, 28/255.0f, 28/255.0f, 1.0f};
    colors[IC_BTN_BACKGROUND] = {40/255.0f, 40/255.0f, 40/255.0f, 1.0f};
    colors[IC_BTN_HOVER] = {45/255.0f, 45/255.0f, 45/255.0f, 1.0f};
    colors[IC_BTN_CLICK] = {35/255.0f, 35/255.0f, 35/255.0f, 1.0f};
    colors[IC_BTN_BORDER] = {70/255.0f, 70/255.0f, 70/255.0f, 1.0f};
    colors[IC_BTN_HOVER_BORDER] = {0/255.0f, 125/255.0f, 237/255.0f, 1.0f};

    colors[IC_LV_BACKGROUND] = {28/255.0f, 28/255.0f, 28/255.0f, 1.0f};
    colors[IC_LV_BORDER] = {43/255.0f, 43/255.0f, 43/255.0f, 1.0f};
    colors[IC_LV_TRACK] = {32/255.0f, 32/255.0f, 32/255.0f, 1.0f};
    colors[IC_LV_THUMB] = {74/255.0f, 74/255.0f, 74/255.0f, 1.0f};
    colors[IC_LV_THUMB_DRAG] = { 130 / 255.0f, 130 / 255.0f, 130 / 255.0f, 1.0f };
    colors[IC_LV_ROW_SELECT] = {45/255.0f, 45/255.0f, 45/255.0f, 1.0f};
    colors[IC_LV_ROW_SELECT_BORDER] = {0/255.0f, 125/255.0f, 237/255.0f, 1.0f};
    colors[IC_LV_ROW_HOVER] = {38/255.0f, 38/255.0f, 38/255.0f, 1.0f};
    colors[IC_LV_HEAD] = {32/255.0f, 32/255.0f, 32/255.0f, 1.0f};
    colors[IC_LV_HEAD_HOVER] = {40/255.0f, 40/255.0f, 40/255.0f, 1.0f};

    colors[IC_TEXT] = {230/255.0f, 230/255.0f, 240/255.0f, 1.0f};
    colors[IC_TEXT_MUTED] = {160/255.0f, 160/255.0f, 160/255.0f, 1.0f};
}

static inline void FillVarColorLight(D2D1_COLOR_F* colors) {
    colors[IC_WINDOW_COLOR] = { 255 / 255.0f,  255 / 255.0f, 255 / 255.0f, 1.0f };
    colors[IC_BTN_BACKGROUND] = { 245 / 255.0f, 245 / 255.0f, 247 / 255.0f, 1.0f };
    colors[IC_BTN_HOVER] = { 240 / 255.0f, 240 / 255.0f, 250 / 255.0f, 1.0f };
    colors[IC_BTN_CLICK] = { 225 / 255.0f, 225 / 255.0f, 230 / 255.0f, 1.0f };
    colors[IC_BTN_BORDER] = { 220 / 255.0f, 220 / 255.0f, 225 / 255.0f, 1.0f };
    colors[IC_BTN_HOVER_BORDER] = { 0 / 255.0f, 125 / 255.0f, 237 / 255.0f, 1.0f };

    colors[IC_LV_BACKGROUND] = { 255 / 255.0f, 255 / 255.0f, 255 / 255.0f, 1.0f };
    colors[IC_LV_BORDER] = { 225 / 255.0f, 225 / 255.0f, 230 / 255.0f, 1.0f };
    colors[IC_LV_TRACK] = { 245 / 255.0f, 245 / 255.0f, 247 / 255.0f, 1.0f };
    colors[IC_LV_THUMB] = { 200 / 255.0f, 200 / 255.0f, 205 / 255.0f, 1.0f };
    colors[IC_LV_THUMB_DRAG] = { 0 / 255.0f, 120 / 255.0f, 212 / 255.0f, 1.0f };
    colors[IC_LV_ROW_SELECT] = { 230 / 255.0f, 242 / 255.0f, 255 / 255.0f, 1.0f };
    colors[IC_LV_ROW_SELECT_BORDER] = { 0 / 255.0f, 125 / 255.0f, 237 / 255.0f, 1.0f };
    colors[IC_LV_ROW_HOVER] = { 245 / 255.0f, 247 / 255.0f, 250 / 255.0f, 1.0f };
    colors[IC_LV_HEAD] = { 245 / 255.0f, 245 / 255.0f, 247 / 255.0f, 1.0f };
    colors[IC_LV_HEAD_HOVER] = { 235 / 255.0f, 235 / 255.0f, 240 / 255.0f, 1.0f };

    colors[IC_TEXT] = { 0.0f, 0.0f, 0.0f, 1.0f };
    colors[IC_TEXT_MUTED] = { 88 / 255.0f, 97 / 255.0f, 102 / 255.0f, 1.0f };
}

#endif