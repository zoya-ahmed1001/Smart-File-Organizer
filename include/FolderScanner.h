#ifndef FOLDERSCANNER_H
#define FOLDERSCANNER_H

#include "FileInfo.h"
#include <string>
#include <vector>

std::vector<FileInfo> scanFolder(const std::string& folderPath);

#endif

