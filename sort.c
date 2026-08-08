#include <stdio.h>
#include <string.h>

#include "sort.h"
FileNode* getMiddle(FileNode *head)
{
    if(head == NULL)
        return head;

    FileNode *slow = head;
    FileNode *fast = head->next;

    while(fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}
FileNode* merge(FileNode *left, FileNode *right)
{
    if(left == NULL)
        return right;

    if(right == NULL)
        return left;

    FileNode *result = NULL;

    if(_stricmp(left->name, right->name) <= 0)
    {
        result = left;
        result->next = merge(left->next, right);
    }
    else
    {
        result = right;
        result->next = merge(left, right->next);
    }

    return result;
}
void mergeSort(FileNode **headRef)
{
    FileNode *head = *headRef;

    if(head == NULL || head->next == NULL)
        return;

    FileNode *middle = getMiddle(head);

    FileNode *next = middle->next;

    middle->next = NULL;

    mergeSort(&head);

    mergeSort(&next);

    *headRef = merge(head, next);
}
void sortFiles(FileNode **head)
{
    if(*head == NULL)
    {
        printf("\nNo files to sort.\n");
        return;
    }

    mergeSort(head);

    printf("\nFiles sorted successfully (A-Z).\n");
}
