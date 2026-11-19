/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include <windows.h>
#include <exdisp.h>
#include <shlobj.h>
#include "type.h"
#include "choice_explorer.h"

int Backend_GetOpenExplorers(ExplorerInfo* outList, int maxCapacity);
SHELLEXECUTEINFOW GetShellExecInfo(HWND hwnd, wchar_t* filepath);
wchar_t* Backend_ExctractFilePath(IShellItem* pItem);
IShellItem* Backend_DeployDialogSelector(IFileOpenDialog* pDlg);

wchar_t GetLetterKey(WPARAM wParam);
BOOL SafeFread(void* buffer, size_t bufferSize, size_t elementSize, size_t elementCount, FILE* stream, size_t* actualElementsRead);