/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include "feature.h"
#include "wnd.h"
#include "type.h"
#include "components/listview/defs.h"

extern ThrdWorker g_worker;

void LaunchChoiceExplorer(HWND, ListView* lv);
void OpenDialogFolder(HWND, ListView* lv);
void StartScanFolder(HWND hwnd, wchar_t* path, ListView* lfv);

int CompareByName(const void* a, const void* b, BOOL isAscending);
int CompareBySize(const void* a, const void* b, BOOL isAscending);