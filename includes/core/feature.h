/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include "type.h"
#include "vector.h"
#include "components/listview/defs.h"
#include "window/defs.h"

#define MAX_LISTVIEW_ELEMENT 5

typedef struct {
    Window* window;
    wchar_t* path;
    FileVec* lf;
} ScanArg;

extern wchar_t *current_path;

wchar_t *LoadFolderDialog();

void feature_async_scan(ScanArg* arg);

FileVec* ScanFilePath(const wchar_t *dossierPath);

void OnDoubleClickRow(HWND hwnd, ListView* lv);

static inline void AddFlagsElement(ElementFile *element, ElementFlags flag)
{
    element->flags |= flag;
}
static inline void RemoveFlagsElement(ElementFile *element, ElementFlags flag)
{
    element->flags &= ~flag;
}
static inline BOOL CompareFlagsElement(ElementFile *A, ElementFile *B, ElementFlags flag)
{
    return ((A->flags ^ B->flags) & flag);
}