#include "sf/recovered.h"

void iMovementUpdateLoop3_2(void)
{
    extern uint8_t *mMovementList;
    extern int gGravFar[] __asm__("gPhysicsGravityAcceleration");
    extern void PhysicsGobjUpdate(uint8_t *);
    uint8_t *g = mMovementList;

    if (!g)
        return;
loop:
    {
        uint8_t *m = *(uint8_t **)(g + 12);
        uint8_t *next = *(uint8_t **)(m + 396);
        if (*(int *)(m + 388) == 0) {
            uint8_t *x = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(g + 8) + 12) + 32);
            int v = 0;
            if (x) {
                v = *(int *)(x + 32);
            }
            if (v) {
                goto skip;
            }
        }
        if (*(int *)(m + 348) == 0) {
            if (*(int *)(m + 260) & 0x200) {
                if (*(int *)(m + 352) == 0 || ((*(uint8_t **)(g + 8))[10] & 2)) {
                    *(int *)(*(uint8_t **)(g + 12) + 112) += gGravFar[0];
                    *(int *)(*(uint8_t **)(g + 12) + 116) += gGravFar[1];
                    *(int *)(*(uint8_t **)(g + 12) + 120) += gGravFar[2];
                }
            }
        } else {
            PhysicsGobjUpdate(g);
        }
    skip:
        g = next;
    }
    if (g)
        goto loop;
}

