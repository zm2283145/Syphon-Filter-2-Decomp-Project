#include "sf/recovered.h"

SfAddress ObjectBeamGetLensFlareSourceObject(int16_t *beam)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    extern uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source);
    int32_t source = *(int32_t *)((uint32_t)(beam[1] * 76) + (uint32_t)gameObjectsInfoFar[0] + 0x30);
    if (source == -1)
        return 0;
    if (!ObjectBeamSourceCanHaveLensFlare(source))
        return 0;
    return gGobjArrayFar[0][source];
}
