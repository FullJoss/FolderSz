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
#include "vector.h"

typedef struct
{
    wchar_t chemin[MAX_PATH];
    HWND hwndExplorateur;
} ExplorerInfo;

typedef Vec(ExplorerInfo) Vec_ExplorerInfo;

Vec_ExplorerInfo Backend_GetOpenExplorers();
SHELLEXECUTEINFOW GetShellExecInfo(HWND hwnd, wchar_t* filepath);
wchar_t* Backend_ExctractFilePath(IShellItem* pItem);
IShellItem* Backend_DeployDialogSelector(IFileOpenDialog* pDlg);

wchar_t GetLetterKey(WPARAM wParam);
BOOL SafeFread(void* buffer, size_t bufferSize, size_t elementSize, size_t elementCount, FILE* stream, size_t* actualElementsRead);