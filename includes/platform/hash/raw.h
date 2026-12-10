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
static inline size_t sizeof_Hash(size_t count, size_t elemSize) {
	return sizeof(HashTable) + count * (elemSize + sizeof(unsigned));
}
static inline unsigned* hash_buckets(HashTable* t) {
	return (unsigned*)((char*)(t+1) + t->capacity * t->elemSize);
}
static inline void* hash_entrie_at(void* array, size_t idx) {
	HashTable* table = (HashTable*)array - 1;
	unsigned* buckets = hash_buckets(table);
	return (char*)array + buckets[idx] * table->elemSize;
}
static inline bool hash_is_full(void* array) {
	HashTable* table = (HashTable*)array - 1;
	return table->count >= table->capacity;
}
static inline size_t hash_count(void* hashArray) {
    HashTable* table = (HashTable*)hashArray - 1;
    return table->count;
}

void* hash_alloc(size_t count, size_t sizeElement) {
	if (count < 8) count = 8;

	struct HashTable* table = (HashTable*)malloc(sizeof_Hash(count, sizeElement));
	if (!table) return NULL;

	table->capacity = count;
	table->count = 0;
	table->elemSize = sizeElement;
	void* map = (table + 1);

	memset(hash_buckets(table), 0xff, count * sizeof(unsigned));

	return map;
}

void* hash_put(void* hashArray, void* elemData) {
    HashTable* table = (HashTable*)hashArray - 1;

    // 1. Redimensionner à 75% de charge (évite de bloquer le linear probing)
    if (table->count * 4 >= table->capacity * 3) {
        size_t newCapacity = table->capacity * 2;
        HashTable* tmp = (HashTable*)realloc(table, sizeof_Hash(newCapacity, table->elemSize));
        if (!tmp) return hashArray;

        table = tmp;
        table->capacity = newCapacity;
        hashArray = (void*)(table + 1);

        // 2. Réinitialiser tous les buckets à -1 (0xFFFFFFFF)
        unsigned* buckets = hash_buckets(table);
        memset(buckets, -1, table->capacity * sizeof(unsigned));

        // 3. Réinsérer depuis le tableau dense (de 0 à count - 1)
        for (size_t i = 0; i < table->count; i++) {
            void* elem = (char*)hashArray + i * table->elemSize;
            uint64_t key;
            memcpy(&key, elem, sizeof(uint64_t)); // Attention: suppose elemSize >= 8

            size_t idx = key & (table->capacity - 1);
            while (buckets[idx] != (unsigned)-1) {
                idx = (idx + 1) & (table->capacity - 1);
            }
            buckets[idx] = (unsigned)i;
        }
    }

    // 4. Chercher une place libre (ou vérifier si l'élément existe déjà)
    uint64_t newKey;
    memcpy(&newKey, elemData, sizeof(uint64_t));

    unsigned* buckets = hash_buckets(table);
    size_t idx = newKey & (table->capacity - 1);

    while (buckets[idx] != (unsigned)-1) {
        // Optionnel : vérifier ici si l'élément existe déjà pour le mettre à jour
        idx = (idx + 1) & (table->capacity - 1);
    }

    // 5. Copier l'élément et enregistrer son index
    char* dest = (char*)hashArray + table->count * table->elemSize;
    memcpy(dest, elemData, table->elemSize);

    buckets[idx] = (unsigned)table->count;
    table->count++;

    return hashArray;
}

void* hash_get(void* hashArray, uint64_t hash) {
    if (!hashArray) return NULL;

    HashTable* table = (HashTable*)hashArray - 1;
    size_t idx = hash & (table->capacity - 1);
    size_t iStart = idx;
    unsigned* buckets = hash_buckets(table);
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

void hash_clear(void* hashArray) {
    if (!hashArray) return;
    HashTable* table = (HashTable*)hashArray - 1;
    table->count = 0;
    memset(hash_buckets(table), 0xff, table->capacity * sizeof(unsigned));
}