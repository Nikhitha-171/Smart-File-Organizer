#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "linkedlist.h"
#include "statistics.h"
#include "sort.h"
#include "organizer.h"
#include "report.h"

/*
    =========================================================
                 SMART FILE ORGANIZER
                    RAYLIB GUI
    =========================================================

    Features:
        1. Browse Folder
        2. Scan
        3. Display Files
        4. Search
        5. Statistics
        6. Sort A-Z
        7. Organize
        8. Report

    GUI pages:
        HOME
        FILES
        STATISTICS
        SEARCH
        ORGANIZE

    Important:
        windows.h is NOT included here.
        Folder selection is done using PowerShell.
*/

#define MAX_PATH 260
#define MAX_ORGANIZE_LOG 500
#define MAX_LOG_TEXT 300

/* =========================================================
   EXTERNAL FUNCTIONS
   ========================================================= */

extern void scanDirectory(
    const char *folderPath,
    FileNode **head
);


/* =========================================================
   GLOBAL DATA
   ========================================================= */

static char selectedFolder[MAX_PATH] = "";

static FileNode *fileList = NULL;

static int scanned = 0;

static char statusMessage[256] =
    "Select a folder to begin.";


/* =========================================================
   SEARCH
   ========================================================= */

static char searchInput[260] = "";

static char searchResult[500] = "";


/* =========================================================
   GUI PAGES
   ========================================================= */

typedef enum
{
    PAGE_HOME,
    PAGE_FILES,
    PAGE_STATISTICS,
    PAGE_SEARCH,
    PAGE_ORGANIZE
} Page;

static Page currentPage = PAGE_HOME;


/* =========================================================
   FILE LIST SCROLL
   ========================================================= */

static float fileScroll = 0;


/* =========================================================
   STATISTICS
   ========================================================= */

static FileStatistics guiStats;


/* =========================================================
   ORGANIZE LOG
   ========================================================= */

typedef struct
{
    char fileName[MAX_PATH];
    char category[50];

} OrganizeLog;

static OrganizeLog organizeLog[MAX_ORGANIZE_LOG];

static int organizeLogCount = 0;

static float organizeScroll = 0;


/* =========================================================
   SELECT FOLDER
   ========================================================= */

int selectFolder(
    char *folderPath,
    int maxLength
)
{
    const char *tempFile =
        "selected_folder.txt";

    const char *command =
        "powershell -NoProfile -Command "
        "\"Add-Type -AssemblyName System.Windows.Forms; "
        "$f=New-Object System.Windows.Forms.FolderBrowserDialog; "
        "$f.Description='Select Folder for Smart File Organizer'; "
        "if($f.ShowDialog() -eq 'OK'){ "
        "[System.IO.File]::WriteAllText('selected_folder.txt',$f.SelectedPath) "
        "}\"";

    remove(tempFile);

    int result =
        system(command);

    if(result != 0)
        return 0;

    FILE *file =
        fopen(tempFile, "r");

    if(file == NULL)
        return 0;

    if(
        fgets(
            folderPath,
            maxLength,
            file
        ) == NULL
    )
    {
        fclose(file);
        remove(tempFile);
        return 0;
    }

    fclose(file);

    folderPath[
        strcspn(
            folderPath,
            "\r\n"
        )
    ] = '\0';

    remove(tempFile);

    if(strlen(folderPath) == 0)
        return 0;

    return 1;
}


/* =========================================================
   BUTTON
   ========================================================= */

void DrawButton(
    Rectangle button,
    const char *text,
    Color normalColor,
    Color hoverColor
)
{
    Vector2 mouse =
        GetMousePosition();

    int hovered =
        CheckCollisionPointRec(
            mouse,
            button
        );

    Color color =
        hovered
        ? hoverColor
        : normalColor;

    DrawRectangleRounded(
        button,
        0.20f,
        10,
        color
    );

    int fontSize = 20;

    int textWidth =
        MeasureText(
            text,
            fontSize
        );

    DrawText(
        text,
        (int)(
            button.x +
            button.width / 2 -
            textWidth / 2
        ),
        (int)(
            button.y +
            button.height / 2 -
            fontSize / 2
        ),
        fontSize,
        WHITE
    );
}


/* =========================================================
   SIZE FORMATTER
   ========================================================= */

void formatFileSize(
    long long bytes,
    char *output,
    int outputSize
)
{
    double size =
        (double)bytes;

    if(size < 1024)
    {
        snprintf(
            output,
            outputSize,
            "%.0f B",
            size
        );
    }
    else if(
        size <
        1024 * 1024
    )
    {
        snprintf(
            output,
            outputSize,
            "%.2f KB",
            size / 1024.0
        );
    }
    else if(
        size <
        1024LL * 1024LL * 1024LL
    )
    {
        snprintf(
            output,
            outputSize,
            "%.2f MB",
            size /
            (1024.0 * 1024.0)
        );
    }
    else
    {
        snprintf(
            output,
            outputSize,
            "%.2f GB",
            size /
            (1024.0 * 1024.0 * 1024.0)
        );
    }
}


/* =========================================================
   SEARCH
   ========================================================= */

void performSearch(
    FileNode *head,
    const char *query
)
{
    if(head == NULL)
    {
        strcpy(
            searchResult,
            "No files scanned. Please scan a folder first."
        );

        return;
    }

    if(
        query == NULL ||
        strlen(query) == 0
    )
    {
        strcpy(
            searchResult,
            "Please enter a file name."
        );

        return;
    }

    FileNode *temp =
        head;

    while(temp != NULL)
    {
        if(
            _stricmp(
                temp->name,
                query
            ) == 0
        )
        {
            char sizeText[50];

            formatFileSize(
                temp->size,
                sizeText,
                sizeof(sizeText)
            );

            snprintf(
                searchResult,
                sizeof(searchResult),
                "FOUND: %s | %s | %s",
                temp->name,
                temp->category,
                sizeText
            );

            return;
        }

        temp =
            temp->next;
    }

    snprintf(
        searchResult,
        sizeof(searchResult),
        "File not found: %s",
        query
    );
}


/* =========================================================
   CREATE ORGANIZE LOG
   ========================================================= */

void createOrganizeLog()
{
    organizeLogCount = 0;

    FileNode *temp =
        fileList;

    while(
        temp != NULL &&
        organizeLogCount < MAX_ORGANIZE_LOG
    )
    {
        strcpy(
            organizeLog[organizeLogCount].fileName,
            temp->name
        );

        strcpy(
            organizeLog[organizeLogCount].category,
            temp->category
        );

        organizeLogCount++;

        temp =
            temp->next;
    }

    organizeScroll = 0;
}


/* =========================================================
   DRAW FILE LIST
   ========================================================= */

void DrawFileList()
{
    DrawText(
        "FILES",
        60,
        105,
        28,
        (Color){35,55,80,255}
    );

    DrawText(
        "File Name",
        90,
        155,
        18,
        (Color){70,80,95,255}
    );

    DrawText(
        "Category",
        570,
        155,
        18,
        (Color){70,80,95,255}
    );

    DrawText(
        "Size",
        820,
        155,
        18,
        (Color){70,80,95,255}
    );

    DrawLine(
        60,
        185,
        940,
        185,
        (Color){210,215,220,255}
    );

    if(fileList == NULL)
    {
        DrawText(
            "No files found.",
            90,
            220,
            20,
            (Color){120,125,135,255}
        );

        return;
    }

    int totalFiles = 0;

    FileNode *countNode =
        fileList;

    while(countNode != NULL)
    {
        totalFiles++;

        countNode =
            countNode->next;
    }

    Rectangle listArea =
        {60,195,880,405};

    BeginScissorMode(
        60,
        195,
        880,
        405
    );

    FileNode *temp =
        fileList;

    int index = 1;

    float y =
        205 + fileScroll;

    while(temp != NULL)
    {
        if(index % 2 == 0)
        {
            DrawRectangle(
                60,
                (int)y - 4,
                880,
                34,
                (Color){248,249,251,255}
            );
        }

        char number[20];

        snprintf(
            number,
            sizeof(number),
            "%d",
            index
        );

        DrawText(
            number,
            65,
            (int)y,
            17,
            (Color){80,85,95,255}
        );

        DrawText(
            temp->name,
            90,
            (int)y,
            17,
            (Color){40,45,55,255}
        );

        DrawText(
            temp->category,
            570,
            (int)y,
            17,
            (Color){70,90,120,255}
        );

        char sizeText[50];

        formatFileSize(
            temp->size,
            sizeText,
            sizeof(sizeText)
        );

        DrawText(
            sizeText,
            820,
            (int)y,
            17,
            (Color){60,100,75,255}
        );

        y += 38;

        temp =
            temp->next;

        index++;
    }

    EndScissorMode();

    if(totalFiles > 10)
    {
        float contentHeight =
            totalFiles * 38.0f;

        float maxScroll =
            contentHeight - 405.0f;

        if(maxScroll < 0)
            maxScroll = 0;

        DrawRectangleRounded(
            (Rectangle){
                945,
                195,
                8,
                405
            },
            0.5f,
            5,
            (Color){225,228,232,255}
        );

        float handleHeight =
            405.0f *
            (10.0f / totalFiles);

        if(handleHeight < 35)
            handleHeight = 35;

        float handleY = 195;

        if(maxScroll > 0)
        {
            handleY =
                195 +
                (-fileScroll / maxScroll) *
                (405 - handleHeight);
        }

        DrawRectangleRounded(
            (Rectangle){
                945,
                handleY,
                8,
                handleHeight
            },
            0.5f,
            5,
            (Color){100,110,125,255}
        );
    }

    char totalText[100];

    snprintf(
        totalText,
        sizeof(totalText),
        "Total Files: %d",
        totalFiles
    );

    DrawText(
        totalText,
        65,
        620,
        17,
        (Color){90,95,105,255}
    );
}


/* =========================================================
   DRAW STATISTICS
   ========================================================= */

void DrawStatistics()
{
    DrawText(
        "FILE STATISTICS",
        60,
        105,
        28,
        (Color){35,55,80,255}
    );

    DrawRectangleRounded(
        (Rectangle){60,155,260,80},
        0.12f,
        8,
        (Color){238,244,250,255}
    );

    DrawText(
        "TOTAL FILES",
        80,
        170,
        15,
        (Color){90,100,115,255}
    );

    char totalText[50];

    snprintf(
        totalText,
        sizeof(totalText),
        "%d",
        guiStats.total
    );

    DrawText(
        totalText,
        80,
        193,
        28,
        (Color){40,80,130,255}
    );

    DrawRectangleRounded(
        (Rectangle){350,155,260,80},
        0.12f,
        8,
        (Color){240,248,242,255}
    );

    DrawText(
        "TOTAL SIZE",
        370,
        170,
        15,
        (Color){90,100,100,255}
    );

    char sizeText[50];

    double totalMB =
        (double)guiStats.totalSize /
        (1024.0 * 1024.0);

    snprintf(
        sizeText,
        sizeof(sizeText),
        "%.2f MB",
        totalMB
    );

    DrawText(
        sizeText,
        370,
        193,
        28,
        (Color){40,120,75,255}
    );

    DrawText(
        "CATEGORY",
        80,
        275,
        18,
        (Color){70,80,95,255}
    );

    DrawText(
        "COUNT",
        520,
        275,
        18,
        (Color){70,80,95,255}
    );

    DrawLine(
        60,
        300,
        940,
        300,
        (Color){210,215,220,255}
    );

    const char *categories[] =
    {
        "Images",
        "Documents",
        "Spreadsheets",
        "Presentations",
        "Audio",
        "Videos",
        "Archives",
        "Source Code",
        "Programs",
        "Others"
    };

    int counts[] =
    {
        guiStats.images,
        guiStats.documents,
        guiStats.spreadsheets,
        guiStats.presentations,
        guiStats.audio,
        guiStats.videos,
        guiStats.archives,
        guiStats.sourceCode,
        guiStats.programs,
        guiStats.others
    };

    for(int i = 0; i < 10; i++)
    {
        int y =
            315 + i * 31;

        if(i % 2 == 0)
        {
            DrawRectangle(
                60,
                y - 3,
                880,
                28,
                (Color){248,249,251,255}
            );
        }

        DrawText(
            categories[i],
            80,
            y,
            17,
            (Color){45,50,60,255}
        );

        char countText[20];

        snprintf(
            countText,
            sizeof(countText),
            "%d",
            counts[i]
        );

        DrawText(
            countText,
            520,
            y,
            17,
            (Color){50,100,130,255}
        );
    }
}


/* =========================================================
   DRAW SEARCH PAGE
   ========================================================= */

void DrawSearchPage()
{
    DrawText(
        "SEARCH FILE",
        60,
        105,
        28,
        (Color){35,55,80,255}
    );

    DrawText(
        "Enter exact file name:",
        60,
        160,
        18,
        (Color){70,80,95,255}
    );

    /*
        Search box
    */

    DrawRectangleRounded(
        (Rectangle){
            60,
            195,
            700,
            50
        },
        0.08f,
        8,
        WHITE
    );

    DrawRectangleLinesEx(
        (Rectangle){
            60,
            195,
            700,
            50
        },
        2,
        (Color){190,200,215,255}
    );

    /*
        Typed text
    */

    DrawText(
        searchInput,
        80,
        210,
        20,
        (Color){35,40,50,255}
    );

    /*
        BLINKING CURSOR
    */

    int textWidth =
        MeasureText(
            searchInput,
            20
        );

    if(
        ((int)(GetTime() * 2)) % 2 == 0
    )
    {
        DrawRectangle(
            80 + textWidth + 2,
            207,
            2,
            25,
            (Color){35,90,150,255}
        );
    }

    /*
        Search button
    */

    DrawButton(
        (Rectangle){
            780,
            195,
            160,
            50
        },
        "Search",
        (Color){120,90,180,255},
        (Color){95,70,150,255}
    );

    /*
        Result
    */

    DrawText(
        "RESULT",
        60,
        285,
        18,
        (Color){70,80,95,255}
    );

    DrawRectangleRounded(
        (Rectangle){
            60,
            315,
            880,
            90
        },
        0.10f,
        8,
        (Color){240,244,248,255}
    );

    if(strlen(searchResult) == 0)
    {
        DrawText(
            "Search for a file to see the result.",
            80,
            350,
            18,
            (Color){120,125,135,255}
        );
    }
    else
    {
        DrawText(
            searchResult,
            80,
            350,
            18,
            (Color){40,100,70,255}
        );
    }
}


/* =========================================================
   DRAW ORGANIZE PAGE
   ========================================================= */

void DrawOrganizePage()
{
    DrawText(
        "ORGANIZATION COMPLETED",
        60,
        105,
        28,
        (Color){35,55,80,255}
    );

    /*
        Green success card
    */

    DrawRectangleRounded(
        (Rectangle){
            60,
            150,
            880,
            70
        },
        0.10f,
        8,
        (Color){232,248,237,255}
    );

    DrawText(
        "✓ Files have been organized successfully.",
        85,
        173,
        20,
        (Color){30,130,70,255}
    );

    DrawText(
        "Files were moved into folders according to their categories.",
        85,
        198,
        15,
        (Color){70,105,80,255}
    );

    /*
        Table headings
    */

    DrawText(
        "FILE",
        80,
        250,
        18,
        (Color){70,80,95,255}
    );

    DrawText(
        "MOVED TO",
        650,
        250,
        18,
        (Color){70,80,95,255}
    );

    DrawLine(
        60,
        275,
        940,
        275,
        (Color){210,215,220,255}
    );

    if(organizeLogCount == 0)
    {
        DrawText(
            "No organization records available.",
            80,
            310,
            18,
            (Color){120,125,135,255}
        );

        return;
    }

    /*
        Scrollable organization list
    */

    Rectangle listArea =
        {60,290,880,300};

    BeginScissorMode(
        60,
        290,
        880,
        300
    );

    float y =
        300 + organizeScroll;

    for(int i = 0;
        i < organizeLogCount;
        i++)
    {
        /*
            Alternating row
        */

        if(i % 2 == 0)
        {
            DrawRectangle(
                60,
                (int)y - 4,
                880,
                34,
                (Color){248,250,248,255}
            );
        }

        /*
            File name
        */

        DrawText(
            organizeLog[i].fileName,
            80,
            (int)y,
            17,
            (Color){45,50,60,255}
        );

        /*
            Arrow
        */

        DrawText(
            "→",
            590,
            (int)y,
            18,
            (Color){40,140,80,255}
        );

        /*
            Category
        */

        DrawText(
            organizeLog[i].category,
            650,
            (int)y,
            17,
            (Color){30,125,70,255}
        );

        y += 38;
    }

    EndScissorMode();

    /*
        Scroll bar
    */

    if(organizeLogCount > 7)
    {
        float contentHeight =
            organizeLogCount * 38.0f;

        float maxScroll =
            contentHeight - 300.0f;

        if(maxScroll < 0)
            maxScroll = 0;

        DrawRectangleRounded(
            (Rectangle){
                945,
                290,
                8,
                300
            },
            0.5f,
            5,
            (Color){225,228,232,255}
        );

        float handleHeight =
            300.0f *
            (7.0f / organizeLogCount);

        if(handleHeight < 35)
            handleHeight = 35;

        float handleY = 290;

        if(maxScroll > 0)
        {
            handleY =
                290 +
                (-organizeScroll / maxScroll) *
                (300 - handleHeight);
        }

        DrawRectangleRounded(
            (Rectangle){
                945,
                handleY,
                8,
                handleHeight
            },
            0.5f,
            5,
            (Color){60,150,90,255}
        );
    }
}


/* =========================================================
   MAIN
   ========================================================= */

int main(void)
{
    /* =====================================================
       WINDOW
       ===================================================== */

    InitWindow(
        1000,
        720,
        "Smart File Organizer"
    );

    SetTargetFPS(60);


    /* =====================================================
       HOME BUTTONS
       ===================================================== */

    Rectangle browseBtn =
        {60,210,250,55};

    Rectangle scanBtn =
        {350,210,250,55};

    Rectangle displayBtn =
        {640,210,250,55};

    Rectangle searchBtn =
        {60,290,250,55};

    Rectangle statsBtn =
        {350,290,250,55};

    Rectangle sortBtn =
        {640,290,250,55};

    Rectangle organizeBtn =
        {205,370,250,55};

    Rectangle reportBtn =
        {495,370,250,55};

    Rectangle backBtn =
        {760,625,180,45};


    /* =====================================================
       MAIN LOOP
       ===================================================== */

    while(
        !WindowShouldClose()
    )
    {
        Vector2 mouse =
            GetMousePosition();


        /* =================================================
           HOME PAGE
           ================================================= */

        if(currentPage == PAGE_HOME)
        {
            /*
                BROWSE
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    browseBtn
                )
            )
            {
                if(
                    selectFolder(
                        selectedFolder,
                        MAX_PATH
                    )
                )
                {
                    scanned = 0;

                    if(fileList != NULL)
                    {
                        freeList(fileList);

                        fileList = NULL;
                    }

                    organizeLogCount = 0;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Folder selected successfully."
                    );
                }
                else
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Folder selection cancelled."
                    );
                }
            }


            /*
                SCAN
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    scanBtn
                )
            )
            {
                if(
                    strlen(selectedFolder) == 0
                )
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Please select a folder first."
                    );
                }
                else
                {
                    if(fileList != NULL)
                    {
                        freeList(fileList);

                        fileList = NULL;
                    }

                    scanDirectory(
                        selectedFolder,
                        &fileList
                    );

                    scanned = 1;

                    organizeLogCount = 0;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Folder scanned successfully."
                    );
                }
            }


            /*
                DISPLAY
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    displayBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    currentPage =
                        PAGE_FILES;

                    fileScroll = 0;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Files displayed in GUI."
                    );
                }
            }


            /*
                SEARCH
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    searchBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    currentPage =
                        PAGE_SEARCH;

                    searchInput[0] =
                        '\0';

                    searchResult[0] =
                        '\0';
                }
            }


            /*
                STATISTICS
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    statsBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    calculateStatistics(
                        fileList,
                        &guiStats
                    );

                    currentPage =
                        PAGE_STATISTICS;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Statistics displayed in GUI."
                    );
                }
            }


            /*
                SORT A-Z
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    sortBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    sortFiles(
                        &fileList
                    );

                    currentPage =
                        PAGE_FILES;

                    fileScroll = 0;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Files sorted successfully (A-Z)."
                    );
                }
            }


            /*
                ORGANIZE
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    organizeBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    /*
                        Call your existing organizer.

                        IMPORTANT:
                        Your current organizer.h expects
                        TWO arguments.
                    */

                    organizeFiles(
                        fileList,
                        selectedFolder
                    );

                    /*
                        Create GUI organization list
                    */

                    createOrganizeLog();

                    currentPage =
                        PAGE_ORGANIZE;

                    organizeScroll = 0;

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Files organized successfully."
                    );
                }
            }


            /*
                REPORT
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    reportBtn
                )
            )
            {
                if(!scanned)
                {
                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Scan the folder first."
                    );
                }
                else
                {
                    generateReport(
                        fileList
                    );

                    snprintf(
                        statusMessage,
                        sizeof(statusMessage),
                        "Report generated successfully: report.txt"
                    );
                }
            }
        }


        /* =================================================
           FILE PAGE
           ================================================= */

        if(currentPage == PAGE_FILES)
        {
            float wheel =
                GetMouseWheelMove();

            if(wheel != 0)
            {
                fileScroll +=
                    wheel * 35.0f;
            }

            int totalFiles = 0;

            FileNode *counter =
                fileList;

            while(counter != NULL)
            {
                totalFiles++;

                counter =
                    counter->next;
            }

            float contentHeight =
                totalFiles * 38.0f;

            float maxScroll =
                contentHeight - 405.0f;

            if(maxScroll < 0)
                maxScroll = 0;

            if(fileScroll > 0)
                fileScroll = 0;

            if(fileScroll < -maxScroll)
                fileScroll = -maxScroll;

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    backBtn
                )
            )
            {
                currentPage =
                    PAGE_HOME;
            }
        }


        /* =================================================
           STATISTICS PAGE
           ================================================= */

        if(currentPage == PAGE_STATISTICS)
        {
            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    backBtn
                )
            )
            {
                currentPage =
                    PAGE_HOME;
            }
        }


        /* =================================================
           SEARCH PAGE
           ================================================= */

        if(currentPage == PAGE_SEARCH)
        {
            /*
                Keyboard input
            */

            int key =
                GetCharPressed();

            while(key > 0)
            {
                if(
                    key >= 32 &&
                    key <= 125 &&
                    strlen(searchInput) <
                    sizeof(searchInput) - 1
                )
                {
                    int len =
                        strlen(searchInput);

                    searchInput[len] =
                        (char)key;

                    searchInput[len + 1] =
                        '\0';
                }

                key =
                    GetCharPressed();
            }


            /*
                BACKSPACE
            */

            if(
                IsKeyPressed(
                    KEY_BACKSPACE
                ) &&
                strlen(searchInput) > 0
            )
            {
                searchInput[
                    strlen(searchInput) - 1
                ] = '\0';
            }


            /*
                SEARCH BUTTON
            */

            Rectangle guiSearchBtn =
                {780,195,160,50};

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    guiSearchBtn
                )
            )
            {
                performSearch(
                    fileList,
                    searchInput
                );
            }


            /*
                ENTER
            */

            if(
                IsKeyPressed(KEY_ENTER)
            )
            {
                performSearch(
                    fileList,
                    searchInput
                );
            }


            /*
                BACK
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    backBtn
                )
            )
            {
                currentPage =
                    PAGE_HOME;
            }
        }


        /* =================================================
           ORGANIZE PAGE
           ================================================= */

        if(currentPage == PAGE_ORGANIZE)
        {
            /*
                Mouse wheel
            */

            float wheel =
                GetMouseWheelMove();

            if(wheel != 0)
            {
                organizeScroll +=
                    wheel * 35.0f;
            }

            float contentHeight =
                organizeLogCount * 38.0f;

            float maxScroll =
                contentHeight - 300.0f;

            if(maxScroll < 0)
                maxScroll = 0;

            if(organizeScroll > 0)
                organizeScroll = 0;

            if(
                organizeScroll <
                -maxScroll
            )
            {
                organizeScroll =
                    -maxScroll;
            }


            /*
                BACK
            */

            if(
                IsMouseButtonPressed(
                    MOUSE_LEFT_BUTTON
                ) &&
                CheckCollisionPointRec(
                    mouse,
                    backBtn
                )
            )
            {
                currentPage =
                    PAGE_HOME;
            }
        }


        /* =================================================
           DRAW
           ================================================= */

        BeginDrawing();

        ClearBackground(
            (Color){245,247,250,255}
        );


        /* =================================================
           HEADER
           ================================================= */

        DrawRectangle(
            0,
            0,
            1000,
            85,
            (Color){35,55,80,255}
        );

        DrawText(
            "SMART FILE ORGANIZER",
            285,
            18,
            34,
            WHITE
        );

        DrawText(
            "DSA Based File Management System",
            330,
            55,
            16,
            (Color){190,210,230,255}
        );


        /* =================================================
           MAIN CARD
           ================================================= */

        DrawRectangleRounded(
            (Rectangle){
                30,
                105,
                940,
                560
            },
            0.03f,
            10,
            WHITE
        );


        /* =================================================
           HOME
           ================================================= */

        if(currentPage == PAGE_HOME)
        {
            DrawText(
                "Selected Folder",
                60,
                125,
                22,
                (Color){35,55,80,255}
            );

            DrawRectangleRounded(
                (Rectangle){
                    60,
                    155,
                    880,
                    40
                },
                0.15f,
                8,
                (Color){238,242,247,255}
            );

            if(
                strlen(selectedFolder) == 0
            )
            {
                DrawText(
                    "No Folder Selected",
                    80,
                    165,
                    18,
                    (Color){120,125,135,255}
                );
            }
            else
            {
                DrawText(
                    selectedFolder,
                    80,
                    165,
                    18,
                    (Color){30,120,70,255}
                );
            }


            /* Buttons */

            DrawButton(
                browseBtn,
                "Browse Folder",
                (Color){52,120,200,255},
                (Color){40,95,170,255}
            );

            DrawButton(
                scanBtn,
                "Scan",
                (Color){45,150,90,255},
                (Color){35,120,70,255}
            );

            DrawButton(
                displayBtn,
                "Display",
                (Color){100,110,125,255},
                (Color){80,90,105,255}
            );

            DrawButton(
                searchBtn,
                "Search",
                (Color){120,90,180,255},
                (Color){95,70,150,255}
            );

            DrawButton(
                statsBtn,
                "Statistics",
                (Color){220,145,55,255},
                (Color){190,120,40,255}
            );

            DrawButton(
                sortBtn,
                "Sort A-Z",
                (Color){55,145,165,255},
                (Color){40,115,135,255}
            );

            DrawButton(
                organizeBtn,
                "Organize",
                (Color){200,85,85,255},
                (Color){170,65,65,255}
            );

            DrawButton(
                reportBtn,
                "Report",
                (Color){90,105,180,255},
                (Color){70,80,150,255}
            );


            /* STATUS */

            DrawText(
                "STATUS:",
                60,
                470,
                20,
                (Color){45,55,70,255}
            );

            Color statusColor;

            if(scanned)
            {
                statusColor =
                    (Color){30,130,70,255};
            }
            else
            {
                statusColor =
                    (Color){100,105,115,255};
            }

            DrawRectangleRounded(
                (Rectangle){
                    60,
                    500,
                    880,
                    60
                },
                0.12f,
                8,
                (Color){240,244,248,255}
            );

            DrawText(
                statusMessage,
                80,
                520,
                20,
                statusColor
            );


            /* FEATURES */

            DrawText(
                "Features",
                60,
                585,
                18,
                (Color){45,55,70,255}
            );

            DrawText(
                "Scan | Display | Search | Statistics | Sort | Organize | Report",
                60,
                612,
                16,
                (Color){100,105,115,255}
            );
        }


        /* =================================================
           FILE PAGE
           ================================================= */

        else if(
            currentPage == PAGE_FILES
        )
        {
            DrawFileList();

            DrawButton(
                backBtn,
                "Back",
                (Color){90,105,120,255},
                (Color){70,85,100,255}
            );
        }


        /* =================================================
           STATISTICS PAGE
           ================================================= */

        else if(
            currentPage ==
            PAGE_STATISTICS
        )
        {
            DrawStatistics();

            DrawButton(
                backBtn,
                "Back",
                (Color){90,105,120,255},
                (Color){70,85,100,255}
            );
        }


        /* =================================================
           SEARCH PAGE
           ================================================= */

        else if(
            currentPage ==
            PAGE_SEARCH
        )
        {
            DrawSearchPage();

            DrawButton(
                backBtn,
                "Back",
                (Color){90,105,120,255},
                (Color){70,85,100,255}
            );
        }


        /* =================================================
           ORGANIZE PAGE
           ================================================= */

        else if(
            currentPage ==
            PAGE_ORGANIZE
        )
        {
            DrawOrganizePage();

            DrawButton(
                backBtn,
                "Back",
                (Color){90,105,120,255},
                (Color){70,85,100,255}
            );
        }


        /* =================================================
           FOOTER
           ================================================= */

        DrawText(
            "Powered by C | Linked Lists | Merge Sort | Raylib",
            285,
            675,
            15,
            (Color){130,135,145,255}
        );

        EndDrawing();
    }


    /* =====================================================
       CLEANUP
       ===================================================== */

    if(fileList != NULL)
    {
        freeList(fileList);

        fileList = NULL;
    }

    CloseWindow();

    return 0;
}