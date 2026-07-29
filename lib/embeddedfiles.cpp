#include "embeddedfiles.h"
#include "embedded_data.h"

bool EmbeddedFiles::getData(const std::string& virtualPath, const unsigned char** data, unsigned int* size)
{
    const EmbeddedData::Entry* e = EmbeddedData::find(virtualPath.c_str());
    if (!e)
        return false;
    *data = e->data;
    *size = e->size;
    return true;
}

bool EmbeddedFiles::hasData(const std::string& virtualPath)
{
    return EmbeddedData::find(virtualPath.c_str()) != nullptr;
}
