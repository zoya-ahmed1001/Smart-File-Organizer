
#include "FolderScanner.h"
#include "ExtensionAnalyzer.h"
#include "HashCalculator.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string folderPath;

    cout << "====================================\n";
    cout << "       SMART FILE ORGANIZER\n";
    cout << "====================================\n";

    cout << "\nEnter folder path to scan: ";
    getline(cin, folderPath);

    // Scan the selected folder
    vector<FileInfo> files = scanFolder(folderPath);

    if (files.empty())
    {
        cout << "\nNo files found or folder is invalid.\n";
        return 0;
    }

    // Analyze extensions, categories and file sizes
    analyzeFileInfo(files);

    // Calculate SHA-256 hashes
    calculateHashes(files);

    // Display results
    cout << "\n========== SCAN RESULTS ==========\n";
    cout << "Total files found: " << files.size() << "\n";

    for (const auto& file : files)
    {
        cout << "\n----------------------------------\n";
        cout << "Name: " << file.name << "\n";
        cout << "Path: " << file.path << "\n";

        cout << "Extension: "
             << (file.extension.empty() ? "No extension" : file.extension)
             << "\n";

        cout << "Category: " << file.category << "\n";
        cout << "Size: " << file.size << " bytes\n";
        cout << "SHA-256 Hash: " << file.hash << "\n";
    }

    cout << "\n========== SCAN COMPLETED ==========\n";

    return 0;
}
