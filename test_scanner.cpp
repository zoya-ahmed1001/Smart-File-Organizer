
#include "FolderScanner.h"
#include "ExtensionAnalyzer.h"
#include <iostream>
#include <vector>
#include <string>

int main()
{
    std::string folderPath;

    std::cout << "Enter folder path to scan: ";
    std::getline(std::cin, folderPath);

    std::vector<FileInfo> files = scanFolder(folderPath);

    if (files.empty())
    {
        std::cout << "No files found or folder is invalid.\n";
        return 0;
    }

    analyzeFileInfo(files);

    std::cout << "\nTotal files found: " << files.size() << "\n";

    for (const auto& file : files)
    {
        std::cout << "\nName: " << file.name;
        std::cout << "\nPath: " << file.path;
        std::cout << "\nExtension: "
                  << (file.extension.empty() ? "No extension" : file.extension);
        std::cout << "\nSize: " << file.size << " bytes\n";
    }

    return 0;
}

