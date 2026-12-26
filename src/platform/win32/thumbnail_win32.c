#ifdef _WIN32
#include "thumbnail.h"
#include <Windows.h>
#include <dwmapi.h>

#define TEXT_SECTION_HEIGHT 30.0f // in DIPs

static ActionResult on_thumbnail_click(Thumbnail* thmbnail, CompContext* ctx);
static void on_thumbnail_paint(Thumbnail* thmbnail, Renderer* r);
static inline void ShowThumbnailWindow(Window* dest, HWND explorer, Thumbnail* th);

Thumbnail thumbnail_create(Window* destination, void* hexplorer, wchar_t* text, float x, float y, float width, float height) {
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

    ShowThumbnailWindow(destination, hexplorer, &thmbnl);

    return thmbnl;
}

void thumbnail_dispose(Thumbnail* thmbnail) {
    DwmUnregisterThumbnail(thmbnail->handle);
}

static inline void ShowThumbnailWindow(Window* dest, HWND explorer, Thumbnail* th)
{
    if (SUCCEEDED(DwmRegisterThumbnail(dest->handle, explorer, &th->handle)))
    {
        RECT rc = {
            th->b.bounds.left / dest->dpi_coef,
            th->b.bounds.top / dest->dpi_coef,
            th->b.bounds.right / dest->dpi_coef,
            (th->b.bounds.bottom - TEXT_SECTION_HEIGHT) / dest->dpi_coef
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
        renderer_draw_rect(r, thmbnail->b.bounds, IC_LV_ROW_HOVER, 2.0f);
    }

    RectF boundsText = thmbnail->b.bounds;
    boundsText.top = thmbnail->b.bounds.bottom - TEXT_SECTION_HEIGHT;
    
    renderer_text(r, thmbnail->text, boundsText, IC_TEXT);
}

#endif