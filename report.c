#include <stdio.h>
#include <string.h>

#include "report.h"
#include "globals.h"

void generateReport(FileNode *head)
{
    FILE *fp;

    fp = fopen("report.txt", "w");

    if (fp == NULL)
    {
        printf("Error creating report.\n");
        return;
    }

    int total = 0;
    int images = 0;
    int documents = 0;
    int spreadsheets = 0;
    int presentations = 0;
    int audio = 0;
    int videos = 0;
    int archives = 0;
    int sourceCode = 0;
    int programs = 0;
    int others = 0;

    long long totalSize = 0;

    FileNode *temp = head;

    while (temp != NULL)
    {
        total++;
        totalSize += temp->size;

        if (strcmp(temp->category, "Images") == 0)
            images++;

        else if (strcmp(temp->category, "Documents") == 0)
            documents++;

        else if (strcmp(temp->category, "Spreadsheets") == 0)
            spreadsheets++;

        else if (strcmp(temp->category, "Presentations") == 0)
            presentations++;

        else if (strcmp(temp->category, "Audio") == 0)
            audio++;

        else if (strcmp(temp->category, "Videos") == 0)
            videos++;

        else if (strcmp(temp->category, "Archives") == 0)
            archives++;

        else if (strcmp(temp->category, "Source Code") == 0)
            sourceCode++;

        else if (strcmp(temp->category, "Programs") == 0)
            programs++;

        else
            others++;

        temp = temp->next;
    }

    /* =====================================================
       REPORT HEADER
       ===================================================== */

    fprintf(fp,
        "=========================================\n");

    fprintf(fp,
        "      SMART FILE ORGANIZER REPORT\n");

    fprintf(fp,
        "=========================================\n\n");


    /* =====================================================
       FOLDER
       ===================================================== */

    fprintf(fp,
        "Folder:\n%s\n\n",
        selectedFolder);


    /* =====================================================
       FILE STATISTICS
       ===================================================== */

    fprintf(fp,
        "FILE STATISTICS\n");

    fprintf(fp,
        "-----------------------------------------\n");

    fprintf(fp,
        "Total Files      : %d\n",
        total);

    fprintf(fp,
        "Images           : %d\n",
        images);

    fprintf(fp,
        "Documents        : %d\n",
        documents);

    fprintf(fp,
        "Spreadsheets     : %d\n",
        spreadsheets);

    fprintf(fp,
        "Presentations    : %d\n",
        presentations);

    fprintf(fp,
        "Audio            : %d\n",
        audio);

    fprintf(fp,
        "Videos           : %d\n",
        videos);

    fprintf(fp,
        "Archives         : %d\n",
        archives);

    fprintf(fp,
        "Source Code      : %d\n",
        sourceCode);

    fprintf(fp,
        "Programs         : %d\n",
        programs);

    fprintf(fp,
        "Others           : %d\n",
        others);


    /* =====================================================
       TOTAL SIZE
       ===================================================== */

    fprintf(fp,
        "\nTotal Size       : %.2f MB\n",
        (double)totalSize /
        (1024.0 * 1024.0));


    fprintf(fp,
        "=========================================\n\n");


    /* =====================================================
       FILE DETAILS
       ===================================================== */

    fprintf(fp,
        "FILE DETAILS\n");

    fprintf(fp,
        "=========================================\n\n");

    temp = head;

    while (temp != NULL)
    {
        double size = (double)temp->size;

        char unit[10];

        if (size < 1024)
        {
            strcpy(unit, "B");
        }
        else if (size < 1024 * 1024)
        {
            size /= 1024.0;
            strcpy(unit, "KB");
        }
        else if (size < 1024 * 1024 * 1024)
        {
            size /= (1024.0 * 1024.0);
            strcpy(unit, "MB");
        }
        else
        {
            size /= (1024.0 * 1024.0 * 1024.0);
            strcpy(unit, "GB");
        }

        fprintf(fp,
            "Name     : %s\n",
            temp->name);

        fprintf(fp,
            "Category : %s\n",
            temp->category);

        fprintf(fp,
            "Size     : %.2f %s\n",
            size,
            unit);

        fprintf(fp,
            "Path     : %s\n\n",
            temp->path);

        temp = temp->next;
    }


    /* =====================================================
       CLOSE REPORT
       ===================================================== */

    fclose(fp);

    printf("\nReport generated successfully.\n");
    printf("Saved as report.txt\n");
}