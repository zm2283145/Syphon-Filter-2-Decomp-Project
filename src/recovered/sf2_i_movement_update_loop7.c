#include "sf/recovered.h"

void iMovementUpdateLoop7(void)
{
    extern uint8_t *mMovementList;
    extern void MovementRemoveGobj(uint8_t *);
    uint8_t *m = mMovementList;
    uint8_t *data;
    uint8_t *next;
    while (m) {
        data = *(uint8_t **)(m + 12);
        next = *(uint8_t **)(data + 396);
        if (data[259]) {
            if ((unsigned char)movementGobjIsStopMovingAndRotating(m) && !(unsigned char)imovementGobjIsFrozen(m, data))
                data[260]++;
            else
                data[260] = 0;
            if (data[260] >= data[259])
                MovementRemoveGobj(m);
        }
        m = next;
    }
}
