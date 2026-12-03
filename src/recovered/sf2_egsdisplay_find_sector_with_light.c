#include "sf/recovered.h"

int32_t EGSDisplayFindSectorWithLight(uint8_t *anim, int32_t light)
{
    extern uint16_t *EGSDisplayGetSectorLightArray(int32_t sector);
    int32_t sector = *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x20) | 0x80000000;
    uint16_t *lights;
    int32_t i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != 0) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}
