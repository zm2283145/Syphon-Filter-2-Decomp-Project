#include "sf/recovered.h"

/* iObjectSpecialLightCallback: SYPHON.MAP name (ported from the SF3 main-a match) (512 bytes in both games). Periodic timer callback of
 * a "special light" group: finds the closest (fuzzy XZ distance from the player's position) live object of the
 * group whose flag 0x40 is set, and when it differs from the current one asks the optional filter callback (+64),
 * calls the hide callback (+60) for the old object and the show callback (+56) for the new one. Re-queues itself
 * every 11 ticks. Field names are guesses. */
void iObjectSpecialLightCallback(void *group_)
{
    typedef struct {
        int32_t count;
        int32_t ids[12];
        int32_t current;
        void (*show)(uint8_t *gobj);
        void (*hide)(uint8_t *gobj);
        uint8_t (*filter)(uint8_t *gobj, int32_t current);
    } SpecialLightGroup;

    typedef struct { int32_t v[4]; } SpecialLightVec;
    SpecialLightGroup *group = group_;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int32_t id, int32_t *pos);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    int32_t best = -1;
    int32_t bestDist;
    int32_t i;
    int32_t n;
    uint8_t *gobj;
    int32_t pos[4];
    SpecialLightVec cam;
    int32_t dist;
    int32_t cur;

    if (group->count) {
        cam = *(SpecialLightVec *)*(uint8_t **)(gPlayerInfo + 12);
        bestDist = 0x7FFFFFFF;
        n = group->count;
        for (i = 0; i < n; i++) {
            gobj = gGobjArray_l[group->ids[i]];
            ObjectIDGetPosition((int16_t)group->ids[i], pos);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(cam.v, pos, &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (gobj[0] & 0x40) && dist < bestDist) {
                best = group->ids[i];
                bestDist = dist;
            }
        }
        if (best != -1 && (cur = group->current) != best) {
            if (group->filter == 0 || !group->filter(gGobjArray_l[best], cur)) {
                if (group->current != -1)
                    group->hide(gGobjArray_l[group->current]);
                group->current = best;
                group->show(gGobjArray_l[best]);
            }
        }
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 11, group);
    }
}