#include "sf/recovered.h"

void NPCChangingTarget(int id, int target, int previous)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *ai = *(uint8_t **)(gobj + 28);
    if (ai && (*(int *)ai & 0x80) && target != previous) {
        uint8_t *state = *(uint8_t **)(ai + 8);
        if (target == (*(unsigned short *)(state + 44) & 0x7fff)) {
            if (previous < 0 || (unsigned char)(((uint8_t *)gGobjArray[previous])[38] - 1) < 2)
                *(short *)(state + 44) = previous;
        }
        ResetProbTimers(*(uint8_t **)(gobj + 20));
        **(int **)(gobj + 20) &= ~0x20000;
    }
}
