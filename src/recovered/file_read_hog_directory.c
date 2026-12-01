#include "sf/recovered.h"

int32_t EGSFileReadHogDirectory(SfFileSlot *file, SfHogSectorHeaderView *header)
{
    uint32_t read;
    if (EGSFileRead(file, header, 2048, &read) != 0)
        return 0;
    header->start_sector = CdPosToInt((const uint8_t *)file);
    header->tail_size_word = file->word[1];
    return 1;
}
