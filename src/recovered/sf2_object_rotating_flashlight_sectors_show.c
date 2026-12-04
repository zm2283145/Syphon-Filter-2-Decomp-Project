#include "sf/recovered.h"

/* ObjectRotatingFlashlightSectorsShow: SYPHON.MAP name (ported from the SF3 main-a match) (iObjectFlashlightHide,
 * ObjectRotatingFlashlightSectorsShow, iObjectFlashlightSectorsShow in both games; 164 bytes in both). Lights every
 * sector of room 'room' (gLevData + room * 16 + 144, up to 14 entries, 255 ends, 254 skipped) for 'camera' and returns
 * the current sector of player 1's camera (+416). The first argument is unused. */
int32_t ObjectRotatingFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int32_t room)
{
    extern uint8_t *gLevData;
    extern struct { uint8_t pad[224]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;
    int end;

    i = 0;
    end = 255;
loop:
    {
        int sector = *list;
        if (sector == end || i == 14)
            goto done;
        if (sector != 254)
            EGSDisplayFlashlightSector(camera, sector, 1);
        list++;
        i++;
        goto loop;
    }
done:
    return *(int16_t *)(*gPlayerInfo.camera + 416);
}