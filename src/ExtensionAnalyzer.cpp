
#include "ExtensionAnalyzer.h"

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <system_error>

using namespace std;
namespace fs = std::filesystem;

void analyzeFileInfo(vector<FileInfo>& files)
{
    for (auto& file : files)
    {
        fs::path filePath(file.path);

        // Extract file extension
        file.extension = filePath.extension().string();

        // Convert extension to lowercase
        transform(
            file.extension.begin(),
            file.extension.end(),
            file.extension.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(tolower(c));
            }
        );

        // Get file size in bytes
        error_code error;
        file.size = fs::file_size(filePath, error);

        if (error)
        {
            file.size = 0;
        }
    }
}

