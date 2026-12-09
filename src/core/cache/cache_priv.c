
/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "cache/priv.h"
#include "dialog.h"

#define MANTISSA_BITS 27U
#define EXPONENT_BITS 5U
#define MAX_MANTISSA  ((1ULL << MANTISSA_BITS) - 1ULL) // 0x07FFFFFF
#define MAX_SHIFT     ((1U << EXPONENT_BITS) - 1U)     // 31

unsigned g_CacheBuckets[MAX_CACHE_ENTRIES];
CacheVec g_CacheEntriesVec = { 0 };

static inline bool isCacheNotFounded(size_t i, uint64_t hash);
static inline bool move_cursor_index(size_t* i, uint64_t hash);
static FSize32 encode_size(uint64_t val);
static uint64_t decode_size(FSize32 sc);

CacheStatus cache_find_size(uint64_t hash, uint32_t dateActuelle, uint64_t* outTaille)
{

    CacheStatus res = CACHE_STATUS_UNDEFINED;

    size_t index = (size_t)(hash % MAX_CACHE_ENTRIES);
    if (!move_cursor_index(&index, hash))
    {
        messageBox_view(L"Critical error: The hash table is full!");
        return CACHE_STATUS_ERROR;
    }

    if (entrie_exist_at(index)) {
        CacheEntry* cache = get_entrie_at(index);
        if (cache->derniereModif == dateActuelle)
        {
            *outTaille = decode_size(cache->size);
            res = CACHE_STATUS_UPDATE;
        }
        else {
            res = CACHE_STATUS_OLD;
        }
    }

    return res;
}

void cache_update(uint64_t hash, uint64_t size, uint32_t time) {
    size_t index = (size_t)(hash % MAX_CACHE_ENTRIES);
    size_t depart = index;

    if (move_cursor_index(&index, hash) == false) {
        messageBox_view(L"Erreur critique : La table de hachage est pleine !");
        return;
    }

    if (entrie_exist_at(index) == false) {
        // Insert
        g_CacheBuckets[index] = (unsigned)g_CacheEntriesVec.count;

        CacheEntry newelement = { 0 };
        newelement.hash = hash;
        VecPush(&g_CacheEntriesVec, newelement);
    }

    // Update
    CacheEntry* cache = get_entrie_at(index);
    cache->size = encode_size(size);
    cache->derniereModif = time;
}

uint64_t fnv_1a(const wchar_t* chemin)
{
    uint64_t hash = 0xcbf29ce484222325ULL;
    const uint64_t prime = 0x100000001b3ULL;

    for (size_t i = 0; chemin[i] != L'\0'; ++i)
    {
        // two bytes (UNICODE)
        uint8_t byte1 = (uint8_t)(chemin[i] & 0xFF);
        hash ^= byte1;
        hash *= prime;

        uint8_t byte2 = (uint8_t)((chemin[i] >> 8) & 0xFF);
        hash ^= byte2;
        hash *= prime;
    }

    return hash;
}

static inline bool move_cursor_index(size_t* i, uint64_t hash) {
    size_t begin = *i;
    while (isCacheNotFounded(*i, hash)) {
        *i = (*i + 1) % MAX_CACHE_ENTRIES;

        if (begin == *i) {
            return false;
        }
    }

    return true;
}

static inline bool isCacheNotFounded(size_t i, uint64_t hash) {
    return (entrie_exist_at(i) && get_entrie_at(i)->hash != hash);
}

static FSize32 encode_size(uint64_t val) {
    FSize32 result = { 0 };
    uint32_t shift = 0;
    while (val > MAX_MANTISSA && shift < MAX_SHIFT) {
        val >>= 1;
        shift++;
    }

    if (val > MAX_MANTISSA) {
        val = MAX_MANTISSA;
    }

    result.mantissa = (uint32_t)val;
    result.shift = shift;
    return result;
}

static uint64_t decode_size(FSize32 sc) {
    return (uint64_t)sc.mantissa << sc.shift;
}