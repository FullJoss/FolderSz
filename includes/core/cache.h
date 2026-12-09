/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#pragma once

#include "cache/defs.h"
#include "Windows.h"

ULONGLONG SearchFolderSize(const wchar_t *dossierPath, FILETIME lastModif);