/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#pragma once

#include "cache.h"
#include "type.h"
#include <windows.h>

size_t cache_io_load();
void cache_io_save();