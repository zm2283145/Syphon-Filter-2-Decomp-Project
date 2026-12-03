#include "sf/recovered.h"

/* SysMovieInit: SYPHON.MAP name. Opens the current disc's key file (gCdKeyFile[gCurrentDisc[0]]), reads its HOG
 * directory and records the start/end CD sector of every movie (at most 27; 2336-byte XA sectors). Returns the
 * EGSFileOpen result, or 41 when no disc is selected. */
int SysMovieInit(void)
{
    typedef struct {
        int32_t pad0;
        int32_t count;
        int32_t table;
    } MovieFileHeader;
    extern int8_t gCurrentDisc[];
    extern char *gCdKeyFile[];
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    uint8_t buffer[2048];
    MovieFileHeader *header = (MovieFileHeader *)buffer;
    SfAddress file;
    int32_t result;
    int32_t base;
    int32_t *table;
    int32_t sector;
    int32_t offset;
    int i;

    if (gCurrentDisc[0] < 0)
        return 41;
    result = EGSFileOpen(gCdKeyFile[gCurrentDisc[0]], &file);
    if (result == 0) {
        base = CdPosToInt((const uint8_t *)file) + 1;
        EGSFileReadHogDirectory((SfFileSlot *)file, (SfHogSectorHeaderView *)header);
        gMovieCount = header->count;
        table = (int32_t *)((uint8_t *)header + header->table);
        if (gMovieCount >= 28)
            gMovieCount = 27;
        for (i = 0; i < gMovieCount; i++) {
            offset = table[i];
            sector = base + offset;
            gMovieStartSector[i] = sector;
            gMovieEndSector[i] = sector + ((uint32_t)((table[i + 1] - offset) * 2336 + 2047) >> 11);
        }
        EGSFileClose(&file);
        EGSMemFree((SfAddress)header);
    } else {
        gMovieCount = 0;
    }
    return result;
}



