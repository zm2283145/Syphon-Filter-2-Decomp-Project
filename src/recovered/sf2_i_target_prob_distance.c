#include "sf/recovered.h"

void iTargetProbDistance(uint8_t *gobj)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point_l(void *a, int32_t *b, int32_t *dist) __asm__("EGSGeometry_GetFuzzyXZDistancePoint2Point");
    uint8_t *target = *(uint8_t **)(gobj + 20);
    uint8_t *other = gGobjArray_l[*(int16_t *)target];
    int32_t pos[4];
    int32_t dist;
    int prob;

    if (gobj[38] == 2 && (other == *(uint8_t **)gPlayerInfo || other == *(uint8_t **)(gPlayerInfo + 1372))) {
        dist = *(int16_t *)(*(uint8_t **)(gobj + 28) + 14);
    } else if (other[38] == 2 && (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1372))) {
        dist = *(int16_t *)(*(uint8_t **)(other + 28) + 14);
    } else {
        int32_t *p = (int32_t *)*(uint8_t **)(*(uint8_t **)(other + 8) + 12);
        pos[0] = p[5];
        pos[1] = p[6];
        pos[2] = p[7];
        pos[1] = -pos[1];
        EGSGeometry_GetFuzzyXZDistancePoint2Point_l(*(void **)(gobj + 12), pos, &dist);
    }
    if (!gMultiPlayerFlag && dist < 192) {
        prob = 1000;
    } else {
        int range = **(int16_t **)(target + 28);
        if (gMultiPlayerFlag) {
            prob = (100 - (dist >> 5)) / 4;
        } else {
            prob = (range - dist) >> 5;
        }
    }
    *(int16_t *)(target + 32) = prob;
}
