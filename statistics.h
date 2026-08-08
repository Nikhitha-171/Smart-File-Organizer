#ifndef STATISTICS_H
#define STATISTICS_H

#include "linkedlist.h"

typedef struct
{
    int total;
    int images;
    int documents;
    int spreadsheets;
    int presentations;
    int audio;
    int videos;
    int archives;
    int sourceCode;
    int programs;
    int others;

    long long totalSize;

} FileStatistics;

void showStatistics(FileNode *head);

void calculateStatistics(
    FileNode *head,
    FileStatistics *stats
);

#endif