#include "sf/recovered.h"

void iMovementGobjUpdateRotation(uint8_t *movement, uint8_t *data)
{
    extern void iMovementGobjUpdateParentChildRotation(uint8_t *);
    extern void MovementGobjUpdateVelocity(uint8_t *, int, int);
    extern void MovementGobjUpdatePosition(uint8_t *, int, int);
    extern void EGSFrameSetRotationYXZ(int, int, uint8_t *);
    uint8_t *parent = *(uint8_t **)(*(uint8_t **)(movement + 12) + 388);
    if (parent) {
        if (*(int *)(*(uint8_t **)(parent + 12) + 260) & 0x1000)
            iMovementGobjUpdateRotation(parent, *(uint8_t **)(parent + 12));
        iMovementGobjUpdateParentChildRotation(movement);
    }
    if (*(int *)(data + 260) & 0x800)
        return;
    if (!(unsigned char)imovementGobjIsFrozen(movement, data)) {
        MovementGobjUpdateVelocity(movement, 0, 1);
        MovementGobjUpdatePosition(movement, 0, 1);
        *(int *)(data + 260) |= 0x800;
    } else {
        MovementBasicInfoReset((uint32_t *)(data + 128), 0);
        EGSFrameSetRotationYXZ(*(int *)(*(uint8_t **)(movement + 8) + 12), 0, *(uint8_t **)(movement + 12) + 128);
        *(int *)(data + 260) &= ~0x800;
    }
}
