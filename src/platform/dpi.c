/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#ifdef _WIN32
#include "dpi.h"

void force_sharp_window(void)
{
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");

    // 1. Per-Monitor V2 (Windows 10 1703+)
    if (hUser32)
    {
        typedef BOOL(WINAPI* SetProcessDpiAwarenessContextProc)(DPI_AWARENESS_CONTEXT);
        SetProcessDpiAwarenessContextProc pSetDpiV2 =
            (SetProcessDpiAwarenessContextProc)GetProcAddress(hUser32, "SetProcessDpiAwarenessContext");
        if (pSetDpiV2 && pSetDpiV2(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
        {
            return;
        }
    }

    // 2. Per-Monitor V1 (Windows 8.1+)
    HMODULE hShcore = GetModuleHandleW(L"shcore.dll");
    if (!hShcore)
        hShcore = LoadLibraryW(L"shcore.dll");

    if (hShcore)
    {
        typedef enum
        {
            PROCESS_DPI_UNAWARE = 0,
            PROCESS_SYSTEM_DPI_AWARE = 1,
            PROCESS_PER_MONITOR_DPI_AWARE = 2
        } PROCESS_DPI_AWARENESS;
        typedef HRESULT(WINAPI* SetProcessDpiAwarenessProc)(PROCESS_DPI_AWARENESS);
        SetProcessDpiAwarenessProc pSetDpi =
            (SetProcessDpiAwarenessProc)GetProcAddress(hShcore, "SetProcessDpiAwareness");
        if (pSetDpi && SUCCEEDED(pSetDpi(PROCESS_PER_MONITOR_DPI_AWARE)))
        {
            return;
        }
    }

    // 3. System Aware (Windows Vista / 7)
    if (hUser32)
    {
        BOOL(WINAPI * pSetDpiOld)(void) =
            (BOOL(WINAPI*)(void))GetProcAddress(hUser32, "SetProcessDPIAware");
        if (pSetDpiOld)
        {
            pSetDpiOld();
        }
    }
}

int get_dpi_for_window(void* windowHandle) {
    HWND hwnd = windowHandle;
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        typedef UINT(WINAPI* PFN_GetDpiForWindow)(HWND);
        PFN_GetDpiForWindow pGetDpi = (PFN_GetDpiForWindow)GetProcAddress(hUser32, "GetDpiForWindow");
        if (pGetDpi) {
            return pGetDpi(hwnd);
        }
    }

    return 96;
}
#endif