/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "pch.h"
#include "dpi.h"
#include "theme.h"
#include "wnd.h"
#include "choice_explorer.h"
#include "dialog.h"
#include "feature.h"
#include "event.h"
#include "layout.h"
#include "navigation.h"
#include "window/defs.h"
#include "window.h"
#include "components/listview/defs.h"
#include "components/listview/event.h"
#include "components/listview/row/file.h"
#include "components/button.h"

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "dwmapi.lib")

#define NB_BUTTON 2
#define NB_LIST_COLUMN 2
#define WIN_WIDTH 400
#define WIN_HEIGHT 600

HWND mainHwnd = NULL;

typedef struct GUI GUI;
struct GUI {
    ListView lv;
    Button btn_load_folder;
    Button btn_sync_path;
};

int main()
{
    force_sharp_window();

    InitTheme();


    Window* window = win_create(L"FolderSz", WIN_WIDTH, WIN_HEIGHT);
    mainHwnd = (HWND)(window->handle);
    Renderer* rd2d1 = renderer_create(mainHwnd);
    window->renderer = rd2d1;

    /* ------------------------------------------------------------ */
    LV_Column lv_column[2] = { 0 };
    ListView lv = listview_create(&lv_column, 2);

    lv_column[0].name = L"Name";
    lv_column[0].widthPercent = 0.7f;
    lv_column[0].FuncComparison = CompareByName;

    lv_column[1].name = L"Size";
    lv_column[1].widthPercent = 0.3f;
    lv_column[1].FuncComparison = CompareBySize;

    lv.on_dbl_click_item = OnDoubleClickRow;
    lv.rows.size_item = sizeof(ElementFile);
    lv.on_draw_item = lv_draw_row_file;
    g_rects[RECT_LAYOUT_LIST_VIEW] = &lv.b.bounds;

    win_push_comp(window, &lv);

    /* ------------------------------------------------------------ */
    Button btn_open_folder = btn_create(L"Open foler", OpenDialogFolder);
    g_rects[RECT_LAYOUT_BUTTON_OPEN_FOLDER] = &btn_open_folder.b.bounds;
    win_push_comp(window, &btn_open_folder);

    /* ------------------------------------------------------------ */
    Button btn_sync_expl = btn_create(L"Resynchronize with Explorer", LaunchChoiceExplorer);
    g_rects[RECT_LAYOUT_BUTTON_SYNC_EXPLR] = &btn_sync_expl.b.bounds;
    win_push_comp(window, &btn_sync_expl);

    /* ------------------------------------------------------------ */

    InitLayout(WIN_WIDTH, WIN_HEIGHT);
    listview_update_sub_rect(&lv);


    LaunchChoiceExplorer(mainHwnd, &lv);


    int code = win_run(window);

    FreeTheme();

    return code;
}