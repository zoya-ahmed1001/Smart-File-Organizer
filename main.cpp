
#include "FolderScanner.h"
#include "ExtensionAnalyzer.h"
#include "HashCalculator.h"
#include "CategoryManager.h"
#include "SubfolderManager.h"
#include "PreviewManager.h"
#include "DuplicateDetector.h"
#include "FileOrganizer.h"
#include "ReportGenerator.h"

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

int main()
{
    string folderPath;
    char choice;

    cout << "============================================\n";
    cout << "           SMART FILE ORGANIZER\n";
    cout << "============================================\n";

    // Step 1: Get folder path from user.
    cout << "\nEnter folder path to organize: ";
    getline(cin, folderPath);

    if (folderPath.empty())
    {
        cout << "\nError: Folder path cannot be empty.\n";
        return 1;
    }

    // Step 2: Scan selected folder.
    cout << "\nScanning folder...\n";

    vector<FileInfo> files = scanFolder(folderPath);

    if (files.empty())
    {
        cout << "\nNo files found or folder path is invalid.\n";
        return 0;
    }

    cout << "Total files found: " << files.size() << "\n";

    // Step 3: Analyze file extensions and sizes.
    cout << "\nAnalyzing files...\n";
    analyzeFileInfo(files);

    // Step 4: Calculate SHA-256 hashes.
    cout << "Calculating file hashes...\n";
    calculateHashes(files);

    // Step 5: Assign categories.
    cout << "Assigning file categories...\n";
    assignCategories(files);

    // Step 6: Generate destination paths.
    cout << "Preparing destination folders...\n";

    vector<string> destinationPaths =
        createDestinationPaths(files, folderPath);

    // Step 7: Display organization preview.
    displayPreview(files, destinationPaths);

    // Step 8: Ask user for confirmation.
    cout << "\nDo you want to organize these files? (Y/N): ";
    cin >> choice;

    choice = static_cast<char>(
        tolower(static_cast<unsigned char>(choice))
    );

    bool confirmed = (choice == 'y');

    // Step 9: Detect duplicate files.
    cout << "\nChecking for duplicate files...\n";

    vector<vector<FileInfo>> duplicates =
        findDuplicates(files);

    cout << "Duplicate groups found: "
         << duplicates.size() << "\n";

    // Step 10: Organize files or cancel operation.
    vector<OrganizationResult> results =
        organizeFiles(files, destinationPaths, confirmed);

    if (!confirmed)
    {
        cout << "\nOrganization cancelled by user.\n";
    }
    else
    {
        cout << "\nOrganizing files...\n";
    }

    // Step 11: Generate final report.
    generateReport(files, duplicates, results);

    cout << "\nThank you for using Smart File Organizer!\n";

    return 0;
}
