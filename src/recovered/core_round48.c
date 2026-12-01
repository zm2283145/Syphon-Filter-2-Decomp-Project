#include "sf/recovered.h"

int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read)
{
    uint32_t sectors;
    uint32_t requested;
    uint32_t rounded;
    int32_t attempt;
    int32_t status;
    int32_t pause_status;
    register int32_t result __asm__("$2");

    if (!file || !buffer || ((int32_t)file->word[2] >= 0 && size < 2048) || !read) {
        /* Preserve the original guest-memory write, even for a null output. */
        *read = 0;
        return 1;
    }
    if (!file->word[4]) {
        *read = 0;
        return 0;
    }
    if (gIsStreamingFlag == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status) {
            *read = 0;
            return pause_status;
        }
    }
    requested = size >> 11;
    rounded = requested << 11;
    if (file->word[4] >= rounded) {
        sectors = requested;
        *read = rounded;
    } else {
        sectors = (file->word[4] + 2047u) >> 11;
        *read = file->word[4];
    }
    attempt = 0;
    status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status) {
            CdRead(sectors, buffer, 128);
            status = CdReadSync(0, 0) != -1;
        }
    }
    if (status) {
        CdIntToPos((int32_t)((uint32_t)CdPosToInt(
            (const uint8_t *)file + 12) + sectors),
            (uint8_t *)file + 12);
        file->word[4] -= *read;
        result = 0;
    } else {
        *read = 0;
        fileCallErrorCallback(36);
        result = 36;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}
