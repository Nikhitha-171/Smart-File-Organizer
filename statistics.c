#include <stdio.h>
#include <string.h>

#include "statistics.h"

void calculateStatistics(
    FileNode *head,
    FileStatistics *stats
)
{
    /* Reset all values */

    memset(stats, 0, sizeof(FileStatistics));

    FileNode *temp = head;

    while (temp != NULL)
    {
        stats->total++;

        stats->totalSize += temp->size;

        if (strcmp(temp->category, "Images") == 0)
            stats->images++;

        else if (strcmp(temp->category, "Documents") == 0)
            stats->documents++;

        else if (strcmp(temp->category, "Spreadsheets") == 0)
            stats->spreadsheets++;

        else if (strcmp(temp->category, "Presentations") == 0)
            stats->presentations++;

        else if (strcmp(temp->category, "Audio") == 0)
            stats->audio++;

        else if (strcmp(temp->category, "Videos") == 0)
            stats->videos++;

        else if (strcmp(temp->category, "Archives") == 0)
            stats->archives++;

        else if (strcmp(temp->category, "Source Code") == 0)
            stats->sourceCode++;

        else if (strcmp(temp->category, "Programs") == 0)
            stats->programs++;

        else
            stats->others++;

        temp = temp->next;
    }
}


/* Terminal statistics */

void showStatistics(FileNode *head)
{
    FileStatistics stats;

    calculateStatistics(head, &stats);

    printf("\n=========================================\n");
    printf("           FILE STATISTICS\n");
    printf("=========================================\n");

    printf("Total Files      : %d\n", stats.total);
    printf("Images           : %d\n", stats.images);
    printf("Documents        : %d\n", stats.documents);
    printf("Spreadsheets     : %d\n", stats.spreadsheets);
    printf("Presentations    : %d\n", stats.presentations);
    printf("Audio            : %d\n", stats.audio);
    printf("Videos           : %d\n", stats.videos);
    printf("Archives         : %d\n", stats.archives);
    printf("Source Code      : %d\n", stats.sourceCode);
    printf("Programs         : %d\n", stats.programs);
    printf("Others           : %d\n", stats.others);

    printf("-----------------------------------------\n");

    printf(
        "Total Size       : %.2f MB\n",
        (double)stats.totalSize / (1024.0 * 1024.0)
    );

    printf("=========================================\n");
}