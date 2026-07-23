#pragma once
#include <cstddef>

namespace EmbeddedFiles {
    const unsigned char* getData(const char* virtualPath, unsigned int* outSize = nullptr);
    bool hasFile(const char* virtualPath);
}
