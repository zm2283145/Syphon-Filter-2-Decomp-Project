#include "sf/recovered.h"

int32_t EGSFileRewind(SfFileSlot *file)
{
    if (!file)
        return 1;
    if ((int32_t)file->word[2] < 0)
        return 4;
    if (gIsStreamingFlag == 1)
        EGSFileStreamPause(0);
    *(SfCdLocation *)((uint8_t *)file + 12) = *(const SfCdLocation *)file;
    file->word[4] = file->word[1];
    return fileSetCdLocation(file);
}

void fileCallErrorCallback(int32_t error)
{
    if (gFileErrorCallback)
        gFileErrorCallback(error);
}
