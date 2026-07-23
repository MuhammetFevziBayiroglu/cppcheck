#include "embeddedfiles.h"
#include "embedded_data.h"

#include <cstring>

const unsigned char* EmbeddedFiles::getData(const char* virtualPath, unsigned int* outSize)
{
    const EmbeddedData::FileEntry* entry = EmbeddedData::find(virtualPath);
    if (!entry) {
        if (outSize)
            *outSize = 0;
        return nullptr;
    }
    if (outSize)
        *outSize = entry->size;
    return entry->data;
}

bool EmbeddedFiles::hasFile(const char* virtualPath)
{
    return EmbeddedData::find(virtualPath) != nullptr;
}
