
#ifndef FILEINFO_H
#define FILEINFO_H

#include <string>
#include <cstdint>

struct FileInfo {
    std::string path;
    std::string name;
    std::string extension;
    std::uintmax_t size = 0;
    std::string category;
    std::string hash;
};

#endif
