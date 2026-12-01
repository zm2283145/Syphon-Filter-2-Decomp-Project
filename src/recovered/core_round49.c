#include "sf/recovered.h"

int32_t EGSFileOpen(const char *name, SfAddress *file)
{
    SfCdFileInfo entry;
    SfCdFileInfo *found;
    int32_t attempt;
    int32_t pause_status;
    uint32_t sector;
    int32_t result;

    if (!name || !file)
        return 1;
    if (gIsStreamingFlag == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status)
            return pause_status;
    }
    *file = FindFreeFile();
    if (!*file)
        return 3;
    attempt = 0;
    found = 0;
    while (!found && attempt++ < 5)
        found = EGSFileSearchCD(&entry, name);
    if (!found) {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(5);
        return 5;
    }
    if (entry.size) {
        sector = (uint32_t)CdPosToInt(entry.location.byte);
        *(SfCdLocation *)(uintptr_t)*file = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = entry.size;
        ((SfFileSlot *)(uintptr_t)*file)->word[2] =
            sector + ((entry.size + 2047u) >> 11) - 1u;
        *(SfCdLocation *)((uint8_t *)(uintptr_t)*file + 12) = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[4] = entry.size;
        result = fileSetCdLocation((SfFileSlot *)(uintptr_t)*file);
    } else {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(4);
        result = 4;
    }
    return result;
}
