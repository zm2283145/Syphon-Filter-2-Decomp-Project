#include "sf/recovered.h"

#include "sf/recovered.h"

/* ParticleGlassPoint: SYPHON.MAP name. Glass hit effect for object 'id': glass panes (class 38) get two puffs of
 * fine shards, anything else a burst of shards resting on the floor below (path floor, floor search 320 units higher
 * on levels 15-17, clamp near the level-10 water line) plus a sparkle when the object is breakable (flag 2). */
uint8_t *ParticleGlassPoint(int id, int32_t *pos)
{
    extern uint8_t *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern int16_t gSysInfo_a[] __asm__("gSysInfo");
    extern uint8_t *gLevData2;
    extern int32_t rand(void);
    extern int ParticleFindFloor_l(int y) __asm__("ParticleFindFloor");
    extern void ParticleInitEmitterPoint_l(int32_t *pos) __asm__("ParticleInitEmitterPoint");
    extern void ParticleInitAngle_l(int a, int b, int c) __asm__("ParticleInitAngle");
    extern void ParticleInitLifeColor_l(int life, int color) __asm__("ParticleInitLifeColor");
    extern void ParticleInitLifeColorFade_l(int life, int color) __asm__("ParticleInitLifeColorFade");
    extern void ParticleInitDirection_l(SfOffset4 *direction, int32_t spread, int32_t zero) __asm__("ParticleInitDirection");
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    extern void LevelGetPathInfo_l(int id, int *a, uint8_t **path) __asm__("LevelGetPathInfo");
    SfOffset4 dir = {0, 4096, 0, 0};
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *group;
    uint8_t *g2;
    uint8_t *path;
    int tmp;
    int floor;

    if (gameObjectsInfo_l[id * 76 + 42] == 38) {
        ParticleInitEmitterPoint_l(pos);
        ParticleInitAngle_l(512, 255, 255);
        ParticleInitLifeColor_l(12, 0x204080);
        particleInitFlag = 1281;
        ParticleInitDirection_l(&dir, 32767, 2);
        particleInitRadius = 4;
        group = ParticleStart(8, 7, 2);
        if (group) {
            *(int16_t *)(group + 38) = pos[1] - 16;
        }
        dir.word[1] = 8192;
        ParticleInitAngle_l(1365, 0, 255);
        ParticleInitLifeColor_l(7, 0x6080c0);
        ParticleInitDirection_l(&dir, 4095, 1);
        particleInitRadius = 5;
        group = ParticleStart(8, 7, 2);
        if (group) {
            group[44] = 3;
            *(int16_t *)(group + 38) = pos[1] - 16;
        }
    } else {
        path = 0;
        LevelGetPathInfo_l(id, &tmp, &path);
        if (path) {
            floor = *(int16_t *)(*(uint8_t **)(path + 4) + 10) + 32;
        } else if (gSysInfo_a[0] == 15 || gSysInfo_a[0] == 16 || gSysInfo_a[0] == 17) {
            floor = ParticleFindFloor_l(pos[1] - 320);
        } else {
            floor = ParticleFindFloor_l(pos[1]);
            if (gSysInfo_a[0] == 10 && !(*(int16_t *)(gLevData2 + 2) + 640 < pos[1])) {
                floor = pos[1] - 288;
            }
        }
        ParticleInitEmitterPoint_l(pos);
        ParticleInitAngle_l(512, 255, 255);
        ParticleInitLifeColor_l(12, 0xbf9f9f);
        particleInitFlag = 1409;
        ParticleInitDirection_l(&dir, 32767, 0);
        particleInitRadius = 8;
        group = ParticleStart(16, 7, 2);
        if (group) {
            *(int16_t *)(group + 38) = floor;
            *(int8_t *)(group + 46) = -15;
        }
        if (gobj[0] & 2) {
            ParticleInitAngle_l(1365, 0, 255);
            ParticleInitLifeColorFade_l(8, 0xffff);
            particleInitFlag = 1;
            ParticleInitDirection_l(&dir, 0xffff, 1);
            particleInitRadius = 3;
            g2 = ParticleStart((rand() & 15) + 15, 7, 2);
            if (g2) {
                *(int16_t *)(g2 + 36) = -5259;
                *(int16_t *)(g2 + 38) = floor;
            }
        }
    }
    return group;
}

