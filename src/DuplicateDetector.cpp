#include "DuplicateDetector.h"
#include <unordered_map>
#include <cctype>
#include <string>

using namespace std;

// Check whether the hash is a valid 64-character SHA-256 hash.
static bool isValidSHA256(const string& hash)
{
    if (hash.length() != 64)
    {
        return false;
    }

    for (unsigned char character : hash)
    {
        if (!isxdigit(character))
        {
            return false;
        }
    }

    return true;
}

vector<vector<FileInfo>> findDuplicates(
    const vector<FileInfo>& files
)
{
    unordered_map<string, vector<FileInfo>> hashGroups;

    for (const auto& file : files)
    {
        if (!isValidSHA256(file.hash))
        {
            continue;
        }

        hashGroups[file.hash].push_back(file);
    }

    vector<vector<FileInfo>> duplicates;

    for (const auto& group : hashGroups)
    {
        if (group.second.size() > 1)
        {
            duplicates.push_back(group.second);
        }
    }

    return duplicates;
}
