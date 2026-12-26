
#include "ExtensionAnalyzer.h"

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <set>
#include <system_error>

using namespace std;

namespace fs = filesystem;

void analyzeFileInfo(vector<FileInfo>& files)
{
    const set<string> images = {
        ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".svg", ".webp"
    };

    const set<string> videos = {
        ".mp4", ".mkv", ".avi", ".mov", ".wmv", ".flv"
    };

    const set<string> documents = {
        ".pdf", ".txt", ".doc", ".docx", ".odt",
        ".xls", ".xlsx", ".ppt", ".pptx", ".csv"
    };

    const set<string> audio = {
        ".mp3", ".wav", ".aac", ".flac", ".ogg"
    };

    const set<string> archives = {
        ".zip", ".rar", ".7z", ".tar", ".gz"
    };

    for (auto& file : files)
    {
        fs::path filePath(file.path);

        // Get file extension
        file.extension = filePath.extension().string();

        // Convert extension to lowercase
        transform(
            file.extension.begin(),
            file.extension.end(),
            file.extension.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            }
        );

        // Identify file category
        if (images.count(file.extension))
            file.category = "Images";
        else if (videos.count(file.extension))
            file.category = "Videos";
        else if (documents.count(file.extension))
            file.category = "Documents";
        else if (audio.count(file.extension))
            file.category = "Audio";
        else if (archives.count(file.extension))
            file.category = "Archives";
        else
            file.category = "Others";

        // Get file size safely
        error_code error;
        file.size = fs::file_size(filePath, error);

        if (error)
            file.size = 0;
    }
}

