#pragma once
#include <string>

struct EmbeddedFiles {
    static bool getData(const std::string& virtualPath, const unsigned char** data, unsigned int* size);
    static bool hasData(const std::string& virtualPath);
};
