# Smart File Organizer

A **DSA-based file management application** developed using **C and Raylib**.  
The application scans a selected folder, displays files, searches and sorts them, organizes them into category-based folders, and generates a report.

---

## Features

- 📁 **Browse Folder** – Select a folder using a Windows folder dialog.
- 🔍 **Scan Files** – Scan files and store their details using a linked list.
- 📋 **Display Files** – View file name, category, and size in the GUI.
- 🔎 **Search** – Search for a file by its exact name.
- 📊 **Statistics** – Display total files, category-wise counts, and total size.
- 🔤 **Sort A-Z** – Sort files alphabetically using Merge Sort.
- 📂 **Organize** – Move files into category-based folders.
- 📄 **Report** – Generate a `report.txt` containing file statistics and details.

---

## File Categories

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
| Others | Other file types |

---

## Data Structures & Algorithms

### Linked List
Used to store the details of scanned files dynamically.

Each node contains:

- File name
- File path
- Category
- File size
- Pointer to the next node

### Merge Sort
Used to sort files alphabetically.

**Time Complexity:** `O(n log n)`

### Linear Search
Used to search for files by name.

**Worst-case Time Complexity:** `O(n)`

---

## Project Structure

```text
Smart-File-Organizer/
│
├── gui_main.c
├── linkedlist.c
├── linkedlist.h
├── scanner.c
├── scanner.h
├── statistics.c
├── statistics.h
├── search.c
├── search.h
├── sort.c
├── sort.h
├── organizer.c
├── organizer.h
├── report.c
├── report.h
├── globals.c
├── globals.h
├── utils.c
├── utils.h
├── .gitignore
└── README.md
## Technologies Used

- **C**
- **Raylib**
- **GCC / MinGW-w64**
- **Windows File System**
- **Git & GitHub**
- **VS Code**

---

## Requirements

- Windows
- GCC / MinGW-w64
- Raylib
- Git
- VS Code (recommended)

> **Note:** MSYS2 UCRT64 is not mandatory. If GCC is already working in VS Code, you can use the existing GCC environment and configure Raylib for it.

---

## Clone the Repository

```bash
git clone https://github.com/Nikhitha-171/Smart-File-Organizer
cd Smart-File-Organizer
## Raylib Setup

### Option 1: VS Code + Existing GCC

If GCC is already installed and working in VS Code, **MSYS2 UCRT64 is not mandatory**.

#### 1. Check GCC

Open the VS Code terminal and run:

    gcc --version

If the GCC version is displayed, your compiler is ready.

#### 2. Install Raylib

Download a Windows MinGW-w64 compatible Raylib package from:

https://github.com/raysan5/raylib/releases

Extract Raylib to a simple location, for example:

    C:\raylib

Make sure the following files are available:

    C:\raylib\include\raylib.h
    C:\raylib\lib\libraylib.a

#### 3. Compile the Project

Open the VS Code terminal inside the project folder and run:

    gcc gui_main.c linkedlist.c scanner.c statistics.c search.c sort.c organizer.c report.c utils.c globals.c -IC:/raylib/include -LC:/raylib/lib -o SmartFileOrganizer.exe -lraylib -lshell32 -lopengl32 -lgdi32 -lwinmm

#### 4. Run the Application

    ./SmartFileOrganizer.exe

---

### Option 2: MSYS2 UCRT64

If Raylib is already configured with MSYS2 UCRT64, open the **MSYS2 UCRT64 terminal**, navigate to the project folder, and run:

    gcc gui_main.c linkedlist.c scanner.c statistics.c search.c sort.c organizer.c report.c utils.c globals.c -o SmartFileOrganizer.exe -lraylib -lshell32 -lopengl32 -lgdi32 -lwinmm

Then run:

    ./SmartFileOrganizer.exe

---

## How It Works

1. **Browse** – Select a folder.
2. **Scan** – Scan files from the selected folder.
3. **Display** – View scanned files in the GUI.
4. **Search** – Search for a specific file.
5. **Statistics** – View file statistics.
6. **Sort A-Z** – Sort files using Merge Sort.
7. **Organize** – Move files into category folders.
8. **Report** – Generate `report.txt`.

### Example Organization

Before:

    test_folder/
    ├── house.csv
    ├── song.mp3
    ├── pic.jpeg
    ├── Sample.java
    └── approx.pdf

After **Organize**:

    test_folder/
    ├── Spreadsheets/
    │   └── house.csv
    ├── Audio/
    │   └── song.mp3
    ├── Images/
    │   └── pic.jpeg
    ├── Source Code/
    │   └── Sample.java
    └── Documents/
        └── approx.pdf

> **Important:** Sort only changes the order of files in the application's linked list. Organize physically moves files into category folders.

---

## Team Collaboration

To get the latest project changes:

    git pull

After making changes:

    git add .
    git commit -m "Describe your changes"
    git push

---

## Project Type

**Academic / DSA Project**

This project demonstrates the practical application of:

- Linked Lists
- Merge Sort
- Searching
- File Handling
- File System Operations
- GUI Programming in C

---

## Team

Developed as a **college DSA project** using C and Raylib.