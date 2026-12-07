#pragma once
#include "pch.h"
#include "type.h"
#include "components/listview/defs.h"

void OnDoubleClickRow(HWND hwnd, ListView* lfv);
static void BackParentDirectory(wchar_t* path);