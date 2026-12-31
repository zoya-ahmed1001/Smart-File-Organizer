
#include "SubfolderManager.h"

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <system_error>

using namespace std;

namespace fs = std::filesystem;

// Convert extension into uppercase folder name.
static string getExtensionFolder(const string& extension)
{
    if (extension.empty())
    {
        return "NO_EXTENSION";
    }

    string folderName = extension;

    // Remove the leading dot.
    if (!folderName.empty() && folderName[0] == '.')
    {
        folderName.erase(0, 1);
    }

    // Convert extension to uppercase.
    transform(
        folderName.begin(),
        folderName.end(),
        folderName.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(toupper(c));
        }
    );

    return folderName;
}

// Generate destination paths for all scanned files.
vector<string> createDestinationPaths(
    const vector<FileInfo>& files,
    const string& selectedFolder)
{
    vector<string> destinationPaths;

    // Selected folder itself is the output root.
    fs::path outputRoot(selectedFolder);

    for (const auto& file : files)
    {
        // First level: Main category.
        string category = file.category;

        // Second level: Exact extension.
        string extensionFolder =
            getExtensionFolder(file.extension);

        // Construct category folder path.
        fs::path categoryPath =
            outputRoot / category;

        // Construct extension folder path.
        fs::path extensionPath =
            categoryPath / extensionFolder;

        // Create required directories safely.
        error_code error;

        fs::create_directories(extensionPath, error);

        if (error)
        {
            // Empty path indicates directory creation failed.
            destinationPaths.push_back("");
            continue;
        }

        // Construct the final destination file path.
        fs::path destinationPath =
            extensionPath / file.name;

        destinationPaths.push_back(
            destinationPath.string()
        );
    }

    return destinationPaths;
}
