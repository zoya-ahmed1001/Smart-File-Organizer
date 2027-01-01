
#include "FolderScanner.h"

#include <filesystem>
#include <system_error>

using namespace std;

namespace fs = filesystem;

vector<FileInfo> scanFolder(const string& folderPath)
{
    vector<FileInfo> files;

    // Check whether the given path exists and is a directory.
    error_code error;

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

    // Check whether the iterator was created successfully.
    if (error)
    {
        return files;
    }

    while (iterator != end)
    {
        // Check whether the current entry is a regular file.
        if (iterator->is_regular_file(error) && !error)
        {
            FileInfo file;

            file.path = iterator->path().string();
            file.name = iterator->path().filename().string();

            files.push_back(file);
        }

        // Clear errors before moving to the next entry.
        error.clear();
        iterator.increment(error);

        if (error)
        {
            error.clear();
        }
    }

    return files;
}

