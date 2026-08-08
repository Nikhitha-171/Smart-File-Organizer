#ifndef ORGANIZER_H
#define ORGANIZER_H

#include "linkedlist.h"

#define MAX_ORGANIZE_RESULTS 500

typedef struct
{
    char fileName[260];
    char category[50];
    int success;
} OrganizeResult;


/*
    Organize files into category folders.

    Example:

    test_folder
        ├── Images
        ├── Documents
        ├── Spreadsheets
        └── Audio
*/
void organizeFiles(
    FileNode *head,
    const char *selectedFolder
);


/*
    Get organization results for GUI display.
*/
int getOrganizeResultCount(void);

OrganizeResult *getOrganizeResults(void);


/*
    Clear previous organization results.
*/
void clearOrganizeResults(void);

#endif