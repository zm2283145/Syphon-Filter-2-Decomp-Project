#include "sf/recovered.h"

/* iDamageGasCloudCB: SYPHON.MAP name; gas cloud tick (radius damage shrinking with time, re-queued every 2-4 ticks), then clears the npcGrenadeLandedCheck bit for the owner. Ported from SF3 main-b. gcc-2.7.2-psx, --absolute-externs=npcGrenadeLandedCheck. */

void iDamageGasCloudCB(uint8_t *cloud_)
{
    typedef struct SfGasCloud {
        uint8_t opaque_00[0x10];
        int32_t owner_10;
        uint32_t time_14;
        int32_t damage_18;
        uint8_t opaque_1c[4];
        uint8_t landed_20;
    } SfGasCloud;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *gPlayerInfo2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern uint8_t npcGrenadeLandedCheck;
    extern void DamageRadius(int16_t owner, SfGasCloud *cloud, int32_t damage, int32_t inner, int32_t outer,
                             int32_t type, int32_t flags);
    extern int rand(void);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
#define cloud ((SfGasCloud *)cloud_)
    SfGasCloud *data = cloud;
    uint32_t ticks;
    int32_t radius;
    uint8_t flags;

    if (cloud->time_14) {
        radius = 384 - ((200 - cloud->time_14) * 3 >> 1);
        DamageRadius(cloud->owner_10, cloud, cloud->damage_18, radius, radius, 19, 1);
        ticks = rand() % 3 + 2;
        if (cloud->time_14 >= ticks) {
            cloud->time_14 -= ticks;
        } else {
            ticks = cloud->time_14;
            cloud->time_14 = 0;
        }
        SysExeTickQueueTimer(iDamageGasCloudCB, ticks, data);
    } else if (data->landed_20) {
        flags = npcGrenadeLandedCheck;
        if (data->owner_10 == *(int16_t *)(gPlayerInfo[0] + 2) ||
            (gMultiPlayerFlag_far[0] && data->owner_10 == *(int16_t *)(gPlayerInfo2[0] + 2)))
            npcGrenadeLandedCheck = flags & 0xFE;
        else
            npcGrenadeLandedCheck = flags & 0xFD;
    }
#undef cloud
}
