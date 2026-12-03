#include "sf/recovered.h"

/* TerrainGetCollisionSector (SYPHON.MAP; gp refs gTerrSectorCount, gTerrSector). Picks the terrain sector a game
 * object collides with from its per-sector hit counts (+0x13D): the best and second-best sectors; when the second
 * has at least two hits and the object's position (root frame translation, Y negated) is outside the best
 * sector's XZ box, the previous sector (+0x1A0) or the second one is kept instead. Stores the sector index and
 * its data pointer (+0x1A4). Port of the SF3 main-b draft; the box pointers are computed before x/z are copied. */

int16_t TerrainGetCollisionSector(uint8_t *gobj)
{
    typedef struct SfTerrPoint { int32_t x, y, z; } SfTerrPoint;
    typedef struct SfTerrSectorRec {
        int32_t *data_00;
        uint8_t pad_04[0x3C];
    } SfTerrSectorRec;
    extern int32_t gTerrSectorCount;
    extern SfTerrSectorRec *gTerrSector;
    SfTerrPoint point;
    uint8_t *frame;
    uint8_t *counts;
    int32_t *box1;
    int32_t *box2;
    int16_t prev;
    int32_t i, c;
    int32_t best_count, second_count, best, second;
    int32_t x, z;
    uint8_t in1, in2;

    frame = *(uint8_t **)(*(uint8_t **)(gobj + 0x9C) + 0xC);
    prev = *(int16_t *)(gobj + 0x1A0);
    point.x = *(int32_t *)(frame + 0x14);
    point.y = *(int32_t *)(frame + 0x18);
    point.z = *(int32_t *)(frame + 0x1C);
    point.y = -point.y;
    best = -1;
    best_count = 0;
    second = -1;
    second_count = 0;
    counts = gobj + 0x13D;
    for (i = 0; i < gTerrSectorCount; i++) {
        c = counts[i];
        if (best_count < c) {
            second_count = best_count;
            second = best;
            best_count = c;
            best = i;
        } else if (second_count < c && second != best) {
            second_count = c;
            second = i;
        }
    }
    if (second_count >= 2 && second >= 0) {
        box1 = (int32_t *)gTerrSector[best].data_00[4];
        box2 = (int32_t *)gTerrSector[second].data_00[4];
        x = point.x;
        z = point.z;
        in1 = x >= box1[0] && x < box1[4] && z >= box1[2] && z < box1[6];
        in2 = x >= box2[0] && x < box2[4] && z >= box2[2] && z < box2[6];
        if (!in1) {
            if (counts[prev])
                best = prev;
            else if (in2 || second == prev)
                best = second;
        }
    }
    *(int16_t *)(gobj + 0x1A0) = best;
    if (best >= 0)
        *(int32_t **)(gobj + 0x1A4) = gTerrSector[best].data_00;
    else
        *(int32_t **)(gobj + 0x1A4) = 0;
    return best;
}

