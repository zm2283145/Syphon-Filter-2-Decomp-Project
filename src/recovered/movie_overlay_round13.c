#include "sf/recovered.h"

int32_t MovieSetDoubleDecodeBuffers(uint8_t requested)
{
    extern int32_t gNumDecodingBuffers;

    if (requested == 1) {
        gNumDecodingBuffers = 2;
    } else {
        gNumDecodingBuffers = 1;
    }
    return 1;
}
