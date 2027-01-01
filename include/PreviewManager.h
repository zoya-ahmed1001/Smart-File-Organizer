
#ifndef PREVIEWMANAGER_H
#define PREVIEWMANAGER_H

#include "FileInfo.h"
#include <string>
#include <vector>

// Display the proposed source and destination paths.
void displayPreview(
    const std::vector<FileInfo>& files,
    const std::vector<std::string>& destinationPaths
);

#endif
