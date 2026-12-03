#include "sf/recovered.h"

/* iObjectFlashlightHide: SYPHON.MAP name. Clears the flashlight object's on bit, removes its movement and switches its
 * light (gameObjectsInfo[id] +36) off. */
void iObjectFlashlightHide(uint8_t *obj)
{
    extern void MovementRemoveGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOff(void *light);

    obj[0] &= ~1;
    MovementRemoveGobj(obj);
    EGSDisplayFlashlightOff(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}