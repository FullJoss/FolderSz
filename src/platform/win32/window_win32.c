#ifdef _WIN32
#include "window.h"
#include "window/event.h"
#include "theme.h"
#include "renderer.h"
#include <windows.h>
#include <stdint.h>
#include <PathCch.h>
#include <windowsx.h>

#include <shellapi.h>

static LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

void window_initialize(Window* pWin, Window* parent)
{
    HINSTANCE hinstance = GetModuleHandle(NULL);

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hinstance;
    wc.hbrBackground = (HBRUSH)(COLOR_BACKGROUND+1);
    wc.lpszClassName = L"WINDOW_SIMPLE";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(hinstance, MAKEINTRESOURCEW(1));
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;

    RegisterClassW(&wc);

    const POINT INITIAL_WINDOW_POS = { CW_USEDEFAULT , CW_USEDEFAULT };

    DWORD styleFixe = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);

    UINT dpiTemp = GetDpiForSystem();
    LONG width = ((pWin->width * dpiTemp) + 48) / 96;
    LONG height = ((pWin->height * dpiTemp) + 48) / 96;

    RECT rc = { 0, 0, width, height };
    DWORD dwExStyle = 0;

    AdjustWindowRectEx(&rc, styleFixe, FALSE, dwExStyle);

    int g_Width = rc.right - rc.left;
    int g_Height = rc.bottom - rc.top;

    HWND hwndParent = parent ? parent->handle : NULL;

    HWND temp = CreateWindowExW(
        dwExStyle,
        L"WINDOW_SIMPLE",
        pWin->title,
        styleFixe,
        INITIAL_WINDOW_POS.x, INITIAL_WINDOW_POS.y,
        g_Width, g_Height,
        hwndParent,
        NULL,
        hinstance,
        pWin
    );

    if (!temp) return NULL;


    set_window_theme(temp, is_dark_mode_on());

    pWin->handle = temp;
    pWin->dpi_coef = 96.0f / dpiTemp;
}

int window_run(Window* window, bool* shouldRun) {
    HWND hwnd = window->handle;
    if (hwnd == NULL)
    {
        return 1;
    }

    ShowWindow(hwnd, SW_SHOWDEFAULT);

    MSG msg = { 0 };
    while ((shouldRun == NULL || *shouldRun) && GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (UINT)(msg.lParam);
}


static LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    Window* window = (Window*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    
    static BOOL trackingMouse = FALSE;

    float coefDPI = window ? window->dpi_coef : 1.0f;
    
    PointF pt_mouse = {
        (float)GET_X_LPARAM(lParam) * coefDPI,
        (float)GET_Y_LPARAM(lParam) * coefDPI
    };

    ActionResult actList = ACT_RESULT_NOTHING;
    switch (uMsg)
    {
    case WM_CREATE:
    {
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        window = (Window*)pCreate->lpCreateParams;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)window);
        win_on_create(window);
        return 0;
    }
    case WM_MOUSEMOVE: {
        if (window && !window->mouse_track) {
            TRACKMOUSEEVENT tme;
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            tme.dwHoverTime = HOVER_DEFAULT;

            if (TrackMouseEvent(&tme)) {
                window->mouse_track = true;
            }
        }

        win_on_mouse_move(window, pt_mouse);
        break;
    }
    case WM_DPICHANGED: {
        int newDpiX = LOWORD(wParam);
        int newDpiY = HIWORD(wParam);
        win_on_set_dpi(window, newDpiX, newDpiY);
        break;
    }
    case WM_SETTINGCHANGE: win_on_set_setting(window);
        break;
    case WM_MOUSELEAVE: 
        if (!window) break;
        win_on_mouse_leave(window);
        window->mouse_track = false;
        break;

    case WM_MOUSEWHEEL:
    {
        int wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
        float wheel = (float)wheelDelta / WHEEL_DELTA;
        win_on_mouse_wheel(window, wheel);
        return 0;
    }
    case WM_LBUTTONDBLCLK:
    {
        win_on_dbl_clk_left(window, pt_mouse);
        return 0;
    }
    case WM_KEYDOWN:
    {
        win_on_key_down(window, wParam);
        return 0;
    }
    case WM_LBUTTONDOWN:
    {
        win_on_mouse_down_left(window, pt_mouse);
        break;
    }
    case WM_LBUTTONUP:
    {
        win_on_mouse_up_left(window, pt_mouse);
        return 0;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        win_on_paint(window);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
    {
        win_on_destroy(window);
        PostQuitMessage(0);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

void window_invalidate(Window* window, RectF* rect) {
    if (rect) {
        RECT r = {
            (LONG)rect->left,
            (LONG)rect->top,
            (LONG)rect->right,
            (LONG)rect->bottom
        };
        InvalidateRect(window->handle, &r, FALSE);
    }
    else {                 
        InvalidateRect(window->handle, NULL, FALSE);
    }
}

void window_hide(Window* window) {
    ShowWindow(window->handle, SW_HIDE);
}

void window_beep(Window* window) {
    MessageBeep(MB_ICONWARNING);
}

void window_track_mouse_start(Window* window) {
    SetCapture(window->handle);
}

void window_track_mouse_stop(Window* window) {
    if (GetCapture() == window->handle) {
        ReleaseCapture();
    }
}

void window_set_title(Window* window, wchar_t* title) {
    SetWindowTextW(window->handle, title);
    window->title = title;
}

bool window_execute_file(Window* window, wchar_t* filepath) {
    SHELLEXECUTEINFOW sei = { 0 };
    sei.cbSize = sizeof(SHELLEXECUTEINFOW);
    sei.fMask = SEE_MASK_FLAG_NO_UI;
    sei.hwnd = window->handle;
    sei.lpVerb = L"open";
    sei.lpFile = filepath;
    sei.lpParameters = NULL;
    sei.lpDirectory = NULL;
    sei.nShow = SW_SHOWNORMAL;

    return ShellExecuteExW(&sei);
}


void window_resize(Window* window, unsigned w, unsigned h) {
    DWORD styleFixe = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);

    UINT dpiTemp = GetDpiForSystem();
    LONG width = w / window->dpi_coef;
    LONG height = h / window->dpi_coef;

    RECT rc = { 0, 0, width, height };
    DWORD dwExStyle = 0;

    AdjustWindowRectEx(&rc, styleFixe, FALSE, dwExStyle);

    int g_Width = rc.right - rc.left;
    int g_Height = rc.bottom - rc.top;

    SetWindowPos(window->handle, NULL, 0, 0, g_Width, g_Height, SWP_NOMOVE | SWP_NOZORDER);
    renderer_resize(window->renderer, width, height);
}

#endif