#include "sf/recovered.h"

#include "sf/recovered.h"

/* ObjectBeamSetFlashlightParams: SYPHON.MAP name. Sets the beam light's display-flashlight parameters for the lit
 * (220, 13) or unlit (200, 14) state. */
void ObjectBeamSetFlashlightParams(uint8_t *gobj, int on)
{
    if (on == 1) {
        EGSDisplayFlashlightParams(**(uint32_t ***)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36), 220, 13, 3);
    } else {
        EGSDisplayFlashlightParams(**(uint32_t ***)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36), 200, 14, 3);
    }
}

