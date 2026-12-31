
#ifndef SUBFOLDERMANAGER_H
#define SUBFOLDERMANAGER_H

#include "FileInfo.h"
#include <string>
#include <vector>

// Generate destination paths and create required directories.
std::vector<std::string> createDestinationPaths(
    const std::vector<FileInfo>& files,
    const std::string& selectedFolder
);

#endif
