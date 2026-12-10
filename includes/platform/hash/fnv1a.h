#pragma once
#include <stdint.h>

static inline uint64_t fnv1a_str(const wchar_t* str) {
    uint64_t hash = 0xcbf29ce484222325ULL;
    const uint64_t prime = 0x100000001b3ULL;

    for (size_t i = 0; str[i] != L'\0'; ++i)
    {
        // two bytes (UNICODE)
        uint8_t byte1 = (uint8_t)(str[i] & 0xFF);
        hash ^= byte1;
        hash *= prime;

        uint8_t byte2 = (uint8_t)((str[i] >> 8) & 0xFF);
        hash ^= byte2;
        hash *= prime;
    }

    return hash;
}