#include "sf/recovered.h"

int iObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int room, unsigned char once)
{
    struct act { int count; uint8_t **objs; };
    extern uint8_t *gLevData;
    extern struct act *objActivationList;
    extern struct { uint8_t pad[224]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;

    for (i = 0; ; list++, i++) {
        int sector = *list;
        if (sector == 255 || i == 14) {
            break;
        }
        if (sector != 254) {
            struct act *a = &objActivationList[sector];
            int j;
            for (j = 0; j < a->count; j++) {
                if (*(short *)(*(uint8_t **)(a->objs[j] + 52) + 2) == *(short *)(obj + 2)) {
                    EGSDisplayFlashlightSector(camera, sector, 1);
                    if (!once) {
                        return sector;
                    }
                    break;
                }
            }
        }
    }
    return *(short *)(*gPlayerInfo.camera + 416);
}
