/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include "pch.h"

typedef enum {
    IC_WINDOW_COLOR,
    IC_BTN_BACKGROUND,
    IC_BTN_HOVER,
    IC_BTN_CLICK,
    IC_BTN_BORDER,
    IC_BTN_HOVER_BORDER,
    IC_LV_BACKGROUND,
    IC_LV_BORDER,
    IC_LV_TRACK,
    IC_LV_THUMB,
    IC_LV_THUMB_DRAG,
    IC_LV_ROW_SELECT,
    IC_LV_ROW_SELECT_BORDER,
    IC_LV_ROW_HOVER,
    IC_LV_HEAD,
    IC_LV_HEAD_HOVER,
    IC_TEXT,
    IC_TEXT_MUTED,
    IC_COUNT
} ColorIndex;

extern COLORREF g_colors[IC_COUNT];
extern HBRUSH g_brushs[IC_COUNT];
extern HFONT g_font;
extern HPEN CONST_PEN_SELECTION;
extern HIMAGELIST g_systemImageList;
extern int g_fontHeight;

BOOL IsDarkMode();
void InitTheme();
void FreeTheme();
void SetListViewTheme(HWND);
void SetTitleWindowTheme(HWND hWnd);
void ResyncColorTheme();
void RecreateFont(int dpi);
