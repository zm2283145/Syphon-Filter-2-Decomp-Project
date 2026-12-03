#include "sf/recovered.h"

#include "sf/recovered.h"

/* ParticleShatter: SYPHON.MAP name. Bursts six glass shards from 'src' at 'pos' (emitter height clamped to player
 * 1's floor on level 9), each with a random horizontal direction from cosTable and a depth-based brightness; records
 * the first shard as glassBreakSoundPos. Returns the particle group. */
uint8_t *ParticleShatter(uint8_t *src, int32_t *pos)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern int16_t numActiveParticles;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern uint8_t *glassBreakSoundPos;
    extern uint8_t sf_particle_shatter_size_8011f838;
    extern int16_t cosTable[];
    extern int16_t gSysInfo;
    extern uint8_t *gPlayerInfo[];
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint_l(Vec3 *pos) __asm__("ParticleInitEmitterPoint");
    extern void ParticleInitAngle_l(int a, int b, int c) __asm__("ParticleInitAngle");
    extern void ParticleInitLifeColor_l(int life, int color) __asm__("ParticleInitLifeColor");
    extern void ParticleInitDirection_l(int32_t *direction, int32_t spread, int32_t zero) __asm__("ParticleInitDirection");
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *group = 0;
    uint8_t *p;
    Vec3 emit;
    Vec3 scr;
    int r;
    int flag;
    int c;
    int b;
    int x;

    if (numActiveParticles < 90) {
        emit.x = pos[0];
        emit.y = *(int16_t *)(src + 38);
        emit.z = pos[2];
        if (gSysInfo == 9 && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 12) + 262) < emit.y) {
            emit.y = *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 12) + 262);
        }
        ParticleInitEmitterPoint_l(&emit);
        ParticleInitAngle_l(1365, 3, 0);
        ParticleInitLifeColor_l(8, pos[8] & 0xffffff);
        if (*(uint32_t *)(src + 8) & 1) {
            flag = 545;
        } else {
            flag = 544;
        }
        if (*(uint32_t *)(src + 8) & 0x400) {
            flag |= 0x400;
        }
        particleInitFlag = flag;
        ParticleInitDirection_l(pos + 4, 2047, 0);
        particleInitRadius = src[43] >> 1;
        group = ParticleStart(6, 7, 2);
        if (group) {
            p = *(uint8_t **)group;
            group[46] = src[46];
            group[44] = 3;
            *(int16_t *)(group + 36) = 0;
            ParticleTransformWorldToScreen(pos, &scr);
            glassBreakSoundPos = p;
            sf_particle_shatter_size_8011f838 = src[43];
            while (p) {
                r = rand();
                x = cosTable[(r >> 7) & 31];
                *(int *)(p + 20) = 0;
                *(int *)(p + 16) = (int8_t)(x >> 8);
                *(int *)(p + 24) = -cosTable[((r + 1024) >> 7) & 31] >> 8;
                c = (scr.z >> 2) - (scr.z >> 4);
                b = *(int8_t *)(group + 46) - 16;
                c += b;
                if (c < 0) {
                    c = 0;
                }
                *(int16_t *)(p + 52) = c;
                p = *(uint8_t **)(p + 12);
            }
        }
    }
    return group;
}


