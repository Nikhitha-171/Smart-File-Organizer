#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "linkedlist.h"

FileNode* createNode(
    const char *name,
    const char *path,
    const char *category,
    long long size
)
{
    FileNode *newNode =
        (FileNode*)malloc(sizeof(FileNode));

    if(newNode==NULL)
        return NULL;

    strcpy(newNode->name,name);
    strcpy(newNode->path,path);
    strcpy(newNode->category,category);

    newNode->size=size;
    newNode->next=NULL;

    return newNode;
}

void insertFile(
    FileNode **head,
    const char *name,
    const char *path,
    const char *category,
    long long size
)
{
    FileNode *newNode=
        createNode(
            name,
            path,
            category,
            size
        );

    if(newNode==NULL)
        return;

    if(*head==NULL)
    {
        *head=newNode;
        return;
    }

    FileNode *temp=*head;

    while(temp->next!=NULL)
        temp=temp->next;

    temp->next=newNode;
}

void displayFiles(FileNode *head)
{
    if (head == NULL)
    {
        printf("\nNo files found. Please scan a folder first.\n");
        return;
    }

    FileNode *temp = head;
    int count = 1;

    printf("\n====================================================================================================\n");
    printf("%-5s %-35s %-20s %-15s\n", "No.", "File Name", "Category", "Size");
    printf("====================================================================================================\n");

    while (temp != NULL)
    {
        double size = temp->size;
        char unit[5] = "B";

        if (size >= 1024)
        {
            size /= 1024;
            strcpy(unit, "KB");
        }

        if (size >= 1024)
        {
            size /= 1024;
            strcpy(unit, "MB");
        }

        printf("%-5d %-35s %-20s %8.2f %-3s\n",
               count,
               temp->name,
               temp->category,
               size,
               unit);

        temp = temp->next;
        count++;
    }

    printf("====================================================================================================\n");
    printf("Total Files : %d\n", count - 1);
    printf("====================================================================================================\n");
}
void freeList(FileNode *head)
{
    FileNode *temp;

    while(head!=NULL)
    {
        temp=head;
        head=head->next;
        free(temp);
    }
}