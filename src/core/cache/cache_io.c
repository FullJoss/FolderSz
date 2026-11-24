/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#include "cache/defs.h"
#include "cache/priv.h"
#include "cache/io.h"
#include "backend.h"

static inline BOOL read_cache_bin(wchar_t* filename);
static inline FileResultIO read_buckets(FILE* f);
static inline FileResultIO read_nb_entries(FILE* f);
static inline FileResultIO read_entries(FILE* f);
static inline FileResultIO write_buckets(FILE* f);
static inline FileResultIO write_nb_entries(FILE* f);
static inline FileResultIO write_entries(FILE* f);
static inline void pack_buckets_to(unsigned* bitTable);
static inline void unpack_buckets(unsigned* bitTable);

/************************
*  GENERAL FUNCTION
*************************/

size_t cache_io_load()
{
    if (read_cache_bin(CACHE_FILE_NAME)) {
        return get_entries_count();
    }
    else {
        fill_buckets_per_byte(0xFF);
        set_entries_count(0);
    }
    return 0;
}

void cache_io_save()
{
    FILE* f = NULL;
    if (_wfopen_s(&f, CACHE_FILE_NAME, L"wb") == 0 && f != NULL)
    {
        switch (write_buckets(f)) {
        case FILE_R_IO_FAILED: goto interrupt_save;
        case FILE_R_IO_CORRUPT: goto clean_corrupt_cache;
        }

        switch (write_nb_entries(f)) {
        case FILE_R_IO_FAILED: goto interrupt_save;
        case FILE_R_IO_CORRUPT: goto clean_corrupt_cache;
        }

        switch (write_entries(f)) {
        case FILE_R_IO_FAILED: goto interrupt_save;
        case FILE_R_IO_CORRUPT: goto clean_corrupt_cache;
        }

    interrupt_save:
        fclose(f);
    }

    return;

clean_corrupt_cache:
    if (f) {
        fclose(f);
        _wremove(CACHE_FILE_NAME);
    }
}

/************************
*  INLINE FUNCTION BODY
*************************/

static inline BOOL read_cache_bin(wchar_t* filename) {

    FILE* f = NULL;

    if (_wfopen_s(&f, filename, L"rb") == 0 && f != NULL)
    {
        if (read_buckets(f) != FILE_R_IO_SUCCESS)    goto error_read_file;
        if (read_nb_entries(f) != FILE_R_IO_SUCCESS) goto error_read_file;
        if (read_entries(f) != FILE_R_IO_SUCCESS)    goto error_read_file;

        fclose(f);
        return TRUE;
    }

error_read_file:
    if (f) fclose(f);
    VecFree(&g_CacheEntriesVec);
    return FALSE;
}

static inline FileResultIO read_buckets(FILE* f) {
    size_t cacheBitTable_size = MAX_BITMASK_ENTRIES * sizeof(unsigned);
    unsigned* cacheBitTable = malloc(cacheBitTable_size);

    FileResultIO result = FILE_R_IO_SUCCESS;

    if (SafeFread(cacheBitTable, cacheBitTable_size, sizeof(unsigned), MAX_BITMASK_ENTRIES, f, NULL)) {
        unpack_buckets(cacheBitTable);
    }
    else {
        result = FILE_R_IO_FAILED;
    }

    free(cacheBitTable);

    return result;
}

static inline FileResultIO write_buckets(FILE* f) {
    unsigned* cacheBitTable = malloc(MAX_BITMASK_ENTRIES * sizeof(unsigned));

    if (!cacheBitTable) {
        return FILE_R_IO_FAILED;
    }

    pack_buckets_to(cacheBitTable);

    size_t counter = fwrite(cacheBitTable, sizeof(unsigned), MAX_BITMASK_ENTRIES, f);

    free(cacheBitTable);

    if (counter != MAX_BITMASK_ENTRIES) {
        return FILE_R_IO_CORRUPT;
    }

    return FILE_R_IO_SUCCESS;
}

static inline FileResultIO read_nb_entries(FILE* f) {
    size_t counter = fread(&g_CacheEntriesVec.count, sizeof(unsigned), 1, f);
    if (counter != 1)
        return FILE_R_IO_CORRUPT;
    return FILE_R_IO_SUCCESS;
}

static inline FileResultIO write_nb_entries(FILE* f) {
    size_t counter = fwrite(&g_CacheEntriesVec.count, sizeof(unsigned int), 1, f);
    if (counter != 1)
        return FILE_R_IO_CORRUPT;
    return FILE_R_IO_SUCCESS;
}

static inline FileResultIO read_entries(FILE* f) {
    if (g_CacheEntriesVec.count > 0) {
        size_t bufferRAMSize = sizeof(CacheEntry) * g_CacheEntriesVec.count;
        VecUpdateCapacity(&g_CacheEntriesVec, g_CacheEntriesVec.count);

        size_t counter = fread(g_CacheEntriesVec.data, sizeof(CacheEntry), g_CacheEntriesVec.count, f);

        if (counter != g_CacheEntriesVec.count) {
            return FILE_R_IO_CORRUPT;
        }
    }

    return FILE_R_IO_SUCCESS;
}

static inline FileResultIO write_entries(FILE* f) {
    size_t g_counter = 0;
    for (size_t i = 0; i < MAX_CACHE_ENTRIES;i++) {
        if (g_CacheBuckets[i] != INVALID_BUCKET_VALUE)
        {
            size_t counter = fwrite(g_CacheEntriesVec.data + g_CacheBuckets[i], sizeof(CacheEntry), 1, f);
            if (counter != 1) return FILE_R_IO_CORRUPT;
            g_counter++;
        }
    }

    if (g_counter != g_CacheEntriesVec.count) {
        return FILE_R_IO_CORRUPT;
    }

    return FILE_R_IO_SUCCESS;
}



static inline void pack_buckets_to(unsigned* bitTable) {
    memset(bitTable, 0, MAX_BITMASK_ENTRIES * sizeof(unsigned));

    for (size_t i = 0; i < MAX_CACHE_ENTRIES; i++) {
        if (entrie_exist_at(i)) {
            SET_BIT_USE(bitTable, i);
        }
    }
}

static inline void unpack_buckets(unsigned* bitTable) {
    unsigned j = 0;
    for (size_t i = 0; i < MAX_CACHE_ENTRIES; i++) {
        if (GET_BIT_USE(bitTable, i)) {
            link_entrie_bucket(i, j);
            j++;
        }
        else {
            link_entrie_bucket(i, INVALID_BUCKET_VALUE);
        }
    }
}
