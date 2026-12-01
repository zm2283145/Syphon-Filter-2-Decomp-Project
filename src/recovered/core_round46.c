#include "sf/recovered.h"

int32_t EGSFileClose(SfAddress *file)
{
    if (!file || !*file)
        return 1;
    if (gIsStreamingFlag == 1 && *file == gStreamFilePointer)
        EGSFileStreamPause(1);
    ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
    *file = 0;
    return 0;
}

SfAddress FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!sf2_files_initialized) {
        sf2_files_initialized = 1;
        marker = 0xcacacacau;
        __asm__("" : "=r"(marker) : "0"(marker));
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)gFileArray + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (gFileArray[i].word[1] == 0xcacacacau) {
            gFileArray[i].word[1] = 0;
            return (SfAddress)(uintptr_t)&gFileArray[i];
        }
    }
    return 0;
}
