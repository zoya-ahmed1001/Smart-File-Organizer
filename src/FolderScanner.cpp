#include "FolderScanner.h"
#include <filesystem>

namespace fs = std::filesystem;

std::vector<FileInfo> scanFolder(const std::string& folderPath)
{
    std::vector<FileInfo> files;

    try
    {
        for (const auto& entry : fs::recursive_directory_iterator(folderPath))
        {
            if (entry.is_regular_file())
            {
                FileInfo file;

                file.path = entry.path().string();
                file.name = entry.path().filename().string();

                files.push_back(file);
            }
        }
    }
    catch (const fs::filesystem_error&)
    {
        // Handle inaccessible or invalid folders safely.
    }

    return files;
}

