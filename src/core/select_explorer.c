#include "select_explorer.h"
#include "backend.h"
#include "thumbnail.h"
#include "vector.h"

#define THMBNL_WIDTH 40.0f
#define THMBNL_HEIGHT 38.0f
#define GAP 10.0f
#define PADD 12.0f
#define MAX_THMBNL_COLUMN 4

typedef Vec(Thumbnail) Vec_Thumbnail;

static Window* window = NULL;
static Vec_Thumbnail vec_tmbnl = { 0 };

static void caluclateWinSize(float* pWinW, float* pWinH, int count);
static ActionResult clickThumbnailEvent(Thumbnail* self, WindowContext* ctx);

bool select_explorer(Window* parent, wchar_t* outPath, unsigned maxLen) {
    Vec_ExplorerInfo explorers = Backend_GetOpenExplorers();

    switch (explorers.count) {
    case 0:
        return false;
    case 1:
        wcsncpy_s(outPath, maxLen, explorers.data->chemin, _TRUNCATE);
        return true;
    default:
    {
        float winW, winH;
        caluclateWinSize(&winW, &winH, explorers.count);

        if (!window) {
            window = win_child_create(L"Select window manager", winW, winH, parent);
            window->renderer = parent->renderer;
            window->ctx.user_data = NULL;
        }

        if (vec_tmbnl.capacity < explorers.count ) {
			VecUpdateCapacity(&vec_tmbnl, explorers.count);
        }


        float x = PADD, y = PADD;
        for (size_t i = 0; i < explorers.count; i++) {
            vec_tmbnl.data[i] = thumbnail_create(
                parent,
                explorers.data[i].hwndExplorateur,
                explorers.data[i].chemin,
                x, y, THMBNL_WIDTH, THMBNL_HEIGHT
            );

            vec_tmbnl.data[i].event = clickThumbnailEvent;

            window_add(window, &vec_tmbnl.data[i]);

            x += THMBNL_WIDTH + GAP;
            if (x >= winW - PADD) {
                x -= MAX_THMBNL_COLUMN;
                y += THMBNL_HEIGHT + GAP;
            }
        }

        window_run(window);

        if (window->ctx.user_data != NULL) {
            wcsncpy_s(outPath, maxLen, window->ctx.user_data, _TRUNCATE);
            return true;
        } 
        return false;
    }
    }
}

static ActionResult clickThumbnailEvent(Thumbnail* self, WindowContext* ctx) {
    ctx->user_data = self->text;
    ctx->window->isActive = false;

    return ACT_RESULT_WIN_HIDE;
}

static void caluclateWinSize(float* pWinW, float* pWinH, int count) {
    int nLine = (count + (MAX_THMBNL_COLUMN - 1)) / MAX_THMBNL_COLUMN;
    int nCol = min(count, MAX_THMBNL_COLUMN);

    *pWinW = (nLine * THMBNL_WIDTH + (nLine - 1) * GAP) + PADD * 2;
    *pWinH = (nCol * THMBNL_HEIGHT + (nLine - 1) * GAP) + PADD * 2;
}