/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once
#include "pch.h"
#include "type.h"
#include "feature.h"
#include "vector.h"

void DrawListFileView(HDC hdc, ListFileView* lfv, RECT rcPaint);

void HandleListViewLButtonUp(HWND hWnd, ListFileView* listView);
void HandleListViewLButtonDoubleClick(HWND hWnd, int x, int y, ListFileView* lfv);
void HandleListViewMouseMove(HWND hWnd, int x, int y, ListFileView* listView);
void HandleListViewLButtonDown(HWND hWnd, int x, int y, ListFileView* listView);
void HandleListViewMouseWheel(HWND hWnd, int wheelDelta, LPARAM lParam, ListFileView* listView);
void HandleListViewKeyDown(HWND hwnd, WPARAM wParam, ListFileView* lfv);

void UpdateListFileView(HWND hwnd, ListFileView* lfv, FileVec* newlist, BOOL sort);
void FreeListFileView(ListFileView* lfv);
void UpdateDPIListView();
void UpdateListViewWidthColumn(ListFileView* lfv);

static inline int RectW(const RECT* renderer) { return renderer->right - renderer->left; }
static inline int RectHeight(const RECT* renderer) { return renderer->bottom - renderer->top; }