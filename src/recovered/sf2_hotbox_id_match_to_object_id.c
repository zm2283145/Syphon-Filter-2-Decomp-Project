/* HotboxIDMatchToObjectID: SF3 port (relocation-masked match). Searches the
 * camera sector and its neighbour list in single player, or every cached terrain
 * sector in multiplayer, for a rotated box of type 1 whose object is `object`,
 * and stores the box id (flags >> 20) in *out. */
void HotboxIDMatchToObjectID(int32_t object, int32_t *out)
{
    typedef struct SfHotboxRotBox {
        uint32_t flags_00;
        uint8_t pad_04[0x40];
        int32_t object_44;
    } SfHotboxRotBox;
    extern uint8_t *gLevData;
    extern uint8_t **gPlayerCameraF8;
    extern uint8_t *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *sector, uint32_t *count, SfHotboxRotBox **list);
    extern int32_t TerrainSectorIsCached(int32_t sector);
    /* Retail keeps the completed sector record address in v1 for the pointer load. */
#define hotboxSectorData(sector) ({ \
        uintptr_t offset = (uint32_t)(sector) << 6; \
        register uintptr_t base __asm__("$3") = (uintptr_t)gTerrSector; \
        base += offset; \
        __asm__("" : "=r"(base) : "0"(base)); \
        *(uint8_t **)base; })
    uint8_t *neighbours;
    uint8_t *entry;
    int32_t sector;
    int32_t current;
    int32_t i;
    uint32_t j;
    uint32_t count;
    SfHotboxRotBox *box;
    uint32_t flags;

    i = 0;
    neighbours = gLevData + 108;
    *out = -1;
    if (!gMultiPlayerFlag) {
        current = *(int16_t *)(*gPlayerCameraF8 + 416);
    } else {
        current = -1;
    }
    if (current != -1) {
        entry = (uint8_t *)(current * 16 + (uintptr_t)neighbours) + 36;
        do {
            sector = entry[i];
            if (sector != -1) {
                if (sector == 255 || i == 14) {
                    sector = *(int16_t *)(*gPlayerCameraF8 + 416);
                }
                if (sector != 254) {
                    EGSDisplayGetSectorRotBoxList(hotboxSectorData(sector), &count, &box);
                    for (j = 0; j < count; j++) {
                        flags = box[j].flags_00;
                        if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                            *out = (int32_t)flags >> 20;
                            return;
                        }
                    }
                }
            }
            i++;
        } while (sector != *(int16_t *)(*gPlayerCameraF8 + 416));
        return;
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        if (TerrainSectorIsCached(i)) {
            EGSDisplayGetSectorRotBoxList(hotboxSectorData(i), &count, &box);
            for (j = 0; j < count; j++) {
                flags = box[j].flags_00;
                if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                    *out = (int32_t)flags >> 20;
                    return;
                }
            }
        }
    }
#undef hotboxSectorData
}
