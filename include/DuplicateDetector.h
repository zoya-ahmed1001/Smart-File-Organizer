#ifndef DUPLICATEDETECTOR_H
#define DUPLICATEDETECTOR_H

#include "FileInfo.h"
#include <vector>
#include <string>

std::vector<std::vector<FileInfo>> findDuplicates(
    const std::vector<FileInfo>& files
);

#endif
