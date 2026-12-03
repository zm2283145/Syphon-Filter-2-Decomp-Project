#include "sf/recovered.h"

/* OBJ_EFX3.BNR (DLF.RFF object-behaviour module) recovered by agent ovl-a.
 * AUTHORED name: the module's single entry routine has no SYPHON.MAP symbol. */

void OBJ_EFX3_Dispatch(uint16_t *message)
{
    extern SfAddress *gGobjArray;
    extern void ObjectIDGetPosition(int32_t index, int32_t *out);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t a, int32_t b,
                             int32_t c, int32_t d, int32_t e);
    int32_t position[4];
    int32_t type = message[0];
    int32_t id = *(int32_t *)(message + 4);
    if (type == 16 || type == 18) {
        ObjectIDGetPosition((int16_t)id, position);
        ParticleFire(-1, position, 5120, 0x20303C, 100, 0, 100);
        ((uint8_t *)(uintptr_t)gGobjArray[id])[39] |= 2;
    } else if (type == 2) {
        int32_t offset = (int16_t)id * 76;
        (gameObjectsInfo + offset)[39] = 0;
    }
}
