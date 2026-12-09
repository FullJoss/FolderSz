/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#pragma once

#include "cache/defs.h"
#include <memory.h>

extern unsigned g_CacheBuckets[MAX_CACHE_ENTRIES];
extern CacheVec g_CacheEntriesVec;
extern int cache_not_opened;

uint64_t fnv_1a(const wchar_t* chemin);
void cache_update(uint64_t hash, uint64_t size, uint32_t time);
CacheStatus cache_find_size(uint64_t hash, uint32_t dateActuelle, uint64_t* outTaille);

static inline size_t get_entries_count() {
	return g_CacheEntriesVec.count;
}

static inline void set_entries_count(size_t value) {
	g_CacheEntriesVec.count = value;
}

static inline void fill_buckets_per_byte(int byteValue) {
	memset(g_CacheBuckets, byteValue, sizeof(g_CacheBuckets));
}

static inline bool entrie_exist_at(size_t index) {
	return g_CacheBuckets[index] != INVALID_BUCKET_VALUE;
}

static inline void link_entrie_bucket(size_t index, unsigned value) {
	g_CacheBuckets[index] = value;
}

static inline CacheEntry* get_entrie_at(size_t index) {
	return &g_CacheEntriesVec.data[g_CacheBuckets[index]];
}