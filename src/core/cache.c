/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */

#include "cache.h"
#include "cache/priv.h"
#include "dialog.h"
#include "hash/fnv1a.h"
#include <wchar.h>


static wchar_t g_PathBuffer[32768];

static inline AddJokerPathForWin32(size_t lenPath);
static inline RemoveJokerPathForWin32(size_t lenPath);
static uint64_t get_size_by_path(size_t lenPath, uint32_t lastModif);
static uint32_t filetime_to_unix_sec32(FILETIME ft);

ULONGLONG SearchFolderSize(const wchar_t *dossierPath, FILETIME lastModif)
{
    size_t length = wcslen(dossierPath);
    swprintf_s(g_PathBuffer, length + 1, L"%s", dossierPath);
    return get_size_by_path(length, filetime_to_unix_sec32(lastModif));
}

static uint64_t get_size_by_path(size_t lenPath, uint32_t lastModif)
{
    uint64_t totalSize = 0;

    uint64_t hashPath = fnv1a_str(g_PathBuffer);

    CacheStatus sresult = cache_find_size(hashPath, lastModif, &totalSize);

    if ((sresult == CACHE_STATUS_ERROR) || (sresult == CACHE_STATUS_UPDATE))
        return totalSize;

    else
    {
        AddJokerPathForWin32(lenPath);

        WIN32_FIND_DATAW *pFindData = (WIN32_FIND_DATAW *)malloc(sizeof(WIN32_FIND_DATAW));
        if (pFindData == NULL)
        {
            free(pFindData);
            return 0;
        }

        HANDLE hFind = FindFirstFileExW(g_PathBuffer, FindExInfoBasic, pFindData, FindExSearchNameMatch, NULL, FIND_FIRST_EX_LARGE_FETCH);

        RemoveJokerPathForWin32(lenPath);

        if (hFind == INVALID_HANDLE_VALUE)
        {
            free(pFindData);
            return 0;
        }

        do
        {
            if (wcscmp(pFindData->cFileName, L".") == 0 ||
                wcscmp(pFindData->cFileName, L"..") == 0 ||
                pFindData->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                continue;

            size_t ancienneLongueur = lenPath;

            int writeCount = swprintf_s(g_PathBuffer + lenPath, 32768 - lenPath, L"\\%s", pFindData->cFileName);

            if (writeCount != -1)
            {
                if (pFindData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                {
                    uint32_t time_unix = filetime_to_unix_sec32(pFindData->ftLastWriteTime);
                    totalSize += get_size_by_path(lenPath + writeCount, time_unix);
                }
                else
                {
                    uint64_t tailleFichier = ((uint64_t)pFindData->nFileSizeHigh << 32) | pFindData->nFileSizeLow;
                    totalSize += tailleFichier;
                }

                g_PathBuffer[ancienneLongueur] = L'\0';
            }

        } while (FindNextFileW(hFind, pFindData));

        FindClose(hFind);
        free(pFindData);

        cache_update(hashPath, totalSize, lastModif);
    }

    return totalSize;
}

static inline AddJokerPathForWin32(size_t lenPath) {
    g_PathBuffer[lenPath] = L'\\';
    g_PathBuffer[lenPath + 1] = L'*';
    g_PathBuffer[lenPath + 2] = L'\0';
}

static inline RemoveJokerPathForWin32(size_t lenPath) {
    g_PathBuffer[lenPath] = L'\0';
}

static uint32_t filetime_to_unix_sec32(FILETIME ft) {
    const uint64_t EPOCH_DIFF = 116444736000000000ULL;
    const uint64_t TICKS_PER_SEC = 10000000ULL;

    uint64_t win_time = ((uint64_t)ft.dwHighDateTime << 32) | (uint64_t)ft.dwLowDateTime;

    if (win_time < EPOCH_DIFF) {
        return 0;
    }

    uint64_t unix_sec = (win_time - EPOCH_DIFF) / TICKS_PER_SEC;

    if (unix_sec > UINT32_MAX) {
        return UINT32_MAX;
    }

    return (uint32_t)unix_sec;
}
