#include "sf/recovered.h"

/* Claude MAIN matcher round 7: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iMovementGobjUpdateExtendedBodyInfo: delegates object kinds 1-2 to iMovementGobjUpdateCollisionLowestFrame; for movement mode 6 it builds the Y-mirrored animation matrix, takes the Y-flipped animation box, expands it to eight box points and stores the lowest point as three halfwords at movement+264. Ported from the SF1 decomp (iMovementGobjUpdateExtendedBodyInfo, counterpart_matches.c) with SF2's kind byte (+38), mode (+258 == 6) and halfword output */
void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj)
{
    extern void iMovementGobjUpdateCollisionLowestFrame(uint8_t *gobj);
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfLowMatrix;
    typedef struct { int16_t x, y, z, w; } SfLowPoint;
    typedef struct { int32_t x, y, z, w; } SfLowVec;
    uint8_t *move = *(uint8_t **)(gobj + 12);
    SfLowVec lowest;
    struct { int32_t box[8]; SfLowPoint points[8]; } bp;
    SfLowMatrix m;
    SfLowMatrix *src;
    SfLowVec *low;
    int32_t *box;
    int32_t t;
    int32_t i;

    if ((uint8_t)(gobj[38] - 1) < 2) {
        iMovementGobjUpdateCollisionLowestFrame(gobj);
        return;
    }
    if (move[258] != 6) {
        return;
    }
    low = &lowest;
    src = *(SfLowMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    m.m[0] = src->m[0];
    m.m[1] = -src->m[1];
    m.m[2] = src->m[2];
    m.m[3] = -src->m[3];
    m.m[4] = src->m[4];
    m.m[5] = -src->m[5];
    m.m[6] = src->m[6];
    m.m[7] = -src->m[7];
    m.m[8] = src->m[8];
    m.t[0] = src->t[0];
    m.t[1] = -src->t[1];
    m.t[2] = src->t[2];
    box = bp.box;
    EGSAnimGetBox((void *)*(uint8_t **)(gobj + 8), 0, (void *)box);
    t = bp.box[1];
    bp.box[1] = -bp.box[5];
    bp.box[5] = -t;
    EGSGeometry_GetBoxPoints(box, (void *)bp.points, (void *)&m);
    lowest.x = bp.points[0].x;
    lowest.y = bp.points[0].y;
    lowest.z = bp.points[0].z;
    for (i = 1; i < 8; i++) {
        if ((bp.points + i)->y < low->y) {
            low->x = bp.points[i].x;
            low->y = bp.points[i].y;
            low->z = bp.points[i].z;
        }
    }
    *(int16_t *)(move + 264) = lowest.x;
    *(int16_t *)(move + 266) = lowest.y;
    *(int16_t *)(move + 268) = lowest.z;
}
