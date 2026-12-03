#include "sf/recovered.h"

/* iObjectFlashlightShow: SYPHON.MAP name. Sets the flashlight object's on bit (posting message 9/4 for type-64
 * objects, clearing the bit otherwise), adds its movement, resets its light offset (+224 of the movement info) to
 * (0, 0xE38E3, 0) and switches its light (gameObjectsInfo[id] +36) on. */
void iObjectFlashlightShow(uint8_t *obj)
{
    struct vec4 { int32_t x, y, z, w; };
    extern void MovementAddGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOn(void *light);
    struct vec4 v;

    if ((gameObjectsInfo + *(int16_t *)(obj + 2) * 76)[42] == 64) {
        obj[0] |= 1;
        SysPostMessage(9, 4, *(int16_t *)(obj + 2), *(int16_t *)(obj + 2), 0, 0, 0, 0);
    } else {
        obj[0] &= ~1;
    }
    MovementAddGobj(obj);
    v.z = 0;
    v.x = 0;
    v.y = 0xE38E3;
    *(struct vec4 *)(*(uint8_t **)(obj + 12) + 224) = v;
    EGSDisplayFlashlightOn(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}