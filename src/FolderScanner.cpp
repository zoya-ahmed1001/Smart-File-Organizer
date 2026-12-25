
#include "FolderScanner.h"
#include <filesystem>
#include <system_error>

namespace fs = std::filesystem;

std::vector<FileInfo> scanFolder(const std::string& folderPath)
{
    std::vector<FileInfo> files;

    // Check whether the given path exists and is a directory.
    std::error_code error;

    if (!fs::exists(folderPath, error) || error)
    {
        return files;
    }

    if (!fs::is_directory(folderPath, error) || error)
    {
        return files;
    }

    // Scan folders recursively without stopping on permission errors.
    fs::recursive_directory_iterator iterator(
        folderPath,
        fs::directory_options::skip_permission_denied,
        error
    );

    fs::recursive_directory_iterator end;

    while (iterator != end)
    {
        if (iterator->is_regular_file(error) && !error)
        {
            FileInfo file;

            file.path = iterator->path().string();
            file.name = iterator->path().filename().string();

            files.push_back(file);
        }

        error.clear();
        iterator.increment(error);

        if (error)
        {
            error.clear();
        }
    }

    return files;
}

