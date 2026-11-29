/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "button.h"
#include "theme.h"

static inline int GetButtonState(WPARAM wParam, BOOL isOver);
static inline ColorIndex ButonStateToIndexColor(int state);

Button CreateButton(const wchar_t* name, Callback event) {
    Button btn = { 0 };
    btn.text = name;
    btn.state = PBS_NORMAL;
    btn.on_click = event;
    return btn;
}

BOOL ButtonHitTest(HWND hwnd, WPARAM wParam, int x, int y, Button *button)
{
    BOOL isOver = PtInRect(&button->bounds, (POINT){x, y});
    int newstate = GetButtonState(wParam, isOver);

    if (newstate != button->state)
    {
        button->state = newstate;
        InvalidateRect(hwnd, &button->bounds, FALSE);
    }

    return isOver;
}

BOOL ButtonClickTest(HWND hwnd, WPARAM wParam, int x, int y, Button* button, WindowDataInformation* pData)
{
    if (wParam & MK_LBUTTON)
    {
        POINT p = {x, y};

        if (PtInRect(&button->bounds, p))
        {
            button->on_click(hwnd, pData);
            return TRUE;
        }
    }
    return FALSE;
}

void ButtonDraw(Renderer* renderer, Button* button)
{
    ColorIndex index = ButonStateToIndexColor(button->state);
    RectF rTemp = { button->bounds.left, button->bounds.top, button->bounds.right, button->bounds.bottom };
    renderer_fill_rect(renderer, rTemp, index);

    index = (button->state == PBS_HOT) ? IC_BTN_HOVER_BORDER : IC_BTN_BORDER;
    renderer_draw_rect(renderer, rTemp, index, 1.0f);

    renderer_draw_text(renderer, button->text, rTemp, IC_TEXT);
}

static inline int GetButtonState(WPARAM wParam, BOOL isOver) {
    int newstate = isOver ? PBS_HOT : PBS_NORMAL;

    BOOL isLeftPressed = (wParam & MK_LBUTTON);
    if (isLeftPressed)
    {
        newstate = isOver ? PBS_PRESSED : PBS_NORMAL;
    }

    return newstate;
}

static inline ColorIndex ButonStateToIndexColor(int state) {
    switch (state) {
    case PBS_PRESSED:
        return IC_BTN_CLICK;
    case PBS_HOT:
        return IC_BTN_HOVER;
    default:
        return IC_BTN_BACKGROUND;
    }
}