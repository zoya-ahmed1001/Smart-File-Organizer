#ifndef FILEORGANIZER_H
#define FILEORGANIZER_H

#include "FileInfo.h"
#include <string>
#include <vector>

struct OrganizationResult {
    std::string sourcePath;
    std::string destinationPath;
    std::string status;
    std::string reason;
};

std::vector<OrganizationResult> organizeFiles(
    const std::vector<FileInfo>& files,
    const std::vector<std::string>& destinationPaths,
    bool confirmed
);

#endif
