
#include "CategoryManager.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>

using namespace std;

// Convert extension into lowercase
static string toLowerCase(string extension)
{
    transform(
        extension.begin(),
        extension.end(),
        extension.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(tolower(c));
        }
    );

    return extension;
}

// Assign categories according to file extensions
void assignCategories(vector<FileInfo>& files)
{
    // Predefined extension mapping
    static const unordered_map<string, string> extensionCategories = {

        // Images
        {".jpg", "Images"},
        {".jpeg", "Images"},
        {".png", "Images"},
        {".gif", "Images"},
        {".bmp", "Images"},
        {".tif", "Images"},
        {".tiff", "Images"},
        {".webp", "Images"},
        {".svg", "Images"},

        // Videos
        {".mp4", "Videos"},
        {".mkv", "Videos"},
        {".avi", "Videos"},
        {".mov", "Videos"},
        {".wmv", "Videos"},
        {".flv", "Videos"},
        {".webm", "Videos"},
        {".mpeg", "Videos"},
        {".mpg", "Videos"},

        // Documents
        {".pdf", "Documents"},
        {".doc", "Documents"},
        {".docx", "Documents"},
        {".txt", "Documents"},
        {".rtf", "Documents"},
        {".odt", "Documents"},
        {".xls", "Documents"},
        {".xlsx", "Documents"},
        {".ppt", "Documents"},
        {".pptx", "Documents"},
        {".csv", "Documents"},

        // Audio
        {".mp3", "Audio"},
        {".wav", "Audio"},
        {".aac", "Audio"},
        {".flac", "Audio"},
        {".ogg", "Audio"},
        {".m4a", "Audio"},
        {".wma", "Audio"},

        // Archives
        {".zip", "Archives"},
        {".rar", "Archives"},
        {".7z", "Archives"},
        {".tar", "Archives"},
        {".gz", "Archives"},
        {".bz2", "Archives"},
        {".xz", "Archives"}
    };

    // Process every scanned file
    for (auto& file : files)
    {
        string extension = toLowerCase(file.extension);

        auto it = extensionCategories.find(extension);

        if (it != extensionCategories.end())
        {
            file.category = it->second;
        }
        else
        {
            file.category = "Others";
        }
    }
}
