#ifdef _WIN32
#include "thumbnail.h"
#include "window.h"
#include <Windows.h>
#include <dwmapi.h>

#define ID_MIGNATURE_BASE 6000

static int m_cpt_thmbnl = 0;

static ActionResult on_thumbnail_click(Thumbnail* thmbnail, CompContext* ctx);
static void on_thumbnail_paint(Thumbnail* thmbnail, Renderer* r);
static inline void ShowThumbnailWindow(HWND hwndPopup, HWND explorer, Thumbnail* th);

Thumbnail thumbnail_create(void* handleWnd, void* hexplorer, wchar_t* text, float x, float y, float width, float height) {
    static VTableComponent vtbl = {
        .on_click_down = on_thumbnail_click,
        .on_paint = on_thumbnail_paint
    };
    
    Thumbnail thmbnl = {
        .b.bounds = { x, y, x + width, y + height },
        .b.vtbl = &vtbl,
        .text = text,
        .handle = NULL,
    };

    HINSTANCE hInst = GetModuleHandle(NULL);

    thmbnl.handle = CreateWindowExW(
        0, L"STATIC", L"",
        WS_CHILD | WS_VISIBLE | SS_NOTIFY | WM_NCHITTEST,
        x, y, width, height, handleWnd, (HMENU)(INT_PTR)(ID_MIGNATURE_BASE + m_cpt_thmbnl), hInst, NULL);


    ShowThumbnailWindow(handleWnd, hexplorer, &thmbnl);
    
    m_cpt_thmbnl++;

    return thmbnl;
}

void thumbnail_dispose(Thumbnail* thmbnail) {
    DwmUnregisterThumbnail(thmbnail->handle);
}

static inline void ShowThumbnailWindow(HWND hwndPopup, HWND explorer, Thumbnail* th)
{
    if (SUCCEEDED(DwmRegisterThumbnail(hwndPopup, explorer, &th->handle)))
    {
        RECT rc = {
            th->b.bounds.left,
            th->b.bounds.top,
            th->b.bounds.right,
            th->b.bounds.bottom
        };
        DWM_THUMBNAIL_PROPERTIES props = { 0 };

        props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY;
        props.rcDestination = rc;
        props.fVisible = TRUE;
        props.opacity = 255;

        DwmUpdateThumbnailProperties(th->handle, &props);
    }
}

static ActionResult on_thumbnail_click(Thumbnail* thmbnail, CompContext* ctx) {
    if (thmbnail->event) {
        return thmbnail->event(thmbnail, ctx->win_ctx);
    }
    return ACT_RESULT_NOTHING;
}

static void on_thumbnail_paint(Thumbnail* thmbnail, Renderer* r) {
    if (thmbnail->b.state == COMP_STATE_HOVER) {
        renderer_draw_rect(r, thmbnail->b.bounds, IC_LV_ROW_HOVER,1.0f);
    }
}

#endif