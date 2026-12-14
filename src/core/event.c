/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "pch.h"
#include "event.h"
#include "dialog.h"
#include "choice_explorer.h"
#include "components/listview/event.h"
#include "window.h"

static wchar_t m_current_path[MAX_PATH] = { 0 };
BOOL g_TriCroissant = FALSE;

static void LaunchThreadScanner(Window* window, ListView* lv, FileVec* lf, wchar_t* path);

void event_open_dialog(Button* sender, WindowContext* context)
{
    ListView* lv = context->ui.data[0];
    wchar_t* chaine = LoadFolderDialog();
    if (chaine == NULL) return;

    StartScanFolder(context->window, chaine, lv);
}

void event_sync_explorer(Button* sender, WindowContext* context) {
    ListView* lv = context->ui.data[0];
    if (CreateChoiceExplorer(context->window->handle, m_current_path, MAX_PATH))
        StartScanFolder(context->window, m_current_path, lv);
    else
        messageBox_view(L"No Windows Explorer windows are open.");
}

static inline int CompareByDirectory(ElementFile* A, ElementFile* B) {
    BOOL isDirAParent = !!(A->flags & ElementParentDirectory);
    BOOL isDirBParent = !!(B->flags & ElementParentDirectory);
    BOOL isDirA = !!(A->flags & ElementDirectory);
    BOOL isDirB = !!(B->flags & ElementDirectory);

    return (isDirB - isDirA) + (isDirBParent - isDirAParent);
}

int CompareByName(const void* a, const void* b, BOOL isAscending)
{
    ElementFile* elemA = (ElementFile*)a;
    ElementFile* elemB = (ElementFile*)b;

    int diff = CompareByDirectory(elemA, elemB);
    if (diff != 0)
        return diff;

    diff = _wcsicmp(elemA->name, elemB->name); // case-insensitive
    return isAscending ? diff : -diff;
}

int CompareBySize(const void* a, const void* b, BOOL isAscending)
{
    ElementFile* elemA = (ElementFile*)a;
    ElementFile* elemB = (ElementFile*)b;

    int diff = CompareByDirectory(elemA, elemB);
    if (diff != 0)
        return diff;

    BOOL ABetter = (elemA->size) > (elemB->size);
    BOOL BBetter = (elemA->size) < (elemB->size);
    diff = ABetter - BBetter;
    return isAscending ? diff : -diff;
}


void StartScanFolder(Window* window, wchar_t* path, ListView* lv) {
    if (window->worker->state == WORKER_BUSY) {
        messageBox_view(L"Please, wait for the last operation to complete");
        return;
    }

    window_set_title(window, path);
    FileVec* lf = ScanFilePath(path);
    listview_update(lv, lf->data, lf->count);

    LaunchThreadScanner(window, lv, lf, path);
}

static void LaunchThreadScanner(Window* window, ListView* lv, FileVec* lf, wchar_t* path) {
    static ScanArg scanData = { 0 };
    scanData.window = window;
    scanData.lf = lf;
    scanData.path = path;
    scanData.listview = lv;

    worker_wake_up(window->worker, feature_async_scan, &scanData);
}