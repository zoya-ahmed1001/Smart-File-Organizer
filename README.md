# Smart File Organizer

## Project Overview
Smart File Organizer is a C++17 based Operating Systems project that automatically organizes files into categorized folders. It scans a user-selected directory, analyzes file extensions, detects duplicate files using SHA-256 hashing, displays an organization preview, and moves files after user confirmation.

## Features
- **Recursive Folder Scanning:** Scans files in the selected folder and its subfolders.
- **File Analysis:** Identifies file names, extensions, and sizes.
- **Automatic Categorization:** Groups files into Images, Videos, Documents, Audio, Archives, and Others.
- **Extension-Based Subfolders:** Creates separate folders for file extensions, such as JPG, PNG, PDF, and TXT.
- **Duplicate Detection:** Uses SHA-256 hashes to identify files with identical content.
- **Preview Before Organization:** Displays source and planned destination paths before making changes.
- **User Confirmation:** Allows the user to confirm or cancel the organization process.
- **Safe File Handling:** Avoids overwriting existing destination files.
- **Final Report:** Displays moved files, skipped files, duplicate groups, and reasons for skipped operations.

## Technologies Used
- C++17
- Standard Template Library (STL)
- C++ Filesystem Library
- OpenSSL SHA-256
- Linux / Ubuntu
- GNU C++ Compiler (g++)

## Project Structure

```text
Smart-File-Organizer/
│
├── include/                 # Header files
├── src/                     # Source files
├── resources/               # Project resources
├── main.cpp                 # Main program
├── Makefile                 # Build configuration
├── README.md                # Project documentation
└── test_scanner.cpp         # Scanner testing
```

## Requirements
Before running the project, make sure the following packages are installed:

- g++
- make
- OpenSSL development library

Install required packages on Ubuntu:

```bash
sudo apt update
sudo apt install g++ make libssl-dev
```

## Compilation

Open the terminal inside the project directory and run:

```bash
make clean
make
```

## Running the Program

After successful compilation, run:

```bash
./SmartFileOrganizer
```

Enter the folder path you want to organize when prompted.

The program will:
1. Scan the selected folder.
2. Analyze file information.
3. Calculate SHA-256 hashes.
4. Assign categories.
5. Display the organization preview.
6. Ask the user for confirmation.
7. Organize files if the user enters `Y`.
8. Generate the final organization report.

Enter `N` to cancel the operation without moving files.

## File Categories

| Category | Examples |
|---|---|
| Images | JPG, PNG, JPEG |
| Videos | MP4, AVI, MKV |
| Documents | PDF, TXT, DOCX |
| Audio | MP3, WAV |
| Archives | ZIP, RAR |
| Others | Other file extensions |

Files are organized into category and extension-based subfolders.

Example:

```text
SelectedFolder/
│
├── Images/
│   └── JPG/
│       └── photo.jpg
│
├── Documents/
│   └── PDF/
│       └── report.pdf
│
└── Audio/
    └── MP3/
        └── song.mp3
```

## Duplicate File Handling
The project calculates SHA-256 hashes to identify files with identical content. Duplicate files are displayed in the final report. The program does not automatically delete duplicate files.

## Safety
- A preview is displayed before organization.
- Files are moved only after user confirmation.
- Existing destination files are not overwritten.
- Cancelling the operation prevents file movement.

## Team Project
Developed as an Operating Systems course project.

**Project Name:** Smart File Organizer
**Language:** C++17
**Platform:** Ubuntu Linux
