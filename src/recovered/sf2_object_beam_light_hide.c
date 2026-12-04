#include "sf/recovered.h"

/* ObjectBeamLightHide: SYPHON.MAP name (port of SF3 main-a). Turns a lit beam light (beam params +4 bit 16) off when
 * the beam object is dead or its switch object (info +72) is not an active object with health left: hides it in the
 * source object's sectors, disables the display flashlight and clears the lit bit. When the beam object is dead but
 * the switch object is alive, the light is handed to the switch object (ObjectBeamLightShow). */
void ObjectBeamLightHide(uint8_t *gobj)
{
    extern void ObjectBeamLightShow(uint8_t *gobj);
    extern void EGSDisplayFlashlightOff(int32_t light);
    /* Retail passes the source object as a second argument (a1); the matched definition only reads the first. */
    extern void ObjectFlashlightSectorsHide(int32_t light, uint8_t *gobj);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = (uint8_t *)gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = 0;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = (uint8_t *)gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = 0;
    if (beam != 0 && (*(uint32_t *)(beam + 4) & 0x10000)) {
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 || other == 0 || !(other[0] & 0x40)
            || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0) {
            if (source != 0)
                ObjectFlashlightSectorsHide(*(int32_t *)beam, source);
            EGSDisplayFlashlightOff(*(int32_t *)beam);
            *(uint32_t *)(beam + 4) &= ~0x10000;
        }
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 && other != 0 && (other[0] & 0x40)
            && *(int16_t *)(*(uint8_t **)(other + 24) + 8) > 0)
            ObjectBeamLightShow(other);
    }
}
