#include "sf/recovered.h"

void NPCGenDispatch(uint16_t *msg)
{
    struct mat { int m[8]; };
    extern short generatorSlotID;
    extern uint8_t *genFar[] __asm__("generatorInfo+0");
    extern uint8_t *infoFar[] __asm__("gameObjectsInfo+0");
    extern uint8_t **gobjFar[] __asm__("gGobjArray+0");
    extern struct mat gEGSMathIdentityMatrix;
    extern void NPCDispatchInit(uint8_t *);
    extern void PlayerCASInit(uint8_t *, int);
    int id;
    uint8_t *info;
    uint8_t *g;
    uint8_t *gen;

    if (msg[0] != 2) {
        return;
    }
    id = *(int *)(msg + 4);
    if (generatorSlotID < 0) {
        generatorSlotID = id;
    }
    gen = genFar[0];
    if (!gen) {
        return;
    }
    info = (uint8_t *)(id * 76 + (int)infoFar[0]);
    *(int *)(info + 44) = 0;
    *(int *)info = **(uint8_t **)(gen + 12);
    *(struct mat *)(info + 4) = gEGSMathIdentityMatrix;
    g = gobjFar[0][id];
    NPCDispatchInit(g);
    PlayerCASInit(g, 0);
    **(int **)(g + 28) = 4;
    g[39] |= 2;
    (infoFar[0] + id * 76)[42] = 1;
}
