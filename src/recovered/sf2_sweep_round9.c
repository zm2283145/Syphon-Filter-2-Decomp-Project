#include "sf/recovered.h"

/* Bulk sweep round 9: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* egsDisplaySetupDamage: SYPHON.MAP name. Builds the zero-terminated damage-polygon list for id in the scratchpad from the object table (+16) or the table of a camera watching that id. */
void egsDisplaySetupDamage(uint8_t *obj, int32_t id)
{
    extern uint16_t gCameraID;

    typedef struct { uint8_t pad[156]; int32_t id; uint8_t pad2[148]; uint8_t damage[172]; } SfCam;
    extern SfCam sCams[] __asm__("gCameraArray");
    uint32_t *out = (uint32_t *)0x1F8000C0;
    int32_t i;
    int32_t j;
    int32_t n;
    uint8_t *list = *(uint8_t **)(obj + 16);
    uint8_t *e;
    SfCam *cam;

    for (i = 0; i < gCameraID; i++) {
        cam = &sCams[i];
        if (id == cam->id)
            list = cam->damage;
    }
    if (list != 0) {
        for (i = 0; i < *(int32_t *)list; i++) {
            e = *(uint8_t **)(list + 4) + i * 60;
            if (*(int32_t *)e == id) {
                n = *(int32_t *)(e + 12);
                for (j = 0; j < n; j++)
                    *out++ = ((uint32_t *)(e + 16))[j];
                break;
            }
        }
    }
    *out = 0;
}

/* LOSSortHits: Recomputes each LOS hit depth, drops hits nearer than the D_8011F1C4 minimum, adjusts object hits from their gobj and bubble-sorts the kept hits by depth. */
void LOSSortHits(void)
{
    typedef struct SfLosHit {
        uint32_t pad_00;
        uint32_t z;
        int32_t type;
        uint8_t pad_0c[20];
        int32_t point[3];
        uint8_t pad_2c[28];
        uint8_t *owner;
        uint8_t pad_4c[4];
    } SfLosHit;
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
    extern SfLosHit *losHitsSorted[];
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t D_8011F1C4;
    extern uint8_t gEGSIdentityMatrix[];
    extern void LOSSetupGTE(void *matrix);
    extern uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    SfLosHit *hit;
    SfLosHit *a;
    SfLosHit *b;
    uint8_t *runtime;
    int32_t *t;
    uint32_t i;
    uint32_t swapped;
    uint8_t is_object;

    sfLosSortedCount = 0;
    LOSSetupGTE(gEGSIdentityMatrix);
    for (i = 0; i < losHitCount; i++) {
        hit = &losHitArray[i];
        is_object = (uint32_t)(hit->type - 1) < 2;
        hit->z = LOSCalculateZ(hit->point[0], hit->point[1], hit->point[2]);
        if (D_8011F1C4 != 0 && (hit->type != 0 ? hit->z + 27 : hit->z) < D_8011F1C4)
            continue;
        if (is_object) {
            runtime = gGobjArray[*(uint16_t *)(hit->owner + 20) & 0x3FF];
            if (runtime != 0) {
                if ((uint32_t)(runtime[38] - 1) < 2) {
                    t = (int32_t *)(*(uint8_t **)(*(uint8_t **)(runtime + 8) + 12) + 20);
                    hit->z = LOSCalculateZ(t[0], -t[1], t[2]);
                } else if (hit->z > 32) {
                    hit->z -= 32;
                }
            }
        }
        if (hit->z != 0)
            losHitsSorted[sfLosSortedCount++] = &losHitArray[i];
    }
    if (sfLosSortedCount < 2)
        return;
    swapped = sfLosSortedCount;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < sfLosSortedCount - 1; i++) {
            a = losHitsSorted[i];
            b = losHitsSorted[i + 1];
            if (a->z > b->z) {
                swapped++;
                losHitsSorted[i] = b;
                losHitsSorted[i + 1] = a;
            }
        }
    }
}
