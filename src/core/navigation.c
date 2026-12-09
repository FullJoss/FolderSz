#include "event.h"
#include "navigation.h"
#include "feature.h"
#include "dialog.h"
#include "backend.h"

static void BackParentDirectory(wchar_t* path);
static inline size_t LastAntiSlashSearch(wchar_t* path, size_t len);
static inline void CutPath(wchar_t* path, size_t index);
static inline void ExploreDir(HWND hwnd, wchar_t* path, ListView* lv);
static inline void ExploreOrExecute(HWND hwnd, ElementFile* elem, wchar_t* buffer, ListView* lv);

void OnDoubleClickRow(HWND hwnd, ListView* lv) {

    if (lv->rows.idx_select < 0 || lv->rows.idx_select >= lv->rows.count)
        return;

    ElementFile* elem = lv->sortedRows.data[lv->rows.idx_select];

    if (elem->flags & (ElementCache | ElementPartition)) {
        return;
    }

    static wchar_t buffer[MAX_PATH];
    static wchar_t bufferCurrentPath[MAX_PATH];
    GetWindowTextW(hwnd, bufferCurrentPath, MAX_PATH);

    if (elem->flags & ElementParentDirectory) {
        BackParentDirectory(bufferCurrentPath);
        ExploreDir(hwnd, bufferCurrentPath, lv);
        return;
    }
    
    PathCombineW(buffer, bufferCurrentPath, elem->name);
    
    ExploreOrExecute(hwnd, elem, buffer, lv);
}

static void BackParentDirectory(wchar_t* path) {
    size_t len = wcslen(path);

    const size_t minLen = wcslen(L"C:\\");

    if (len <= minLen) return;

    while (len > minLen && path[len - 1] == L'\\') {
        len--;
    }

    size_t iLastSlash = LastAntiSlashSearch(path, len);

    if (iLastSlash > 0) {
        CutPath(path, iLastSlash);
    }
}

static inline size_t LastAntiSlashSearch(wchar_t *path, size_t len) {
    for (size_t i = len; i > 0; i--) {
        if (path[i] == L'\\') {
            return i;
        }
    }

    return 0;
}

static inline void ExploreOrExecute(HWND hwnd, ElementFile* elem, wchar_t* buffer, ListView* lv) {
    if (elem->flags & ElementDirectory) {

        if (elem->flags & ElementSystem) {
            BOOL user_has_accepted = messageBox_confirm(L"This is a system folder, do you want to continue?", FALSE);
            if (!user_has_accepted)
                return;
        }

        ExploreDir(hwnd, buffer, lv);
    }
    else {
        SHELLEXECUTEINFOW sei = GetShellExecInfo(hwnd, buffer);
        BOOL result = ShellExecuteExW(&sei);

        if (!result) {
            messageBox_error(L"Error to open this file", L"Execution error");
        }
    }
}

static inline void ExploreDir(HWND hwnd, wchar_t* path, ListView* lv) {
    StartScanFolder(hwnd, path, lv);
}

static inline void CutPath(wchar_t* path, size_t index) {
    if (index == 2 && path[1] == L':') {
        path[3] = L'\0';
    }
    else {
        path[index] = L'\0';
    }
}
