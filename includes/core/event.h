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
#include "components/button.h"

void event_sync_explorer(Button* sender, WindowContext* context);
void event_open_dialog(Button* sender, WindowContext* context);
void StartScanFolder(Window* window, wchar_t* path, ListView* lfv);

int CompareByName(const void* a, const void* b, BOOL isAscending);
int CompareBySize(const void* a, const void* b, BOOL isAscending);