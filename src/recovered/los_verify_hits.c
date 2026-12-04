#include "sf/recovered.h"

/* LOSVerifyHits (SYPHON.MAP name by position: prototype 0x80098F6C, 484 bytes, between LOSSortHits and
 * AnimFaceCalculateUnitNormal; SF3 split it and calls the front part LOSProcessHits). Sorts the hits, copies the
 * nearest one in front of the end point into the LOS request (distance, face, point, normal), then walks the sorted
 * hits: the first one past the end point or not a window (type 2) becomes losBlocker; windows closer than end+20 are
 * listed in losWindowHits / losWindowArray (gobj), at most 7. The sorted-array alias makes retail's reload of the
 * first hit. losWindowArray is the MAP name by position. */

void LOSVerifyHits(void *request)
{
    typedef struct SfLosVec { int32_t x, y, z, w; } SfLosVec;
    typedef struct SfLosFace { int32_t w[5]; } SfLosFace;
    typedef struct SfLosHit {
        uint8_t *gobj_00;
        uint32_t distance_04;
        int32_t type_08;
        uint8_t pad_0c[4];
        SfLosVec normal_10;
        SfLosVec point_20;
        uint8_t pad_30[0x18];
        uint8_t *anim_48;
        SfLosFace *face_4c;
    } SfLosHit;
    typedef struct SfLosRequest {
        uint8_t pad_00[0xE8];
        uint32_t distance_e8;
        uint8_t hit_ec;
        uint8_t pad_ed[3];
        SfLosVec point_f0;
        SfLosVec normal_100;
        SfLosFace face_110;
    } SfLosRequest;
    SfLosRequest *los = (SfLosRequest *)request;
    extern uint32_t losWindowCount;
    extern uint32_t losSortedCount;
    extern int16_t losEndPointZ;
    extern SfLosHit *losHitsSorted[];
    extern SfLosHit *losBlocker;
    extern SfLosHit *losWindowHits[];
    extern uint8_t *losWindowArray[];
    extern void LOSSortHits(void *los);
    SfLosHit *hit;
    uint32_t i;
    int32_t id;

    losWindowCount = 0;
    LOSSortHits(los);
    if (losSortedCount && losHitsSorted[0]->distance_04 < losEndPointZ) {
        extern SfLosHit *sorted_hits[] __asm__("losHitsSorted");
        SfLosHit *first = sorted_hits[0];

        los->hit_ec = 1;
        los->distance_e8 = first->distance_04;
        los->face_110 = *first->face_4c;
        los->point_f0 = first->point_20;
        los->normal_100 = first->normal_10;
    }
    for (i = 0; i < losSortedCount; i++) {
        hit = losHitsSorted[i];
        if (hit->distance_04 > losEndPointZ || hit->type_08 != 2) {
            losBlocker = hit;
            return;
        }
        if (hit->distance_04 < losEndPointZ + 20) {
            id = hit ? (*(uint16_t *)(hit->anim_48 + 20) & 0x3FF) : -1;
            if (losWindowCount >= 7)
                return;
            losWindowHits[losWindowCount] = hit;
            losWindowArray[losWindowCount++] = (uint8_t *)gGobjArray[id];
        }
    }
}
