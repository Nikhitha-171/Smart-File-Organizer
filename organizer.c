#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "organizer.h"


/* =========================================================
   ORGANIZATION RESULT STORAGE
   ========================================================= */

static OrganizeResult organizeResults[MAX_ORGANIZE_RESULTS];

static int organizeResultCount = 0;


/* =========================================================
   CLEAR RESULTS
   ========================================================= */

void clearOrganizeResults(void)
{
    organizeResultCount = 0;

    memset(
        organizeResults,
        0,
        sizeof(organizeResults)
    );
}


/* =========================================================
   GET RESULT COUNT
   ========================================================= */

int getOrganizeResultCount(void)
{
    return organizeResultCount;
}


/* =========================================================
   GET RESULTS
   ========================================================= */

OrganizeResult *getOrganizeResults(void)
{
    return organizeResults;
}


/* =========================================================
   ADD RESULT
   ========================================================= */

static void addOrganizeResult(
    const char *fileName,
    const char *category,
    int success
)
{
    if (organizeResultCount >= MAX_ORGANIZE_RESULTS)
        return;

    strcpy(
        organizeResults[organizeResultCount].fileName,
        fileName
    );

    strcpy(
        organizeResults[organizeResultCount].category,
        category
    );

    organizeResults[organizeResultCount].success =
        success;

    organizeResultCount++;
}


/* =========================================================
   ORGANIZE FILES
   ========================================================= */

void organizeFiles(
    FileNode *head,
    const char *selectedFolder
)
{
    /*
        Clear previous GUI results.
    */

    clearOrganizeResults();


    if (head == NULL)
    {
        printf("\nNo files to organize.\n");
        return;
    }


    if (
        selectedFolder == NULL ||
        strlen(selectedFolder) == 0
    )
    {
        printf("\nNo folder selected.\n");
        return;
    }


    FileNode *temp = head;


    /*
        Process every file.
    */

    while (temp != NULL)
    {
        char destinationFolder[MAX_PATH];

        char destinationPath[MAX_PATH];


        /*
            Create:

            SelectedFolder\Category
        */

        snprintf(
            destinationFolder,
            sizeof(destinationFolder),
            "%s\\%s",
            selectedFolder,
            temp->category
        );


        /*
            Create category folder.
        */

        CreateDirectory(
            destinationFolder,
            NULL
        );


        /*
            Create:

            Category\FileName
        */

        snprintf(
            destinationPath,
            sizeof(destinationPath),
            "%s\\%s",
            destinationFolder,
            temp->name
        );


        /*
            Move file.
        */

        if (
            MoveFile(
                temp->path,
                destinationPath
            )
        )
        {
            printf(
                "Moved: %s -> %s\n",
                temp->name,
                temp->category
            );


            /*
                Update linked-list path.
            */

            strcpy(
                temp->path,
                destinationPath
            );


            /*
                Save successful result
                for GUI.
            */

            addOrganizeResult(
                temp->name,
                temp->category,
                1
            );
        }
        else
        {
            printf(
                "Could not move %s\n",
                temp->name
            );


            /*
                Save failed result
                for GUI.
            */

            addOrganizeResult(
                temp->name,
                temp->category,
                0
            );
        }


        temp = temp->next;
    }


    printf(
        "\nOrganization Completed Successfully!\n"
    );
}