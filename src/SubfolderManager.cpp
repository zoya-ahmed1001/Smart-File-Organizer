
#include "SubfolderManager.h"

#include <filesystem>
#include <algorithm>
#include <cctype>

using namespace std;
namespace fs = std::filesystem;

static string getExtensionFolder(const string& extension)
{
    if (extension.empty())
    {
        return "NO_EXTENSION";
    }

    string folderName = extension;

    if (folderName[0] == '.')
    {
        folderName.erase(0, 1);
    }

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

vector<string> createDestinationPaths(
    const vector<FileInfo>& files,
    const string& selectedFolder)
{
    vector<string> destinationPaths;

    fs::path outputRoot(selectedFolder);

    for (const auto& file : files)
    {
        string category = file.category;
        string extensionFolder = getExtensionFolder(file.extension);

        fs::path destinationPath =
            outputRoot / category / extensionFolder / file.name;

        // Only prepare paths. Do not create folders during preview.
        destinationPaths.push_back(destinationPath.string());
    }

    return destinationPaths;
}
