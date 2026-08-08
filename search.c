#include <stdio.h>
#include <string.h>

#include "search.h"

void searchFile(FileNode *head)
{
    char fileName[260];

    printf("\nEnter file name to search: ");
    scanf("%259s", fileName);

    FileNode *temp = head;
    int found = 0;

    while (temp != NULL)
    {
        if (_stricmp(temp->name, fileName) == 0)
        {
            printf("\n=========================================\n");
            printf("            SEARCH RESULT\n");
            printf("=========================================\n");
            printf("File Name : %s\n", temp->name);
            printf("Category  : %s\n", temp->category);
            printf("Size      : %lld Bytes\n", temp->size);
            printf("Path      : %s\n", temp->path);
            printf("=========================================\n");
            found = 1;
            break;
        }

        temp = temp->next;
    }

    if (!found)
    {
        printf("\nFile not found.\n");
    }
}