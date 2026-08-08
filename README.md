# Smart File Organizer

A DSA-based file management application developed in **C** with a **Raylib GUI**.

Smart File Organizer scans a selected folder, displays its files, provides file statistics, searches for files, sorts files alphabetically, organizes files into category-based folders, and generates a report.

---

## Project Overview

Managing a folder containing many different types of files can become difficult and time-consuming.

The **Smart File Organizer** automates this process by:

- Scanning files from a selected folder
- Displaying files in a graphical interface
- Categorizing files based on their extensions
- Searching for files
- Sorting files alphabetically (A-Z)
- Displaying file statistics
- Organizing files into category folders
- Generating a text report

The project demonstrates the practical use of **Data Structures and Algorithms in C**.

---

## Features

### 1. Browse Folder

Allows the user to select a folder using a Windows folder selection dialog.

### 2. Scan Folder

Scans the selected folder and stores file information in a linked list.

The following information is maintained:

- File name
- File path
- File category
- File size

### 3. Display Files

Displays the scanned files directly in the GUI.

The display includes:

| File Name | Category | Size |
|---|---|---|
| house.csv | Spreadsheets | 2.45 KB |
| Sample.java | Source Code | 1.20 KB |
| song.mp3 | Audio | 4.32 MB |

The file list can be scrolled when there are many files.

### 4. Search

Allows the user to search for a file by its exact file name.

Example:

```text
Search: house.csv

FOUND: house.csv | Spreadsheets | 2.45 KB
```

### 5. Statistics

Displays file statistics through the GUI.

The statistics include:

- Total number of files
- Images
- Documents
- Spreadsheets
- Presentations
- Audio
- Videos
- Archives
- Source Code
- Programs
- Others
- Total file size

The total size is displayed in MB.

### 6. Sort A-Z

Sorts files alphabetically according to their file names.

The project uses **Merge Sort** to perform the sorting.

Example:

Before sorting:

```text
song.mp3
animal.zip
house.csv
approx.pdf
```

After sorting:

```text
animal.zip
approx.pdf
house.csv
song.mp3
```

Sorting changes the order of files in the application's linked list. It does not rename or physically rearrange files in the Windows folder.

### 7. Organize Files

Organizes files into separate category folders inside the selected folder.

For example:

```text
Selected Folder
|
+-- Images
|   +-- con.jpeg
|   +-- pic.jpeg
|   +-- URL QR Code.png
|
+-- Documents
|   +-- approx.pdf
|   +-- hello.txt
|   +-- srs doc.docx
|
+-- Spreadsheets
|   +-- house.csv
|   +-- disease.csv
|   +-- data.xlsx
|
+-- Audio
|   +-- song.mp3
|
+-- Archives
|   +-- animal-sleep-project.zip
|
+-- Source Code
    +-- Sample.java
```

The GUI displays the organization result and the category folders created.

### 8. Report Generation

Generates a text file named:

```text
report.txt
```

The report contains:

- Selected folder
- Total number of files
- Category-wise file counts
- Total file size
- Individual file details
- File name
- Category
- File size
- File path

Example:

```text
=========================================
      SMART FILE ORGANIZER REPORT
=========================================

Folder:
D:\Smart_file_organiser\sample_folder

Total Files      : 14
Images           : 3
Documents        : 3
Spreadsheets     : 3
Presentations    : 1
Audio            : 1
Videos           : 0
Archives         : 1
Source Code      : 1
Programs         : 0
Others           : 1

Total Size : 5.42 MB
```

---

## File Categories

Files are categorized based on their extensions.

| Category | Examples |
|---|---|
| Images | `.jpg`, `.jpeg`, `.png`, `.gif` |
| Documents | `.pdf`, `.doc`, `.docx`, `.txt` |
| Spreadsheets | `.xls`, `.xlsx`, `.csv` |
| Presentations | `.ppt`, `.pptx` |
| Audio | `.mp3`, `.wav` |
| Videos | `.mp4`, `.avi`, `.mkv` |
| Archives | `.zip`, `.rar`, `.7z` |
| Source Code | `.c`, `.cpp`, `.java`, `.py` |
| Programs | `.exe` |
| Others | Other unsupported extensions |

---

## Data Structures and Algorithms Used

The project is designed as a **DSA-based application**.

### Linked List

A linked list is used to store information about scanned files.

Each node contains information such as:

```text
File Name
File Path
Category
Size
Next Node
```

The linked list allows files to be dynamically stored as they are scanned.

### Merge Sort

**Merge Sort** is used for sorting files alphabetically.

The linked list is divided into smaller parts, sorted recursively, and then merged.

Time complexity:

```text
Best Case    : O(n log n)
Average Case : O(n log n)
Worst Case   : O(n log n)
```

### Linear Search

The search feature traverses the linked list and compares file names to find the requested file.

Time complexity:

```text
Best Case    : O(1)
Worst Case   : O(n)
```

### File Traversal

The scanner traverses the selected directory and collects information about the files present in it.

---

## Project Structure

```text
Smart-File-Organizer/
|
+-- gui_main.c
|
+-- linkedlist.c
+-- linkedlist.h
|
+-- scanner.c
+-- scanner.h
|
+-- statistics.c
+-- statistics.h
|
+-- search.c
+-- search.h
|
+-- sort.c
+-- sort.h
|
+-- organizer.c
+-- organizer.h
|
+-- report.c
+-- report.h
|
+-- globals.c
+-- globals.h
|
+-- utils.c
+-- utils.h
|
+-- .gitignore
+-- README.md
```

---

## Technologies Used

- C
- Raylib
- GCC
- MSYS2 / UCRT64
- Windows File System
- Git
- GitHub

---

## Requirements

The project is intended to run on **Windows**.

Required software:

- GCC
- MSYS2
- Raylib
- Git

---

## Compilation

Open the **MSYS2 UCRT64 terminal** and navigate to the project folder.

Example:

```bash
cd /path/to/Smart-File-Organizer
```

Compile the project using:

```bash
gcc gui_main.c linkedlist.c scanner.c statistics.c search.c sort.c organizer.c report.c utils.c globals.c -o SmartFileOrganizer.exe -lraylib -lshell32 -lopengl32 -lgdi32 -lwinmm
```

If compilation is successful, the executable

```text
SmartFileOrganizer.exe
```

will be created.

---

## Running the Application

After successful compilation, run:

```bash
./SmartFileOrganizer.exe
```

Or:

```bash
SmartFileOrganizer.exe
```

The Smart File Organizer GUI will open.

---

## How to Use

### Step 1 - Browse

Click:

```text
Browse Folder
```

Select the folder that contains the files you want to manage.

### Step 2 - Scan

Click:

```text
Scan
```

The application scans the selected folder and stores the files in the linked list.

### Step 3 - Display

Click:

```text
Display
```

The scanned files are displayed in the GUI.

### Step 4 - Search

Click:

```text
Search
```

Enter the exact file name and click **Search**.

### Step 5 - Statistics

Click:

```text
Statistics
```

The application displays category-wise statistics and total file size.

### Step 6 - Sort

Click:

```text
Sort A-Z
```

The files are sorted alphabetically using Merge Sort and the sorted list is displayed in the GUI.

### Step 7 - Organize

Click:

```text
Organize
```

The application creates category folders and moves files into their respective folders.

Example:

```text
house.csv -> Spreadsheets
song.mp3 -> Audio
pic.jpeg -> Images
Sample.java -> Source Code
```

### Step 8 - Report

Click:

```text
Report
```

A `report.txt` file is generated containing the folder statistics and file details.

---

## Example Workflow

Suppose the selected folder contains:

```text
animal-sleep-project.zip
approx.pdf
con.jpeg
disease.csv
hello.txt
house.csv
pic.jpeg
Sample.java
song.mp3
```

After scanning:

```text
Files detected: 9
```

After sorting:

```text
animal-sleep-project.zip
approx.pdf
con.jpeg
disease.csv
hello.txt
house.csv
pic.jpeg
Sample.java
song.mp3
```

After organizing:

```text
Archives/
    animal-sleep-project.zip

Documents/
    approx.pdf
    hello.txt

Images/
    con.jpeg
    pic.jpeg

Spreadsheets/
    disease.csv
    house.csv

Source Code/
    Sample.java

Audio/
    song.mp3
```

---

## Important Notes

- The application is designed for **Windows**.
- The selected folder should contain files that the application can access.
- The **Sort** operation changes the order of files in the application's linked list.
- Sort does not physically rearrange files inside the Windows folder.
- The **Organize** operation physically moves files into category folders.
- After organizing files, scanning the folder again can be used to update the application's file list.
- Make sure important files are backed up before using the Organize feature.

---

## Project Objectives

The main objectives of this project are:

1. To develop a practical file management application using C.
2. To apply linked lists to real-world file management.
3. To implement Merge Sort for efficient file sorting.
4. To implement searching using linked-list traversal.
5. To calculate file statistics.
6. To automate file organization using categories.
7. To generate a file management report.
8. To provide a user-friendly graphical interface using Raylib.

---

## Future Enhancements

Possible future improvements include:

- Duplicate file detection
- Multiple-folder scanning
- Drag-and-drop folder selection
- Advanced search options
- File preview
- Undo organization
- Custom categories
- Improved report formats
- Additional sorting options
- Recursive scanning of subfolders
- Progress indicators for large folders

---

## Project Type

**Academic / DSA Project**

The project demonstrates the application of Data Structures and Algorithms to a practical file management problem.

---

## Developed With

```text
C
Raylib
Linked Lists
Merge Sort
Linear Search
File Handling
Windows File System
```

**Smart File Organizer - Organize your files intelligently.**
