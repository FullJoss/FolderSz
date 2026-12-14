#pragma once
#include <stdint.h>
#include <stdlib.h>
#include "hash/fnv1a.h"
#include <memory.h>

typedef struct HashTable HashTable;

struct HashTable {
	size_t capacity;
	size_t count;
	size_t elemSize;
};

#ifdef __cplusplus
extern "C" {
#endif

static inline size_t tableSize(size_t count, size_t elemSize);
static inline void* hashEntries(HashTable* t);
static inline unsigned* hashBuckets(HashTable* t);
static inline void* hashAtBucketIdx(void* array, size_t idx);
static inline uint64_t hashGetHash64(void* addrElem);
static inline HashTable* hashRehashing(HashTable* table);

static void* hash_alloc(size_t count, size_t sizeElement) {
	if (count < 8) count = 8;

	HashTable* table = (HashTable*)malloc(tableSize(count, sizeElement));
	if (!table) return NULL;

	table->capacity = count;
	table->count = 0;
	table->elemSize = sizeElement;
	void* map = (table + 1);

	memset(hashBuckets(table), 0xff, count * sizeof(unsigned));

	return map;
}

static void* hash_put(void* hashArray, void* elemData) {
    HashTable* table = (HashTable*)hashArray - 1;

    if (table->count * 4 >= table->capacity * 3) {
        HashTable* newTable = hashRehashing(table);
        if (!newTable) return hashArray;
        table = newTable;
        hashArray = hashEntries(newTable);
    }

    uint64_t hash = hashGetHash64(elemData);
    unsigned* buckets = hashBuckets(table);

    size_t idx = hash & (table->capacity - 1);

    while (buckets[idx] != (unsigned)-1) {
        idx = (idx + 1) & (table->capacity - 1);
    }

    char* dest = (char*)hashArray + table->count * table->elemSize;
    memcpy(dest, elemData, table->elemSize);

    buckets[idx] = (unsigned)table->count;
    table->count++;

    return hashArray;
}

static void* hash_get(void* hashArray, uint64_t hash) {
    if (!hashArray) return NULL;

    HashTable* table = (HashTable*)hashArray - 1;
    size_t idx = hash & (table->capacity - 1);
    size_t iStart = idx;
    unsigned* buckets = hashBuckets(table);
    uint64_t hashCache;

    while (buckets[idx] != (unsigned)(-1)) {
        void* src = (char*)hashArray + buckets[idx] * table->elemSize;
        memcpy(&hashCache, src, sizeof(uint64_t));

        if (hashCache == hash) {
            return src;
        }

        idx = (idx + 1u) & (table->capacity - 1);
        if (iStart == idx) {
            break;
        }
    }

    return NULL;
}

static void hash_clear(void* hashArray) {
    if (!hashArray) return;
    HashTable* table = (HashTable*)hashArray - 1;
    table->count = 0;
    memset(hashBuckets(table), 0xff, table->capacity * sizeof(unsigned));
}

static bool hash_is_full(void* array) {
    HashTable* table = (HashTable*)array - 1;
    return table->count >= table->capacity;
}

static size_t hash_count(void* hashArray) {
    HashTable* table = (HashTable*)hashArray - 1;
    return table->count;
}




static inline size_t tableSize(size_t count, size_t elemSize) {
    return sizeof(HashTable) + count * (elemSize + sizeof(unsigned));
}
static inline void* hashEntries(HashTable* t) {
    return (t + 1);
}
static inline unsigned* hashBuckets(HashTable* t) {
    char* map = (char*)hashEntries(t);
    return (unsigned*)(map + t->capacity * t->elemSize);
}
static inline void* hashAtBucketIdx(void* array, size_t idx) {
    HashTable* table = (HashTable*)array - 1;
    unsigned* buckets = hashBuckets(table);
    return (char*)array + buckets[idx] * table->elemSize;
}

static inline uint64_t hashGetHash64(void* addrElem) {
    uint64_t hash;
    memcpy(&hash, addrElem, sizeof(uint64_t));
    return hash;
}

static inline HashTable* hashRehashing(HashTable* table) {
    size_t newCapacity = table->capacity * 2;
    HashTable* tmp = (HashTable*)realloc(table, tableSize(newCapacity, table->elemSize));
    if (!tmp) return NULL;

    table = tmp;
    table->capacity = newCapacity;

    void*     entries = hashEntries(table);
    unsigned* buckets = hashBuckets(table);

    memset(buckets, -1, table->capacity * sizeof(unsigned));

    for (size_t i = 0; i < table->count; i++) {
        void* elem = (char*)entries + i * table->elemSize;
        uint64_t hash = hashGetHash64(elem);

        size_t idx = hash & (table->capacity - 1);
        while (buckets[idx] != (unsigned)-1) {
            idx = (idx + 1) & (table->capacity - 1);
        }
        buckets[idx] = (unsigned)i;
    }

    return table;
}

#ifdef __cplusplus
}
#endif