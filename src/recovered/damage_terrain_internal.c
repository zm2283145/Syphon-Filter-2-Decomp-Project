#include "sf/recovered.h"

/* iDamageTerrain: SYPHON.MAP name by position (after DamageDeathCAS) with the SF2 callees ParticleGrenadeLauncher,
 * ParticleTearGasLauncher, ParticleTracer, iDamagePacketAlloc, ParticleDamageDelay and iDamageShowParticle (port of
 * the SF3 match without SF3's weapon-type-18 case; SF2's grenade/tear-gas launcher weapon types are 21 and 28). The packet view matches
 * damage_packet_alloc.c (byte +0x1C is the delay/used count). */

void iDamageTerrain(int32_t index, uint8_t *gobj, int32_t type, int32_t *point, int32_t unused, int32_t *dir, int32_t effect)
{
    extern short *ParticleGrenadeLauncher(int32_t index, int32_t *point);
    extern void ParticleTearGasLauncher(int32_t index, int32_t *point);
    extern void ParticleTracer(uint8_t *gobj, int32_t *point, int32_t c);
    extern SfDamageTerrainPacket *iDamagePacketAlloc(void);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *point);
    extern void iDamageShowParticle(int32_t index, int32_t b, int32_t effect, int32_t *point, int32_t *dir);
    SfDamageTerrainPacket *packet;

    if (type == 21) {
        ParticleGrenadeLauncher(index, point);
    } else if (type == 28) {
        ParticleTearGasLauncher(index, point);
    } else if (effect == 25) {
        ParticleTracer(gobj, point, 0);
    } else {
        packet = iDamagePacketAlloc();
        if (packet != 0 && index >= 0) {
            packet->delay_1c = ParticleDamageDelay(index, point) + 1;
            packet->pending = 0;
            packet->effect_18 = effect;
            packet->gobj_10 = -1;
            packet->index_14 = index;
            packet->x_00 = point[0];
            packet->y_08 = point[1];
            packet->z_04 = point[2];
            packet->dir_0a[0] = dir[0];
            packet->dir_0a[1] = dir[1];
            packet->dir_0a[2] = dir[2];
            ParticleTracer(gobj, point, 0);
        } else {
            iDamageShowParticle(index, 0, effect, point, dir);
        }
    }
}