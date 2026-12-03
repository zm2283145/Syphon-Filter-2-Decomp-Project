#include "sf/recovered.h"

void NPCGrenadeLanded(uint8_t *grenade, int index)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern unsigned char npcGrenadeLandedCheck;
    extern int npcGetActive(int, int);
    extern void npcRequestKneelRelease(uint8_t *);
    uint8_t *pos;
    uint8_t *gobj;
    int id;
    int dist;
    if (npcGrenadeLandedCheck & (index + 1))
        return;
    pos = *(uint8_t **)(grenade + 12);
    id = npcGetActive(0, 5);
    while (id >= 0) {
        gobj = (uint8_t *)(*gGobjArrayFar)[id];
        if (*(short *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (*(int *)(*(uint8_t **)(gobj + 28) + 12) & 0x30)) {
            EGSGeometry_GetFuzzyDistancePoint2Point(*(const int32_t **)(gobj + 12), (const int32_t *)pos, (int32_t *)&dist);
            if (dist < 2560) {
                **(unsigned int **)(gobj + 28) = (**(unsigned int **)(gobj + 28) | 0x80000) & ~0x10000;
                npcRequestKneelRelease(gobj);
            }
        }
        id = npcGetActive(-1, 5);
    }
    npcGrenadeLandedCheck |= index + 1;
}

