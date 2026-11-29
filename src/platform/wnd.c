/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "wnd.h"
#include "theme.h"
#include "feature.h"
#include "dialog.h"
#include "Button.h"
#include "list_view.h"
#include "cache/io.h"
#include "dpi.h"
#include "backend.h"
#include "layout.h"
#include "progressBar.h"
#include "threadManager.h"
#include "renderer.h"

static HDC hdcMem = NULL;
static Renderer* renderer = NULL;
static HBITMAP hBmp = NULL;
static HBITMAP hBmpOld = NULL;
static RectF backgroundRect = { 0 };

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static inline void FreeDoubleBuffering();
static inline void RecreateBmpDoubleBuffering(HWND hwnd, int width, int height);
static inline void EnsureDoubleBuffering(HDC hdc, int w, int h);
static inline void ChangeWindowSize(HWND hwnd, WindowDataInformation* window_info, int newW, int newH);

HWND CreateMainWindow(const wchar_t *title, WindowDataInformation *info)
{   
    HINSTANCE hinstance = GetModuleHandle(NULL);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hinstance;
    wc.hbrBackground = g_brushs[IC_WINDOW_COLOR];
    wc.lpszClassName = L"WINDOW_SIMPLE";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(hinstance, MAKEINTRESOURCEW(1));
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;

    RegisterClassW(&wc);

    const POINT INITIAL_WINDOW_POS = { CW_USEDEFAULT , CW_USEDEFAULT };

    DWORD styleFixe = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    
    UINT dpiTemp = GetDpiForSystem();
    info->width = ((info->width * dpiTemp) + 48) / 96;
    info->height = ((info->height * dpiTemp) + 48) / 96;

    RECT rc = { 0, 0, info->width, info->height };
    DWORD dwExStyle = 0;

    AdjustWindowRectEx(&rc, styleFixe, FALSE, dwExStyle);

    int largeurGlobale = rc.right - rc.left;
    int hauteurGlobale = rc.bottom - rc.top;

    HWND temp = CreateWindowExW(
        dwExStyle,
        L"WINDOW_SIMPLE",            
        title,                      
        styleFixe,                   
        INITIAL_WINDOW_POS.x, INITIAL_WINDOW_POS.y,
        largeurGlobale, hauteurGlobale,
        NULL,                      
        NULL,                 
        hinstance,                  
        info                      
    );

    if (!temp) return NULL;

    SetTitleWindowTheme(temp);

    renderer = renderer_create(temp);

    return temp;
}
int LaunchWindow(HWND hwnd)
{
    if (hwnd == NULL)
    {
        return 1;
    }

    ShowWindow(hwnd, SW_SHOWDEFAULT);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (UINT)(msg.lParam);
}

static inline void OnDPIChanged(HWND hwnd, WPARAM wParam, LPARAM lParam, WindowDataInformation* window_info) {
    int newDpiX = LOWORD(wParam);
    int newDpiY = HIWORD(wParam);
    LPRECT pRC = (LPRECT)lParam;

    RECT clientLastRect;
    GetClientRect(hwnd, &clientLastRect);

    SetWindowPos(hwnd,
        NULL,
        pRC->left,
        pRC->top,
        pRC->right - pRC->left,
        pRC->bottom - pRC->top,
        SWP_NOZORDER | SWP_NOACTIVATE);

    RECT clientRect;
    GetClientRect(hwnd, &clientRect);
    int clientWidth = RectW(&clientRect);
    int clientHeight = RectHeight(&clientRect);

    DPI_VALUE = newDpiY;
    RecreateFont(newDpiY);
    g_fontHeight = GetFontHeightDPI(hwnd, g_font);

    ChangeWindowSize(hwnd, window_info, clientWidth, clientHeight);

    UpdateDPIListView();
    UpdateListViewWidthColumn(window_info->lfv);

    RECT lpTotalRect;
    BOOL notEmpty = UnionRect(&lpTotalRect, &clientRect, &clientLastRect);
    if (notEmpty) InvalidateRect(hwnd, &lpTotalRect, FALSE);
}

static inline int OnMouseMove(HWND hwnd, WPARAM wParam, LPARAM lParam, WindowDataInformation* window_info) {
    int xPos = GET_X_LPARAM(lParam);
    int yPos = GET_Y_LPARAM(lParam);

    HandleListViewMouseMove(hwnd, xPos, yPos, window_info->lfv);

    int renderer = 1;
    for (int i = 0; i < window_info->n_buttons; i++)
    {
        if (ButtonHitTest(hwnd, wParam, xPos, yPos, window_info->buttons + i))
            renderer = 0;
    }

    return renderer;
}
static inline int OnLeftButtonDown(HWND hwnd, WPARAM wParam, LPARAM lParam, WindowDataInformation* window_info) {
    int xPos = GET_X_LPARAM(lParam);
    int yPos = GET_Y_LPARAM(lParam);

    if (PtInRect(&window_info->lfv->bounds, (POINT) { xPos, yPos }))
    {
        HandleListViewLButtonDown(hwnd, xPos, yPos, window_info->lfv);
    }

    for (int i = 0; i < window_info->n_buttons; i++)
    {
        if (ButtonClickTest(hwnd, wParam, xPos, yPos, window_info->buttons + i, window_info))
            return 0;
    }

    return 1;
}
static inline int OnPaint(HWND hwnd, WindowDataInformation* window_info) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    renderer_fill_rect(renderer, backgroundRect, IC_WINDOW_COLOR);

    DrawListFileView(hdcMem, window_info->lfv, ps.rcPaint);

    const RECT* pPrBrBounds = &window_info->progressBar->bounds;
    if (g_worker.isBusy) {
        if (g_worker.task == THRD_TASK_SCAN) {
            SetTextColor(hdcMem, g_colors[IC_TEXT]);
            DrawTextW(hdcMem, L"Scan loading ...", -1, pPrBrBounds, DT_CENTER | DT_VCENTER);
        }
    }
    else {
        PaintProgressBar(hdcMem, window_info->progressBar);
    }

    renderer_begin_draw(renderer);
    for (int i = 0; i < window_info->n_buttons; i++)
        ButtonDraw(renderer, window_info->buttons + i);

    BitBlt(hdc, 0, 0, window_info->width, window_info->height, hdcMem, 0, 0, SRCCOPY);

    SelectObject(hdcMem, hOldFont);

    RectF r = { 2.0f, 2.0f, 100.0f, 100.0f };
    renderer_fill_rect(renderer, r, IC_TEXT);
    renderer_end_draw(renderer);
    EndPaint(hwnd, &ps);

    return 0;
}

static inline void RecreateBmpDoubleBuffering(HWND hwnd, int width, int height) {
    if (hBmp)
    {
        SelectObject(hdcMem, hBmpOld);
        DeleteObject(hBmp);
        hBmp = NULL;
    }

    HDC hdc = GetDC(hwnd);
    EnsureDoubleBuffering(hdc, width, height);
    ReleaseDC(hwnd, hdc);
}

static inline void EnsureDoubleBuffering(HDC hdc, int width, int height) {
    if (!hdcMem) hdcMem = CreateCompatibleDC(hdc);
    if (!hBmp) {
        background.right = width;
        background.bottom = height;
        hBmp = CreateCompatibleBitmap(hdc, width, height);
        hBmpOld = (HBITMAP)SelectObject(hdcMem, hBmp);
    }
}

static inline void FreeDoubleBuffering() {
    SelectObject(hdcMem, hBmpOld);
    DeleteObject(hBmp);
    DeleteDC(hdcMem);
}

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WindowDataInformation *window_info = (WindowDataInformation *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    static BOOL trackingMouse = FALSE;

    switch (uMsg)
    {
    case WM_CREATE:
    {
        unsigned nbCache = cache_io_load();
        float percentFillCache = (float)nbCache / MAX_CACHE_ENTRIES;

        unsigned blocSizeFirst = sizeof(int) * MAX_BITMASK_ENTRIES;
        unsigned blocSizeSecond = sizeof(int);
        unsigned blocSizeThirst = sizeof(CacheEntry) * nbCache;

        UINT totalCacheSize = blocSizeFirst + blocSizeSecond + blocSizeThirst;

        CREATESTRUCT *pCreate = (CREATESTRUCT *)lParam;
       
        window_info = (WindowDataInformation *)pCreate->lpCreateParams;
        window_info->progressBar->value = percentFillCache;

        wchar_t buffer[32];
        StrFormatByteSizeW(totalCacheSize, buffer, _countof(buffer));
        swprintf_s(window_info->progressBar->text, 32, L"Cache size %s", buffer);

        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)window_info);

        DPI_VALUE = GetDpiForWindowSafe(hwnd);
        g_fontHeight = GetFontHeightDPI(hwnd, g_font);
        UpdateDPIListView();

        CreateWorker(&g_worker);

        return 0;
    }

    case WM_DPICHANGED:
    {
        OnDPIChanged(hwnd, wParam, lParam, window_info);
        return 0;
    }

    case WM_SETTINGCHANGE: {
        if (lParam && wcscmp((const wchar_t*)lParam, L"ImmersiveColorSet") == 0) {
            ResyncColorTheme();
            SetTitleWindowTheme(hwnd);
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        }
        break;
    }

    case WM_MOUSEMOVE:
    {
        if (!trackingMouse) {
            TRACKMOUSEEVENT tme;
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            tme.dwHoverTime = HOVER_DEFAULT;

            if (TrackMouseEvent(&tme)) {
                trackingMouse = TRUE;
            }
        }

        if (OnMouseMove(hwnd, wParam, lParam, window_info) == 0)
            return 0;

        break;
    }
    case WM_MOUSELEAVE: {
        trackingMouse = FALSE;

        for (int i = 0; i < window_info->n_buttons; i++) {
            window_info->buttons[i].state = PBS_NORMAL;
        }

        InvalidateRect(hwnd, NULL, FALSE);
        break;
    }

    case WM_MOUSEWHEEL:
    {
        int wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
        HandleListViewMouseWheel(hwnd, wheelDelta, lParam, window_info->lfv);
        break;
    }

    case WM_LBUTTONDBLCLK:
    {
        int xPos = GET_X_LPARAM(lParam);
        int yPos = GET_Y_LPARAM(lParam);
        HandleListViewLButtonDoubleClick(hwnd, xPos, yPos, window_info->lfv);
        return 0;
    }

    case WM_KEYDOWN:
    {
        HandleListViewKeyDown(hwnd, wParam, window_info->lfv);
        return 0;
    }


    case WM_LBUTTONDOWN:
    {
        if (OnLeftButtonDown(hwnd, wParam, lParam, window_info) == 0)
            return 0;
        break;
    }

    case WM_LBUTTONUP:
    {
        HandleListViewLButtonUp(hwnd, window_info->lfv);
        break;
    }

    case WM_PAINT:
    {
        if (OnPaint(hwnd, window_info) == 0) return 0;
        break;
    }

    case WM_DESTROY:
    {
        BOOL scan_finished = !g_worker.isBusy || g_worker.task != THRD_TASK_SCAN;
        if (scan_finished) {
            cache_io_save();
        }
        FreeDoubleBuffering();
        PostQuitMessage(0);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

static inline void ChangeWindowSize(HWND hwnd, WindowDataInformation* window_info, int newwidth, int newheight) {
    window_info->width = newwidth;
    window_info->height = newheight;
    RecreateBmpDoubleBuffering(hwnd, newwidth, newheight);
    InitLayout(newwidth, newheight);
}