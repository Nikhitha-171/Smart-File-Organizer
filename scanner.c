#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "scanner.h"
#include "linkedlist.h"

/* ==========================
   GET FILE CATEGORY
   ========================== */

void getCategory(const char *fileName, char *category)
{
    const char *ext = strrchr(fileName, '.');

    if (ext == NULL)
    {
        strcpy(category, "Others");
        return;
    }

    if (_stricmp(ext, ".jpg") == 0 ||
        _stricmp(ext, ".jpeg") == 0 ||
        _stricmp(ext, ".png") == 0 ||
        _stricmp(ext, ".gif") == 0 ||
        _stricmp(ext, ".bmp") == 0 ||
        _stricmp(ext, ".webp") == 0)
    {
        strcpy(category, "Images");
    }

    else if (_stricmp(ext, ".pdf") == 0 ||
             _stricmp(ext, ".doc") == 0 ||
             _stricmp(ext, ".docx") == 0 ||
             _stricmp(ext, ".txt") == 0)
    {
        strcpy(category, "Documents");
    }

    else if (_stricmp(ext, ".xls") == 0 ||
             _stricmp(ext, ".xlsx") == 0 ||
             _stricmp(ext, ".csv") == 0)
    {
        strcpy(category, "Spreadsheets");
    }

    else if (_stricmp(ext, ".ppt") == 0 ||
             _stricmp(ext, ".pptx") == 0)
    {
        strcpy(category, "Presentations");
    }

    else if (_stricmp(ext, ".mp3") == 0 ||
             _stricmp(ext, ".wav") == 0 ||
             _stricmp(ext, ".aac") == 0)
    {
        strcpy(category, "Audio");
    }

    else if (_stricmp(ext, ".mp4") == 0 ||
             _stricmp(ext, ".avi") == 0 ||
             _stricmp(ext, ".mkv") == 0)
    {
        strcpy(category, "Videos");
    }

    else if (_stricmp(ext, ".zip") == 0 ||
             _stricmp(ext, ".rar") == 0 ||
             _stricmp(ext, ".7z") == 0)
    {
        strcpy(category, "Archives");
    }

    else if (_stricmp(ext, ".c") == 0 ||
             _stricmp(ext, ".cpp") == 0 ||
             _stricmp(ext, ".h") == 0 ||
             _stricmp(ext, ".py") == 0 ||
             _stricmp(ext, ".java") == 0 ||
             _stricmp(ext, ".js") == 0)
    {
        strcpy(category, "Source Code");
    }

    else if (_stricmp(ext, ".exe") == 0 ||
             _stricmp(ext, ".msi") == 0 ||
             _stricmp(ext, ".bat") == 0)
    {
        strcpy(category, "Programs");
    }

    else
    {
        strcpy(category, "Others");
    }
}

/* ==========================
   GET FILE SIZE
   ========================== */

long long getFileSize(WIN32_FIND_DATAA *data)
{
    LARGE_INTEGER size;

    size.HighPart = data->nFileSizeHigh;
    size.LowPart = data->nFileSizeLow;

    return size.QuadPart;
}

/* ==========================
   SCAN DIRECTORY
   ========================== */

void scanDirectory(const char *folderPath, FileNode **head)
{
    char searchPath[MAX_PATH];

    snprintf(searchPath, MAX_PATH, "%s\\*", folderPath);

    WIN32_FIND_DATAA data;

    HANDLE hFind = FindFirstFileA(searchPath, &data);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        printf("Cannot open folder: %s\n", folderPath);
        return;
    }

    do
    {
        if (strcmp(data.cFileName, ".") == 0 ||
            strcmp(data.cFileName, "..") == 0)
        {
            continue;
        }

        char fullPath[MAX_PATH];

        snprintf(
            fullPath,
            MAX_PATH,
            "%s\\%s",
            folderPath,
            data.cFileName
        );

        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            scanDirectory(fullPath, head);
        }
        else
        {
            char category[30];

            getCategory(data.cFileName, category);

            insertFile(
                head,
                data.cFileName,
                fullPath,
                category,
                getFileSize(&data)
            );
        }

    } while (FindNextFileA(hFind, &data));

    FindClose(hFind);
}