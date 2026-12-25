/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include "color.h"
#include <stdint.h>
#include <stdbool.h>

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

extern Color g_colors[IC_COUNT];

bool is_dark_mode_on();
void set_window_theme(void* hWnd, bool isDarkMode);

static inline void sync_color_theme(bool darkmode) {
    if (darkmode) {
        g_colors[IC_WINDOW_COLOR] = color(28, 28, 28);
        g_colors[IC_BTN_BACKGROUND] = color(40, 40, 40);
        g_colors[IC_BTN_HOVER] = color(45, 45, 45);
        g_colors[IC_BTN_CLICK] = color(35, 35, 35);
        g_colors[IC_BTN_BORDER] = color(70, 70, 70);
        g_colors[IC_BTN_HOVER_BORDER] = color(0, 125, 237);

        g_colors[IC_LV_BACKGROUND] = color(28, 28, 28);
        g_colors[IC_LV_BORDER] = color(43, 43, 43);
        g_colors[IC_LV_TRACK] = color(32, 32, 32);
        g_colors[IC_LV_THUMB] = color(74, 74, 74);
        g_colors[IC_LV_THUMB_DRAG] = color(0, 120, 212);
        g_colors[IC_LV_ROW_SELECT] = color(45, 45, 45);
        g_colors[IC_LV_ROW_SELECT_BORDER] = color(0, 125, 237);
        g_colors[IC_LV_ROW_HOVER] = color(38, 38, 38);
        g_colors[IC_LV_HEAD] = color(32, 32, 32);
        g_colors[IC_LV_HEAD_HOVER] = color(40, 40, 40);

        g_colors[IC_TEXT] = color(230, 230, 240);
        g_colors[IC_TEXT_MUTED] = color(160, 160, 160);
    }
    else {
        g_colors[IC_WINDOW_COLOR] = color(255, 255, 255);
        g_colors[IC_BTN_BACKGROUND] = color(245, 245, 247);
        g_colors[IC_BTN_HOVER] = color(240, 240, 250);
        g_colors[IC_BTN_CLICK] = color(225, 225, 230);
        g_colors[IC_BTN_BORDER] = color(220, 220, 225);
        g_colors[IC_BTN_HOVER_BORDER] = color(0, 125, 237);

        g_colors[IC_LV_BACKGROUND] = color(255, 255, 255);
        g_colors[IC_LV_BORDER] = color(225, 225, 230);
        g_colors[IC_LV_TRACK] = color(245, 245, 247);
        g_colors[IC_LV_THUMB] = color(200, 200, 205);
        g_colors[IC_LV_THUMB_DRAG] = color(0, 120, 212);
        g_colors[IC_LV_ROW_SELECT] = color(230, 242, 255);
        g_colors[IC_LV_ROW_SELECT_BORDER] = color(0, 125, 237);
        g_colors[IC_LV_ROW_HOVER] = color(245, 247, 250);
        g_colors[IC_LV_HEAD] = color(245, 245, 247);
        g_colors[IC_LV_HEAD_HOVER] = color(235, 235, 240);

        g_colors[IC_TEXT] = color(0, 0, 0);
        g_colors[IC_TEXT_MUTED] = color(88, 97, 102);
    }
}
