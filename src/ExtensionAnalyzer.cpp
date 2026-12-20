#include "ExtensionAnalyzer.h"
#include <filesystem>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

void analyzeFileInfo(std::vector<FileInfo>& files)
{
    for (auto& file : files)
    {
        fs::path filePath(file.path);

        // Get file extension
        file.extension = filePath.extension().string();

        // Convert extension to lowercase
        std::transform(
            file.extension.begin(),
            file.extension.end(),
            file.extension.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        // Get file size in bytes
        try
        {
            if (fs::exists(filePath) && fs::is_regular_file(filePath))
            {
                file.size = fs::file_size(filePath);
            }
        }
        catch (const fs::filesystem_error&)
        {
            file.size = 0;
        }
    }
}

