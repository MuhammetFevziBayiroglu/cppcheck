#pragma once
#include <cstddef>
namespace EmbeddedData {
    struct Entry { const char* path; const unsigned char* data; unsigned int size; };
    const Entry* find(const char* path);
    const Entry* all();
    size_t count();
}
