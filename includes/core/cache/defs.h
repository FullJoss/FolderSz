/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#pragma once

#include "vector.h"
#include <stdint.h>
#include <stdbool.h>

#define CACHE_FILE_NAME         L"FolderSz.cache"
#define MAX_CACHE_ENTRIES       312083
#define MAX_BITMASK_ENTRIES     ((MAX_CACHE_ENTRIES + 31) / 32)

#define INVALID_BUCKET_VALUE    ((unsigned)(-1))

#define GET_BIT_USE(mask, idx)  ((mask)[(idx) >> 5] &   (1U << ((idx) & 31)))
#define SET_BIT_USE(mask, idx)  ((mask)[(idx) >> 5] |=  (1U << ((idx) & 31)))

typedef struct {
    uint32_t mantissa : 27;
    uint32_t shift : 5;
} FSize32;

typedef struct
{
    uint64_t hash;
    FSize32 size;
    uint32_t derniereModif;
} CacheEntry;

typedef enum {
    FILE_R_IO_SUCCESS,
    FILE_R_IO_CORRUPT,
    FILE_R_IO_FAILED
} FileResultIO;

typedef enum
{
    CACHE_STATUS_UNDEFINED,
    CACHE_STATUS_UPDATE,
    CACHE_STATUS_OLD,
    CACHE_STATUS_ERROR
} CacheStatus;

typedef Vec(CacheEntry) CacheVec;