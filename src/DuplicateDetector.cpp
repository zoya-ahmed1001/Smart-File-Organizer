#include "DuplicateDetector.h"
#include <unordered_map>

std::vector<std::vector<FileInfo>> findDuplicates(
    const std::vector<FileInfo>& files
) {
    std::unordered_map<std::string, std::vector<FileInfo>> hashGroups;

    for (const auto& file : files) {
        if (file.hash.empty()) {
            continue;
        }

        hashGroups[file.hash].push_back(file);
    }

    std::vector<std::vector<FileInfo>> duplicates;

    for (const auto& group : hashGroups) {
        if (group.second.size() > 1) {
            duplicates.push_back(group.second);
        }
    }

    return duplicates;
}
