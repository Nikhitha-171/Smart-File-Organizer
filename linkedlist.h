#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#ifndef MAX_PATH
#define MAX_PATH 260
#endif

typedef struct FileNode
{
    char name[MAX_PATH];
    char path[MAX_PATH];
    char category[30];
    long long size;

    struct FileNode *next;

} FileNode;


/* Function declarations */

void insertFile(
    FileNode **head,
    const char *name,
    const char *path,
    const char *category,
    long long size
);

void displayFiles(FileNode *head);

void freeList(FileNode *head);

#endif