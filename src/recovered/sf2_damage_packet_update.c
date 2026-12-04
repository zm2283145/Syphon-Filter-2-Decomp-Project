#include "sf/recovered.h"

/* DamagePacketUpdate: SYPHON.MAP name (ported from the SF3 main-a match; after iDamagePacketFree, same size 560, same call sequence iDamageShowParticle / DamageGobjCAS2 / iDamagePacketFree). Walks the 32-byte damage packet list (16 = end), fires each packet when its timer reaches zero (particle when no target, else DamageGobjCAS2 for live/player targets), repeats up to 15 times via a 4-bit counter at bit 17 of the word at +0x1C. */

void DamagePacketUpdate(void)
{
    typedef struct SfDamagePacket {
        int32_t x_00;
        int32_t z_04;
        int16_t y_08;
        int16_t dir_0a[3];
        int16_t target_10;
        int16_t part_12;
        int16_t owner_14;
        int16_t type_16;
        int32_t damage_18;
        uint8_t timer_1c;
        uint8_t next_1d;
        uint16_t flag_1e : 1;
        uint32_t repeat : 4;
    } SfDamagePacket;

    typedef struct SfDamageVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDamageVec;
    extern SfDamagePacket damagePacketList[];
    extern uint8_t damagePacketListStart;
    extern uint8_t *gPlayerInfo;
    extern void iDamageShowParticle(int32_t owner, int32_t a, int32_t damage, SfDamageVec *pos, SfDamageVec *dir);
    extern void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag,
                               SfDamageVec *pos, SfDamageVec *dir);
    extern void iDamagePacketFree(SfDamagePacket *packet, int32_t index);
    extern uint8_t *sf_gPlayer2Info;
    SfDamageVec pos;
    SfDamageVec dir;
    int32_t prev = 16;
    int32_t index = damagePacketListStart;

    while (index != 16) {
        SfDamagePacket *packet = &damagePacketList[index];

        if (--packet->timer_1c == 0) {
            int32_t target;

            pos.x = packet->x_00;
            pos.y = packet->y_08;
            pos.z = packet->z_04;
            dir.x = packet->dir_0a[0];
            dir.y = packet->dir_0a[1];
            dir.z = packet->dir_0a[2];
            target = packet->target_10;
            if (target < 0) {
                iDamageShowParticle(packet->owner_14, 0, packet->damage_18, &pos, &dir);
            } else {
                uint8_t *gobj = (uint8_t *)gGobjArray[target];

                if (**(int32_t **)(gobj + 8) != 0 || target == *(int16_t *)(gPlayerInfo + 2)
                    || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info + 2))) {
                    if (gobj[38] != 2 || (**(uint32_t **)(gobj + 28) & 0x80)) {
                        DamageGobjCAS2(packet->target_10, packet->owner_14, packet->type_16, packet->part_12,
                                       packet->damage_18, packet->flag_1e, &pos, &dir);
                    }
                }
            }
            if (packet->repeat > 0) {
                packet->timer_1c = 3;
                packet->repeat--;
            } else {
                iDamagePacketFree(packet, prev);
            }
        } else {
            prev = index;
        }
        index = packet->next_1d;
    }
}