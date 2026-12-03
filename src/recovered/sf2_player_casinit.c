#include "sf/recovered.h"

void PlayerCASInit(uint8_t *gobj, int mode)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *gCASActionData;
    extern uint8_t *gCASAnimDataList[];
    extern void CASInit(int, uint8_t *, uint8_t *, int);
    extern void CASReset(int);
    if (!*(uint8_t **)(gobj + 16))
        CASInit(*(short *)(gobj + 2), gCASActionData, gCASAnimDataList[0], 20);
    else
        CASReset(*(short *)(gobj + 2));
    (*(uint8_t **)(gobj + 16))[12] = 1;
    if (mode == 2)
        (*(uint8_t **)(gobj + 16))[13] = 3;
    else if (mode == 1 || mode == 4
             || (mode == 0 && gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj
                 && (*(int *)(*(uint8_t **)(gobj + 28) + 4) & 0x8000)))
        (*(uint8_t **)(gobj + 16))[13] = 2;
    else if (mode == 0)
        (*(uint8_t **)(gobj + 16))[13] = 1;
}
