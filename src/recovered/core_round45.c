#include "sf/recovered.h"

void FileCloseFog(void)
{
    if (gFogHeader) {
        EGSFileClose(&gFogFilePtr);
        gFogHeader = 0;
    }
}

uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size)
{
    if (!file || !size)
        return 1;
    if (*(const int32_t *)(file + 8) < 0)
        *size = *(const uint32_t *)(file + 4);
    else
        *size = ((*(const uint32_t *)(file + 4) + 2047u) >> 11) << 11;
    return 0;
}
