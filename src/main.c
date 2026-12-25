/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "pch.h"
#include "dpi.h"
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

#include "cache/defs.h"
#include "cache/io.h"


#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "dwmapi.lib")

#define NB_BUTTON 2
#define NB_LIST_COLUMN 2
#define WIN_WIDTH 400
#define WIN_HEIGHT 600

HWND mainHwnd = NULL;

typedef struct AppGUI {
    ListView listview;
    Button btn_load_folder;
    Button btn_sync_path;
} AppGUI;

int main()
{
    force_sharp_window();
    cache_io_load();

    bool darkmode = is_dark_mode_on();
    sync_color_theme(darkmode);

    Window* window = win_create(L"FolderSz", WIN_WIDTH, WIN_HEIGHT);
    mainHwnd = (HWND)(window->handle);
    Renderer* rd2d1 = renderer_create(mainHwnd, darkmode);
    window->renderer = rd2d1;

    AppGUI ui = { 0 };
    window_add(window, &ui.listview);
    window_add(window, &ui.btn_sync_path);
    window_add(window, &ui.btn_load_folder);

    /* ------------------------------------------------------------ */
    LV_Column lv_column[2] = { 0 };
    ui.listview = listview_create(&lv_column, 2, sizeof(ElementFile), lv_row_file_draw);

    listview_add_col(&lv_column[0], L"Name", 0.7f, CompareByName);
    listview_add_col(&lv_column[1], L"Size", 0.3f, CompareBySize);

    ui.listview.on_dbl_click_item = lv_row_file_dbl_click;
    ui.listview.rows.get_name = lv_row_file_name;
    g_rects[RECT_LAYOUT_LIST_VIEW] = &ui.listview.b.bounds;

    /* ------------------------------------------------------------ */
    ui.btn_load_folder = btn_create(L"Open foler", event_open_dialog);
    g_rects[RECT_LAYOUT_BUTTON_OPEN_FOLDER] = &ui.btn_load_folder.b.bounds;

    /* ------------------------------------------------------------ */
    ui.btn_sync_path = btn_create(L"Resynchronize with Explorer", event_sync_explorer);
    g_rects[RECT_LAYOUT_BUTTON_SYNC_EXPLR] = &ui.btn_sync_path.b.bounds;

    /* ------------------------------------------------------------ */

    InitLayout(WIN_WIDTH, WIN_HEIGHT);
    listview_update_sub_rect(&ui.listview);

    event_sync_explorer(&ui.btn_sync_path, &window->ctx);


    int code = window_run(window);

    if (window->worker && window->worker->state == WORKER_IDLE) {
        cache_io_save();
    }

    return code;
}