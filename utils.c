#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "utils.h"
#include "globals.h"
#include <windows.h>

void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void resetColor()
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}
void clearScreen()
{
    system("cls");
}

void pauseScreen()
{
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void printHeader()
{
    setColor(11);   // Cyan

    printf("==============================================================\n");
    printf("                 SMART FILE ORGANIZER\n");
    printf("               Data Structures Project in C\n");
    printf(" Algorithms : Linked List | Linear Search | Merge Sort\n");
    printf("==============================================================\n\n");

    resetColor();
}

void showMenu()
{
    printHeader();

    printf("Current Folder:\n");

    if(strlen(selectedFolder)==0)
        printf("Not Selected\n");
    else
        printf("%s\n", selectedFolder);

    printf("\n==============================================================\n");
    printf("                      MAIN MENU\n");
    printf("==============================================================\n\n");

    printf("[1]  Select Folder\n");
    printf("[2]  Scan Folder\n");
    printf("[3]  Display Files\n");
    printf("[4]  Search File\n");
    printf("[5]  File Statistics\n");
    printf("[6]  Sort Files (Merge Sort)\n");
    printf("[7]  Organize Files\n");
    printf("[8]  Generate Report\n");
    printf("[9]  About\n");
    printf("[0]  Exit\n");

    printf("\n==============================================================\n");

    printf("Enter Choice : ");
}