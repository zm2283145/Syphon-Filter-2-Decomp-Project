#include "sf/recovered.h"

/* ParticleHitFlakJacket: spark burst off a hit object's flak jacket along the impact normal (skipped for a player whose +0x204 scope flag is set): emitter point offset by the normal, side offset from EGSDisplayHMDSortOffset for live objects, biased by the player view facing, then ParticleStart(8, 7, 1) and, when bit 1 of the object's tagged flag array is set and chain >= 0, a dust burst ParticleStart(6, 7, 2). The register-asm hint on gobj ($16) emits no instruction; it fixes the s0/s1 order of gobj and pos/group */
uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct { int32_t x, y, z, pad; } FlakVec;
    extern uint8_t **flak_gobjs[] __asm__("gGobjArray");
    extern uint8_t *flak_p1[] __asm__("gPlayerInfo");
    extern uint8_t *flak_p2[] __asm__("sf_gPlayer2Info");
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern void ParticleInitDirection(SfOffset4 *direction, int32_t spread, int32_t zero);
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 31;
            return bits[word] & (1 << shift);
        }
    }
    FlakVec at;
    FlakVec n;
    FlakVec view;
    register uint8_t *gobj __asm__("$16");
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;
    uint8_t *m;

    side = 0;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = flak_gobjs[0][id];
    }
    if ((gobj == flak_p1[0] || gobj == flak_p2[0]) && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
        return 0;
    }
    GTEMath_VectorNormal((uint32_t *)normal, (uint32_t *)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((SfOffset4 *)&at);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(8, 0x406080);
    if (gobj != 0) {
        side = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    if (gobj == flak_p1[0] || gobj == flak_p2[0]) {
        m = ***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xE0);
        view.x = *(int16_t *)(m + 4);
        view.y = *(int16_t *)(m + 10);
        view.z = *(int16_t *)(m + 16);
        behind = 8;
        view.y = -view.y;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    particleInitFlag = behind | (gobj != 0 ? 0x20820 : 0x820);
    ParticleInitDirection((SfOffset4 *)&n, 0x1FFF, 2);
    group = ParticleStart(8, 7, 1);
    if (group != 0) {
        group[0x2C] = 3;
        *(int16_t *)(group + 0x1E) = id;
        group[0x2E] = side;
        *(int16_t *)(group + 0x24) = 0x40;
        if (chain >= 0) {
            if (!testBit(*(uint32_t **)(gobj + 0x10), 1)) {
                return group;
            }
            ParticleInitEmitterPoint((SfOffset4 *)&at);
            ParticleInitAngle(0x555, 0, 0xFF);
            ParticleInitLifeColorFade(5, 0x808080);
            particleInitFlag = behind | (gobj != 0 ? 0x40420 : 0x420);
            ParticleInitDirection((SfOffset4 *)&n, 0x1FF, 0);
            particleInitRadius = 6;
            dust = ParticleStart(6, 7, 2);
            if (dust != 0) {
                dust[0x2E] = side;
                *(int16_t *)(dust + 0x24) = 0x10;
                *(int16_t *)(dust + 0x1E) = id;
            }
        }
    }
    return group;
}

/* ParticleInitEffectTexture: starts an effect group from the 12-byte effect table D_80114C98[type] (flags OR'd into particleInitFlag for the call, count, base and random mask): size byte (size/64 + size/128), type, per-particle random spin (rand << 12), life base + (mask & rand) scaled by D_8011F764 / count and a staggered start, func_80074288 init; emitter position, and unless life < 0 without flag 0x1000 the initial velocity plus wind (clipped to size*base/count/2 unless flag 0x10000000) for wind-affected groups (0x8000); life, zero +4 and -8 at +0x2E. Restores particleInitFlag. Fresh C */
uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t life)
{
    typedef struct SfEffectInfo { uint32_t flags; uint8_t b4, count, base, mask; uint32_t pad; } SfEffectInfo;
    typedef struct SfFxVec { int32_t x, y, z, pad; } SfFxVec;
    extern SfEffectInfo D_80114C98[];
    extern int32_t particleInitFlag;
    extern int32_t D_8011F764;
    extern SfFxVec emitterPos1;
    extern SfFxVec particleInitVel;
    extern SfFxVec particleWind;
    extern uint8_t *ParticleStart(int32_t count, int32_t a, int32_t b);
    extern void func_80074288(uint8_t *p, int32_t type);
    extern void EGSMathFIX_VectorClipToLength(SfFxVec *in, uint32_t len, SfFxVec *out);
    SfFxVec w;
    SfEffectInfo *e;
    int32_t saved;
    uint8_t *g;
    uint8_t *p;
    int32_t i;
    int32_t a;
    int32_t sh;
    int32_t n;
    int32_t q;

    e = &D_80114C98[type];
    saved = particleInitFlag;
    particleInitFlag = saved | e->flags;
    g = ParticleStart(e->count, 0, 4);
    if (g != 0) {
        i = 0;
        p = *(uint8_t **)g;
        g[0x2b] = (size >> 6) + (size >> 7);
        g[0x32] = type;
        g[0x2d] = 0;
        *(int16_t *)(g + 0x24) = 0;
        while (p != 0) {
            i++;
            *(int32_t *)(p + 0x50) = rand() << 12;
            n = e->base + (e->mask & rand());
            q = n * D_8011F764;
            *(int16_t *)(p + 0x64) = n;
            n = q / e->count;
            *(int16_t *)(p + 0x24) = type;
            *(int16_t *)(p + 0x64) = n;
            *(int16_t *)(p + 0x26) = (int16_t)n * i / D_8011F764 + 1;
            func_80074288(p, type);
            p = *(uint8_t **)(p + 0xc);
        }
        *(int16_t *)(g + 0xc) = emitterPos1.x;
        *(int16_t *)(g + 0xe) = emitterPos1.y;
        *(int16_t *)(g + 0x10) = emitterPos1.z;
        if (life >= 0 || (*(uint32_t *)(g + 8) & 0x1000)) {
            *(int16_t *)(g + 0x18) = particleInitVel.x;
            *(int16_t *)(g + 0x1a) = particleInitVel.y;
            *(int16_t *)(g + 0x1c) = particleInitVel.z;
            if (*(uint32_t *)(g + 8) & 0x8000) {
                a = g[0x2b];
                if (a > 140)
                    a = 140;
                sh = (140 - a) >> 4;
                w.x = particleWind.x >> sh;
                w.y = 0;
                w.z = particleWind.z >> sh;
                if (!(*(uint32_t *)(g + 8) & 0x10000000))
                    EGSMathFIX_VectorClipToLength(&w, (uint32_t)(g[0x2b] * e->base / e->count) >> 1, &w);
                *(int16_t *)(g + 0x18) += w.x;
                *(int16_t *)(g + 0x1c) += w.z;
            }
            *(int16_t *)(g + 0x12) = 0;
            *(int16_t *)(g + 0x14) = 0;
            *(int16_t *)(g + 0x16) = 0;
        }
        *(int16_t *)(g + 0x28) = life;
        *(int32_t *)(g + 4) = 0;
        *(int8_t *)(g + 0x2e) = -8;
    }
    particleInitFlag = saved;
    return g;
}

void ParticleWind(void)
{
    extern int16_t phaseY0, phaseY1, phase1, phase3, phase5, phase7;
    extern uint16_t phase0, phase2, phase4, phase6;
    struct {
        volatile int32_t x, y, z;
        uint8_t reserved[124];
    } work;
    register int32_t y0 __asm__("$16") = phaseY0;
    register int32_t y1 __asm__("$15") = phaseY1;
    register uint32_t wave0 __asm__("$13") = phase0;
    register int32_t wave1 __asm__("$14") = phase1;
    register uint32_t wave2 __asm__("$11"), wave4 __asm__("$8"), wave6 __asm__("$4");
    register int32_t wave3 __asm__("$12"), wave5 __asm__("$10"), wave7 __asm__("$9");
    register int32_t sinDirection __asm__("$7");
    register int32_t cosDirection __asm__("$24");
    register int32_t x __asm__("$5"), z __asm__("$6");
    register int32_t firstStrength __asm__("$3");
    register int32_t middleStrength __asm__("$2");
    register int32_t lastStrength __asm__("$3");
    register int32_t firstDeltaZ __asm__("$4"), firstDeltaX __asm__("$2");
    register int32_t middleDeltaX __asm__("$4"), middleDeltaZ __asm__("$3");
    register int32_t lastDeltaX __asm__("$2"), lastDeltaZ __asm__("$3");
    register int32_t firstCosine __asm__("$24"), height0 __asm__("$3");
    register int32_t firstSine __asm__("$2"), height1 __asm__("$2");
    register int32_t sine __asm__("$3"), cosine __asm__("$2");
    register uint32_t cosineIndex __asm__("$4"), lastIndex __asm__("$3");
    register int32_t xStep __asm__("$2"), zStep __asm__("$2");
    register int32_t finalSine __asm__("$2"), finalCosine __asm__("$3");
    register uint32_t index __asm__("$2");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define AFTER_STORES(a, b) \
    __asm__ volatile ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b) : "memory")
#define TABLE_INDEX(phase) (((phase) >> 6) & 62)
#define TABLE_LOAD(result, index) \
    __asm__ volatile ("lh %0,cosTable(%1)" : "=r"(result) : "r"(index))
#define LOOKUP(result, phase) TABLE_LOAD(result, TABLE_INDEX(phase))
#define READ_TABLE(result, offset) \
    __asm__ volatile ("lh %0,cosTable+" #offset : "=r"(result))
#define STORE_WIND(offset, value) \
    __asm__ volatile ("sw %0,particleWind+" #offset : : "r"(value) : "memory")
/* Keep the final LO reads after their intervening phase stores. The x and z
 * inputs ensure the previous C products have been consumed first. */
#define START_PRODUCT(strength, direction) \
    __asm__ volatile ("mult %0,%1" : : "r"(strength), "r"(direction), "r"(x), "r"(z) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
    BIND2(y0, y1);
    BIND2(wave0, wave1);
    READ_TABLE(sinDirection, 24);
    LOOKUP(height0, y0 + 1024);
    BIND1(height0);
    index = TABLE_INDEX(y1 + 1024);
    BIND1(index);
    sinDirection = -sinDirection;
    BIND1(sinDirection);
    TABLE_LOAD(height1, index);
    work.y = (-height0 >> 3) + (-height1 >> 3);
    LOOKUP(firstCosine, wave0);
    LOOKUP(firstSine, wave1 + 1024);
    firstStrength = firstCosine + 16384;
    BIND2(firstStrength, firstSine);
    firstStrength -= firstSine;
    BIND1(firstStrength);
    firstStrength >>= 6;
    BIND1(firstStrength);
    firstDeltaZ = firstStrength * sinDirection;
    BIND1(firstDeltaZ);
    READ_TABLE(cosDirection, 8);
    BIND1(cosDirection);
    firstDeltaX = firstStrength * cosDirection;
    wave2 = phase2;
    wave3 = phase3;
    BIND2(wave2, wave3);
    z = firstDeltaZ >> 13;
    cosineIndex = TABLE_INDEX(wave2);
    BIND2(z, cosineIndex);
    work.z = z;
    x = firstDeltaX >> 13;
    BIND1(x);
    index = TABLE_INDEX(wave3 + 1024);
    BIND2(index, x);
    work.x = x;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave4 = phase4;
    wave5 = phase5;
    BIND2(wave4, wave5);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    x -= xStep;
    cosineIndex = TABLE_INDEX(wave4);
    BIND2(x, cosineIndex);
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z += zStep;
    BIND1(z);
    index = TABLE_INDEX(wave5 + 1024);
    BIND2(index, z);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave7 = phase7;
    BIND1(wave7);
    y0 += 50;
    y1 += 75;
    BIND2(y0, y1);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    wave6 = phase6;
    BIND2(wave6, wave7);
    x += xStep;
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    lastIndex = TABLE_INDEX(wave6);
    BIND1(lastIndex);
    index = TABLE_INDEX(wave7 + 1024);
    BIND2(index, lastIndex);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(finalSine, index);
    TABLE_LOAD(finalCosine, lastIndex);
    finalSine -= 16384;
    BIND2(finalSine, finalCosine);
    lastStrength = finalCosine - finalSine;
    BIND1(lastStrength);
    lastStrength >>= 6;
    BIND1(lastStrength);
    START_PRODUCT(lastStrength, cosDirection);
    phaseY0 = y0;
    phaseY1 = y1;
    AFTER_STORES(wave0, wave1);
    wave0 += 3;
    wave1 += 4;
    BIND2(wave0, wave1);
    phase0 = wave0;
    AFTER_STORES(wave2, wave3);
    wave2 += 36;
    wave3 += 48;
    wave4 += 48;
    wave5 += 60;
    wave6 += 20;
    wave7 += 28;
    BIND2(wave6, wave7);
    FINISH_PRODUCT(lastDeltaX);
    phase1 = wave1;
    phase2 = wave2;
    START_PRODUCT(lastStrength, sinDirection);
    phase3 = wave3;
    phase4 = wave4;
    phase5 = wave5;
    AFTER_STORES(x, lastDeltaX);
    x -= lastDeltaX >> 14;
    work.x = x;
    work.y = 0;
    STORE_WIND(0, x);
    __asm__ volatile ("sw $0,particleWind+4" : : : "memory");
    phase6 = wave6;
    phase7 = wave7;
    FINISH_PRODUCT(lastDeltaZ);
    zStep = lastDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    work.z = z;
    STORE_WIND(8, z);
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef STORE_WIND
#undef READ_TABLE
#undef LOOKUP
#undef TABLE_LOAD
#undef TABLE_INDEX
#undef AFTER_STORES
#undef BIND2
#undef BIND1
}

/* Claude MAIN matcher round 17: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ParticleExplosion: explosion burst at pos: splash direction copy, life/colour 16/0x808080, emitter point, upward speed size >> 7, infrared-mode flag 0x8000 for system modes 5-6; effect texture 4 (size) then 3 (size*2, byte +0x2E = 16); for a big blast plays song 1/15 and, for object 666 farther than 0x500 from the camera with fewer than 66 active particles, two debris textures 7 with random spread and 0x1000/(10..17) speed. Returns the last effect group. Fresh C */
uint8_t *ParticleExplosion(int32_t id, int32_t *pos, int32_t unused, int32_t size, int32_t big)
{
    typedef struct SfPxVec { int32_t x, y, z, pad; } SfPxVec;
    extern SfPxVec sf_splash_direction_8010a810;
    extern uint16_t sfSysInfo[] __asm__("gSysInfo");
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t **camera;
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(SfPxVec *dir, int32_t a, int32_t b);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t c);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t *pos);
    extern int32_t particleMakeMask(int32_t n);
    SfPxVec dir;
    SfPxVec v;
    int32_t dist;
    uint8_t *p;
    int32_t *cam;
    int32_t y;
    int32_t n;
    int32_t i;

    dir = sf_splash_direction_8010a810;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    ParticleInitEmitterPoint(pos);
    y = size >> 7;
    dir.y = y;
    particleInitFlag = 0;
    if ((uint32_t)(sfSysInfo[0] - 5) < 2)
        particleInitFlag = 0x8000;
    ParticleInitDirection(&dir, 0, 0);
    p = ParticleInitEffectTexture(4, size, -1);
    if (p != 0) {
        *(uint32_t *)(p + 4) = 0x80000A0A;
        dir.y = y;
        ParticleInitDirection(&dir, 0, 0);
        p = ParticleInitEffectTexture(3, size * 2, -1);
        if (p != 0)
            p[0x2e] = 16;
        if (big != 0) {
            SysPlaySong(1, 15, 0, pos);
            cam = *camera;
            v.x = cam[5];
            v.y = cam[6];
            v.z = cam[7];
            v.y = -v.y;
            EGSGeometry_GetFuzzyDistancePoint2Point(&v.x, pos, &dist);
            if (id == 666 && dist > 0x500 && numActiveParticles + 24 < 90) {
                for (i = 0; i < 2; i++) {
                    n = 0x1000;
                    dir.x = (rand() & 31) - 15;
                    dir.z = (rand() & 31) - 15;
                    n = n / ((rand() & 7) + 10);
                    dir.y = (n + (particleMakeMask(n) & rand())) >> 4;
                    ParticleInitDirection(&dir, 0, 0);
                    p = ParticleInitEffectTexture(7, n, -1);
                    if (p != 0) {
                        *(uint32_t *)(p + 4) = (((rand() & 31) + 8) << 8) | 0x80000008;
                        *(int16_t *)(p + 0x14) = 2;
                    }
                }
            }
        }
    }
    return p;
}

void ParticleSmoke(int a, int b, int unused, int d)
{
    extern void ParticleFire(int, int, int, int, int, int, int);
    ParticleFire(a, b, d, -1, 0, 0, 8);
}

char *ParticleFire(int unused, int *position, int color, int infra, int r, int g, int b)
{
    struct v4 { int v[4]; };
    extern struct v4 sf_particle_fire_direction_8010a820;
    extern void ParticleInitDirection(int *, int, int);
    extern char *ParticleInitEffectTexture(int, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern int particleInitFlag;
    struct v4 dir = sf_particle_fire_direction_8010a820;
    char *p;

    if (infra < 0) {
        ParticleInitLifeColorNoInfrared(16, 0x808080);
    } else {
        ParticleInitLifeColorNoInfrared(16, infra);
    }
    ParticleInitEmitterPoint(position);
    dir.v[1] = color >> 8;
    ParticleInitDirection(dir.v, 0, 0);
    particleInitFlag = 0;
    p = ParticleInitEffectTexture(5, color, 0);
    if (p) {
        if (r >= 255) {
            r = 254;
        }
        if (g >= 255) {
            g = 254;
        }
        if (b >= 255) {
            b = 254;
        }
        *(uint32_t *)(p + 4) = 0x80000000 | ((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff);
    }
    return p;
}

char *ParticleFindGroup(int id)
{
    extern short numGroups;
    extern char *particleGroupPool;
    char *found = 0;
    int i;
    short count = numGroups;
    for (i = 0; i < count; i++) {
        char *group = particleGroupPool + i * 60;
        if (*(int *)group && *(short *)(group + 0x28) == id) {
            found = group;
            break;
        }
    }
    return found;
}

int ParticleFireGetRadius(short id)
{
    extern unsigned char *ParticleFindGroup(int);
    int radius = 0;
    unsigned char *group = ParticleFindGroup(id);
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff || group[0x32] == 2)
            radius = group[0x2b] * 2;
    }
    return radius;
}

/* ===== ParticleFireShow (SF2 0x80070A1C) ===== */
/* ParticleFireShow: SYPHON.MAP name. Emits a fire particle at a position for an object: random grey
 * life color, blue tint and half size for objects linked to a type 0x43 object, the level-0 scale 8/7
 * recolor, size scaled by the object's +0x4A scale, direction along the object's path segment for
 * kind 16/5 objects (otherwise a random upward drift, downward for type 12), and the level-19/16
 * effect overrides. Port of the matched SF3 routine (SF3 src/recovered/particle_fire_show.c). */
typedef struct SfPfsVec { int32_t x, y, z, w; } SfPfsVec; typedef struct SfPfsPath { uint8_t pad_0[4]; int16_t *points; } SfPfsPath; typedef struct SfPfsGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[34]; uint8_t kind; } SfPfsGobj; typedef struct SfPfsInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[5]; int32_t link; uint8_t pad_34[22]; int16_t scale; } SfPfsInfo; extern SfPfsInfo *sfPfsInfo[] __asm__("gameObjectsInfo"); extern SfPfsGobj **sfPfsGobjs[] __asm__("gGobjArray"); extern int32_t sfPfsCount[] __asm__("gLevelGameObjCount"); extern int16_t sfPfsTaser[] __asm__("gTaserGobjID"); extern int16_t sfPfsLevel[] __asm__("gSysInfo"); extern int16_t sfPfsGate[] __asm__("D_8011F6B0"); extern int32_t particleInitFlag; extern SfPfsVec sf_particle_fire_direction_8010a820; extern void sfPfsEmitterPoint(int32_t *position) __asm__("ParticleInitEmitterPoint"); extern int32_t sfPfsGetPath(int16_t id, int32_t *length, SfPfsPath **path) __asm__("LevelGetPathInfo"); extern int32_t sfPfsMakeMask(int32_t size) __asm__("particleMakeMask"); extern void sfPfsInitDirection(SfPfsVec *dir, int32_t a, int32_t b) __asm__("ParticleInitDirection"); extern void sfPfsEffectTexture(int32_t type, int32_t size, int32_t life) __asm__("ParticleInitEffectTexture"); void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type)
{
    SfPfsVec dir;
    SfPfsVec a;
    SfPfsVec b;
    int32_t length;
    SfPfsPath *path = 0;
    int32_t flags = 0;
    int32_t c;
    int32_t m;
    int32_t scale;
    SfPfsGobj *gobj;
    SfPfsGobj *link;

    dir = sf_particle_fire_direction_8010a820;
    c = (rand() & 0x7F) + 0x40;
    ParticleInitLifeColorNoInfrared(16, ((c << 16) + (c << 8)) | c);
    sfPfsEmitterPoint(position);
    if (id > 0) {
        if (id < sfPfsCount[0]) {
            gobj = sfPfsGobjs[0][id];
            scale = sfPfsInfo[0][id].scale;
            if (sfPfsInfo[0][gobj->id].link >= 0) {
                link = sfPfsGobjs[0][sfPfsInfo[0][gobj->id].link];
                if (link != 0 && sfPfsInfo[0][link->id].type == 0x43) {
                    ParticleInitLifeColorNoInfrared(16, 0x404080);
                    type = 10;
                    size >>= 1;
                }
            } else if (sfPfsLevel[0] == 0) {
                if (scale == 8) {
                    ParticleInitLifeColorNoInfrared(16, 0x827350);
                    type = 12;
                    size >>= 1;
                    scale = 0;
                } else if (scale == 7) {
                    ParticleInitLifeColorNoInfrared(16, 0x827350);
                    scale = 0;
                }
            }
            if (type != 2 && scale != 0)
                size = (scale * size) >> 3;
            if ((gobj->kind == 16 || gobj->kind == 5) && sfPfsInfo[0][gobj->id].type != 0xD) {
                sfPfsGetPath(id, &length, &path);
                if (path != 0) {
                    if (length == 0)
                        length = size >> 5;
                    a.x = path->points[0];
                    a.y = path->points[1];
                    a.z = path->points[2];
                    b.x = path->points[4];
                    b.y = path->points[5];
                    b.z = path->points[6];
                    dir.x = b.x - a.x;
                    dir.y = b.y - a.y;
                    dir.z = b.z - a.z;
                    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
                    dir.x = (length * dir.x) >> 12;
                    dir.y = (length * dir.y) >> 12;
                    dir.z = (length * dir.z) >> 12;
                }
            }
            if (sfPfsLevel[0] == 0x13 && type != 2 && sfPfsGate[0] >= 0)
                type = 11;
        } else if ((id & 0x7FF) == sfPfsTaser[0]) {
            flags = 0x200000;
        }
        flags |= 0x2000000;
    }
    if (path == 0) {
        m = (size + (sfPfsMakeMask(size) & rand())) >> 7;
        dir.y = m;
        if (type == 12)
            dir.y = -m * 4;
    }
    if (sfPfsLevel[0] == 0x13 && type == 11) {
        if (path == 0) {
            ParticleInitLifeColorNoInfrared(16, 0x283C37);
            dir.y >>= (rand() & 3) + 1;
        } else {
            type = 15;
            size = 0;
        }
    }
    if (sfPfsLevel[0] == 16)
        type = 15;
    sfPfsInitDirection(&dir, 0, 0);
    particleInitFlag = flags;
    sfPfsEffectTexture(type, size, id);
}

void ParticleFireMove(short id, int *position)
{
    struct group { int a, b; unsigned int flags; short last[3]; short delta[3]; };
    extern struct group *ParticleFindGroup(short);
    struct group *g = ParticleFindGroup(id);
    if (g) {
        g->flags |= 0x4000000;
        g->delta[0] = (g->delta[0] + (position[0] - g->last[0])) >> 1;
        g->delta[1] = (g->delta[1] + (position[1] - g->last[1])) >> 1;
        g->delta[2] = (g->delta[2] + (position[2] - g->last[2])) >> 1;
        g->last[0] = position[0];
        g->last[1] = position[1];
        g->last[2] = position[2];
    }
}

void ParticleFireHide(short id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup(id);
    if (group)
        ParticleGroupFree(group);
}

void ParticleFireSetTime(short id, int red, int green, int blue)
{
    extern uint8_t *ParticleFindGroup(short id);
    uint8_t *group = ParticleFindGroup(id);
    if (group) {
        *(uint32_t *)(group + 4) = 0x80000000 | ((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff);
        if (red == 0 && green != 0)
            group[50] = 2;
    }
}

void ParticleFireFade(short id)
{
    extern int rand(void);
    extern void ParticleFireSetTime(int, int, int, int);
    int fade = (rand() & 15) + 10;
    ParticleFireSetTime(id, 0, fade, (rand() & 31) + 10);
}

int ParticleIsNPCOnFire(int id)
{
    extern unsigned char *ParticleFindGroup(int);
    int result = 0;
    unsigned char *group = ParticleFindGroup((short)(id | 0x4000));
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff)
            result = 1;
    }
    return result;
}

void ParticleNPCFireShow(unsigned short id, int a, int b)
{
    extern short gTaserGobjID;
    extern uint8_t *ParticleFireShow(short, int, int, int);
    extern int rand(void);
    uint8_t *p;
    uint8_t *gobj;
    int mode = 2;
    if ((id & 0xfff) == gTaserGobjID)
        mode = 0;
    else
        b <<= 2;
    p = ParticleFireShow(id | 0x4000, a, b, mode);
    if (p) {
        gobj = (uint8_t *)gGobjArray[id & 0xfff];
        *(int *)(p + 4) = mode == 0 ? 0x800000ff : 0x8000ff00;
        p[47] = rand() & 15;
        if (*(uint8_t **)(gobj + 8))
            p[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) - 30;
        *(short *)(p + 30) = *(short *)(gobj + 2);
    }
}

void ParticleNPCFireHide(int id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup((short)(id | 0x4000));
    if (group)
        ParticleGroupFree(group);
}

void ParticleNPCFireFade(int id)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *ParticleFindGroup(short);
    extern int rand(void);
    uint8_t *g = ParticleFindGroup(id | 0x4000);
    int c;
    int green;
    c = *(int *)(g + 4) & 0xffffff;
    if (!g || c < 0 || !(c & 0x808080))
        return;
    if ((short)id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && (short)id == *(short *)(gPlayerInfo[1].gobj + 2))) {
        *(int *)(g + 4) = 0x8000001f;
        return;
    }
    green = 0;
    if ((c & 0xff00) && !(c & 0xff0000)) {
        g[50] = 2;
        green = ((rand() & 0x3f) + 20) << 8;
    }
    *(int *)(g + 4) = (green | ((rand() & 0x3f) + 30)) | 0x80000000;
}

int32_t ParticleNPCFireMove(int32_t id, int32_t *pos)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFireVector;
    extern uint8_t *ParticleFindGroup(int16_t id);
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *fireLightGroup;
    extern SfFireVector fireLightPos;
    int32_t result = 0;
    uint8_t *group = ParticleFindGroup(id | 0x4000);

    if (group != 0) {
        uint8_t *gobj = gGobjArrayFar[0][id & 0xfff];
        uint8_t *frame;
        if (group == fireLightGroup)
            fireLightPos = *(SfFireVector *)pos;
        if (*(void **)(gobj + 8) != 0)
            group[46] = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8)) + 15;
        *(uint32_t *)(group + 8) |= 0x4000000;
        frame = *(uint8_t **)(gobj + 12);
        *(int16_t *)(group + 18) = *(int32_t *)(frame + 16) >> 13;
        *(int16_t *)(group + 20) = *(int32_t *)(frame + 20) >> 13;
        *(int16_t *)(group + 22) = *(int32_t *)(frame + 24) >> 13;
        *(int16_t *)(group + 12) = pos[0];
        *(int16_t *)(group + 14) = pos[1];
        *(int16_t *)(group + 16) = pos[2];
        group[43] -= group[43] >> 4;
        *(int16_t *)(group + 26) = group[43] >> 1;
    } else {
        result = 1;
    }
    return result;
}

void ParticleTearGasLauncher(int id)
{
    extern short *ParticleGrenadeLauncher(int);
    short *particle = ParticleGrenadeLauncher(id);
    if (particle) {
        particle[0x14] = 0;
        particle[0x0f] = id * 16 + (*(uint32_t *)&gExeTick & 15);
    }
}

/* ParticleGrenadeLauncher: Allocates a grenade-launcher particle at the weapon tip and sets its normalised direction from the tip-to-target distance. */
uint8_t *ParticleGrenadeLauncher(int32_t id, int32_t *target)
{
    typedef struct { int32_t word[4]; } SfGrenadeDir;
    typedef struct { int32_t pos[4]; SfGrenadeDir dir; int16_t h32, h34, h36, h38, h40, h42; } SfGrenadeData;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size);
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    SfGrenadeDir dir;
    int32_t tip[4];
    int32_t dist;
    int32_t steps;
    uint8_t *particle;
    SfGrenadeData *data;

    WeaponGetTip((uint8_t *)gGobjArray[id], tip);
    dir.word[0] = target[0] - tip[0];
    dir.word[1] = target[1] - tip[1];
    dir.word[2] = target[2] - tip[2];
    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, target, &dist);
    steps = dist / 128;
    if (steps <= 0)
        steps = 1;
    dir.word[0] <<= 7;
    dir.word[1] <<= 7;
    dir.word[2] <<= 7;
    particle = ParticlePoolAllocate(1, 0, 76);
    if (particle != 0) {
        *(int32_t *)(particle + 8) = 0x2000000;
        *(int16_t *)(particle + 12) = target[0];
        *(int16_t *)(particle + 14) = target[1];
        *(int16_t *)(particle + 16) = target[2];
        *(int16_t *)(particle + 32) = -1;
        *(int32_t *)(particle + 52) = 6;
        *(int32_t *)(particle + 56) = 5;
        *(int16_t *)(particle + 34) = id;
        particle[47] = steps;
        *(int16_t *)(particle + 40) = 2;
        data = *(SfGrenadeData **)particle;
        data->pos[0] = tip[0] << 12;
        data->pos[1] = tip[1] << 12;
        data->pos[2] = tip[2] << 12;
        data->dir = dir;
        data->h38 = 1;
        *(int16_t *)(particle + 36) = dist >> 5;
        data->h36 = 0;
        data->h42 = 2048 / steps;
    }
    return particle;
}

void ParticleUpdateGrenadeLauncher(uint8_t *particle)
{
    extern int rsin(int a);
    extern int rand(void);
    extern void ParticleHitWall(int id, int32_t *pos, int32_t *dir, int color);
    extern int32_t mPointSrcLights[];
    extern void EGSDisplayPointSourceOn_l(int32_t *light) __asm__("EGSDisplayPointSourceOn");
    extern void EGSDisplayPointSourceParams_l(int32_t *light, int radius, int color) __asm__("EGSDisplayPointSourceParams");
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitDirectionZero(void);
    extern int32_t particleInitFlag;
    extern void ParticleInitLifeColorNoInfrared_l(int life, int color) __asm__("ParticleInitLifeColorNoInfrared");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitEffectTexture(int type, int color, int flags);
    int32_t *data = *(int32_t **)particle;
    int32_t pos[4];
    int s;

    data[0] += data[4];
    data[1] += data[5];
    data[2] += data[6];
    s = *(int16_t *)(particle + 36) * rsin(*(int16_t *)((uint8_t *)data + 36));
    *(int16_t *)((uint8_t *)data + 36) += *(int16_t *)((uint8_t *)data + 42);
    pos[0] = data[0] >> 12;
    pos[1] = (data[1] + s) >> 12;
    pos[2] = data[2] >> 12;
    if (*(int16_t *)(particle + 40) != 0) {
        int color = (((rand() & 0x7f) + 32) << 8) + 255;
        ParticleHitWall(-1, pos, data + 4, color);
        if (mPointSrcLights[1] == 0) {
            EGSDisplayPointSourceOn_l(&mPointSrcLights[1]);
            mPointSrcLights[0] = 0;
        }
        EGSDisplayPointSourceParams_l(&mPointSrcLights[1], 100, color);
        EGSFrameSetPosition_l(*(void **)&mPointSrcLights[12], 0, pos);
    } else {
        ParticleInitDirectionZero();
        particleInitFlag = 0;
        ParticleInitLifeColorNoInfrared_l(16, 0x808080);
        ParticleInitEmitterPoint(pos);
        ParticleInitEffectTexture(14, 204, -1);
    }
}

/* ParticleFireWaveDeath: SYPHON.MAP name (prototype 0x8006E7D4; anchor delta 0x3060 as
 * ParticleHitWall and ParticleFuse). Places three floor fire bursts across the camera view with
 * rising flashes between them, then flashes the display. Ported from the SF3 decomp; gate PASS. */
void ParticleFireWaveDeath(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFwVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFwMatrix;

    extern SfFwMatrix **camera;
    extern uint8_t particleFireWaveFlag;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern void ParticleInitEmitterPoint(SfFwVec *point);
    extern void ParticleInitDirection(SfFwVec *dir, int32_t a, int32_t b);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t color, int32_t flags);
    extern void EGSDisplaySetFlashTime(int32_t time);
    SfFwVec pos;
    SfFwVec dir;
    SfFwVec step;
    SfFwVec tmp;
    int32_t i;
    uint8_t *p;
    SfFwMatrix *m;
    SfFwMatrix *r;

    m = *camera;
    pos.vx = m->t[0];
    pos.vy = m->t[1];
    pos.vz = m->t[2];
    pos.vy = -pos.vy;
    r = *camera;
    particleFireWaveFlag = 1;
    dir.vx = r->m[0][2];
    dir.vy = r->m[1][2];
    dir.vz = r->m[2][2];
    dir.vy = -dir.vy;
    pos.vx += (dir.vx >> 2) - (dir.vx >> 3);
    pos.vy = particleFloorY;
    step.vz = dir.vx >> 4;
    dir.vx = -dir.vx >> 7;
    dir.vy = 0x14000;
    pos.vz += (dir.vz >> 2) - (dir.vz >> 3);
    step.vx = -(dir.vz >> 4);
    pos.vx -= step.vx;
    pos.vz -= step.vz;
    dir.vz = -dir.vz >> 7;
    for (i = 0; i < 3; i++) {
        if (i != 0) {
            tmp.vx = pos.vx - (step.vx >> 1);
            tmp.vz = pos.vz - (step.vz >> 1);
            tmp.vy = pos.vy + 160;
            ParticleInitEmitterPoint(&tmp);
            tmp.vx = 0;
            tmp.vz = 0;
            tmp.vy = 0x14000;
            ParticleInitDirection(&tmp, 0, 0);
            ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
            particleInitFlag = 0;
            p = ParticleInitEffectTexture(9, 0xFFFF, -1);
            if (p != 0) {
                *(int8_t *)(p + 46) = -30;
                *(int16_t *)(p + 24) = 0;
                *(int16_t *)(p + 26) = 0;
                *(int16_t *)(p + 28) = 0;
                *(uint32_t *)(p + 4) = 0x800000FF;
                *(uint32_t *)(p + 8) |= 0x1000;
            }
        }
        ParticleInitEmitterPoint(&pos);
        ParticleInitDirection(&dir, 0, 0);
        ParticleInitLifeColorNoInfrared(16, 0x808080);
        particleInitFlag = 0;
        p = ParticleInitEffectTexture(8, 0x2000, -1);
        if (p != 0) {
            *(int8_t *)(p + 46) = -127;
            *(uint32_t *)(p + 4) = 0x8000FF00;
            *(int16_t *)(p + 24) = 0;
            *(int16_t *)(p + 26) = 0;
            *(int16_t *)(p + 28) = 0;
            *(uint32_t *)(p + 8) &= ~0x10;
        }
        pos.vx += step.vx;
        pos.vz += step.vz;
    }
    EGSDisplaySetFlashTime(100);
}

char *ParticleHitWall(int id, int *position, int *normal, int color)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0"); /* retail reaches gGobjArray with lui here */
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    int n[4];
    char *particle;
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade((gSystemTick[0] & 1) | 4, color);
    particleInitFlag = 32;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        if (id >= 0 && ((*(uint8_t **)((uint8_t *)(*gGobjArrayFar)[id] + 8))[11] & 1))
            ((signed char *)particle)[46] = -30;
        *(short *)(particle + 36) = 0;
    }
    return particle;
}

void ParticleFuse(int *position)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    char *particle;
    int c;
    ParticleInitEmitterMask(position, &mask);
    c = (rand() & 0x3f) + 100;
    ParticleInitLifeColorFade(3, ((c << 16) + (c << 8)) | c);
    particleInitFlag = 2096;
    ParticleInitDirection(&direction, 511, 0);
    particleInitRadius = 8;
    particle = ParticleStart(4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = 0;
    }
}

char *ParticleHitSnow(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    struct vec4 *m;
    char *particle;
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColor(16, color);
    particleInitFlag = 3345;
    ParticleInitDirection(&direction, 8191, 3);
    particle = ParticleStart(8, 7, 1);
    m = &mask;
    if (particle)
        *(short *)(particle + 38) = position[1] - 32;
    ParticleInitEmitterMask(position, m);
    particleInitFlag = 3120;
    ParticleInitLifeColorFade(4, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
    return particle;
}

void ParticleHitDirt(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_hit_dirt_mask_8010a830;
    extern struct vec4 sf_hit_dirt_direction_8010a840;
    extern void ParticleInitEmitterMask(int *, struct vec4 *);
    extern int particleInitFlag;
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern void ParticleInitLifeColorFade(int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 mask = sf_hit_dirt_mask_8010a830;
    struct vec4 direction = sf_hit_dirt_direction_8010a840;
    char *particle;
    ParticleInitEmitterMask(position, &mask);
    particleInitFlag = 3120;
    ParticleInitDirection(&direction, 16383, 2);
    ParticleInitLifeColorFade(6, color);
    particle = ParticleStart(8, 7, 1);
    if (particle)
        *(short *)(particle + 36) = 0;
}

/* ParticleFindFloor: SYPHON.MAP name (adapted from SF3's match). Returns the fixed floor height
 * (sf_particle_find_floor_override_8011f7c8, AUTHORED name) unless it is unset (0x80000001) or the level is 19; then
 * searches the gLevData2 height list for the first floor below y (minus 64; level 19's last entry gives +64). */
int ParticleFindFloor(int y)
{
    extern int32_t sf_particle_find_floor_override_8011f7c8;
    extern int16_t *gLevData2_l[] __asm__("gLevData2");
    extern int16_t gSysInfo[];
    int floor = sf_particle_find_floor_override_8011f7c8;
    int result;
    int16_t *table;
    int count;
    int16_t *h;
    int i;

    if (floor != (int)0x80000001 && gSysInfo[0] != 19) {
        result = floor;
    } else {
        result = y;
        table = gLevData2_l[0];
        count = table[0];
        h = table + 1;
        for (i = 0; i < count; i++) {
            if (h[i] - 128 < y) {
                result = h[i] - 64;
                if (gSysInfo[0] == 19 && i == count - 1)
                    result = h[i] + 64;
                break;
            }
        }
    }
    return result;
}

/* ParticleSparkShower: Emits a spark shower burst with a fading point-source light at the impact position. */
uint8_t *ParticleSparkShower(uint8_t *gobj, int32_t mask, int32_t color) {
    typedef struct { int32_t w[4]; } SfDir;
    typedef struct { int32_t on; uint8_t pad04[0x28]; SfFrame *frame; } SfPtSrc;
    extern SfDir D_8010A850;
    extern int16_t gSysInfo[];
    extern int16_t gTaserGobjID[];
    extern int32_t particleInitFlag;
    extern int32_t D_80133374[];
    extern int32_t mPointSrcLights[];
    extern SfPtSrc D_80133350;
    extern int32_t ParticleFindFloor();
    extern void ParticleInitEmitterMask();
    extern void ParticleInitEmitterPoint();
    extern void ParticleInitLifeColorFade();
    extern void ParticleInitDirection();
    extern uint8_t *ParticleStart();
    SfDir dir;
    int32_t n;
    int32_t floor;
    uint8_t *p;

    dir = D_8010A850;
    n = (rand() & 7) + 1;
    if (gSysInfo[0] == 15 || gSysInfo[0] == 16 || gSysInfo[0] == 17) {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4) - 320);
    } else {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4));
    }
    if (mask != 0) {
        ParticleInitEmitterMask(gobj, mask);
    } else {
        ParticleInitEmitterPoint(gobj);
    }
    ParticleInitLifeColorFade((rand() & 7) + 6, color);
    particleInitFlag = 0x850;
    ParticleInitDirection(&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
    p = ParticleStart(n, 7, 1);
    if (gTaserGobjID[0] < 0) {
        EGSFrameSetPosition(D_80133350.frame, 0, (const uint32_t *)gobj);
        if (D_80133350.on == 0 || D_80133374[0] < n * 32) {
            D_80133374[0] = n * 32;
            EGSDisplayPointSourceParams((uint8_t *)&D_80133350, 500, (((n * 32) << 16) + ((n * 16) << 8)) + (n * 16));
            if (D_80133350.on == 0) {
                EGSDisplayPointSourceOn((uint32_t *)&D_80133350);
                mPointSrcLights[0] = 1;
            }
        }
    }
    if (p != 0) {
        p[0x2E] = 20;
        *(int16_t *)(p + 0x26) = floor;
    }
    return p;
}

void ParticleSparkShowerTime(int id, int a, int b, int c, int count)
{
    extern char *ParticleSparkShower(int, int, int);
    int i;
    char *p;
    for (i = 0; i < count; i++) {
        p = ParticleSparkShower(a, b, c);
        if (p) {
            p[47] = i;
            if (id >= 0 && ((*(uint8_t **)((uint8_t *)gGobjArray[id] + 8))[11] & 1))
                ((signed char *)p)[46] = -30;
        }
    }
}

char *ParticleSparkSphere(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    particleInitFlag = 0x8110;
    ParticleInitEmitterPoint(position);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(40, color);
    ParticleInitDirection(&direction, ((rand() & 3) << 15) | 0x7fff, 0);
    particleInitRadius = 8;
    particle = ParticleStart((rand() & 15) + 4, 7, 2);
    if (particle) {
        particle[44] = 3;
        *(short *)(particle + 36) = -5259;
    }
    return particle;
}

void ParticleSplash(int *position, int color)
{
    struct vec4 { int w[4]; };
    extern struct vec4 sf_splash_direction_8010a810;
    extern void ParticleInitLifeColorFade(int, int);
    extern int particleInitFlag;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitDirection(struct vec4 *, int, int);
    extern char *ParticleStart(int, int, int);
    struct vec4 direction = sf_splash_direction_8010a810;
    char *particle;
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 256;
    direction.w[1] = 6144;
    ParticleInitEmitterPoint(position);
    ParticleInitDirection(&direction, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        ((signed char *)particle)[0x2e] = -10;
        *(short *)(particle + 0x26) = position[1] - 8;
    }
}

char *ParticleWood(int *position, int *normal, int color)
{
    extern int particleInitFlag;
    extern short particleInitRadius;
    extern void ParticleInitEmitterPoint(int *);
    extern void ParticleInitLifeColorFade(int, int);
    extern void ParticleInitNegativeDirection(int *, int, int);
    extern char *ParticleStart(int, int, int);
    extern int rand(void);
    int n[4];
    char *particle;
    ParticleInitEmitterPoint(position);
    GTEMath_VectorNormal((void *)normal, (void *)n);
    ParticleInitEmitterPoint(position);
    ParticleInitLifeColorFade(5, color);
    particleInitFlag = 0x8020;
    ParticleInitNegativeDirection(n, 32767, 0);
    particle = ParticleStart(8, 7, 1);
    if (particle) {
        *(short *)(particle + 36) = 0;
        ParticleInitAngle(1365, 0, 255);
        ParticleInitLifeColorFade(10, color);
        ParticleInitNegativeDirection(n, ((rand() & 3) << 16) | 0xfff, 0);
        particleInitRadius = 10;
        particle = ParticleStart((rand() & 3) + 1, 7, 2);
        if (particle)
            particle[44] = 3;
    }
    return particle;
}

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

void particleGlassVRamSetup(int x, int y, int w, int h, int clutX, int clutY, int mode)
{
    extern short gtVRamW, gtVRamX, gtVRamY, gtVRamH, gtVRamTP, gtCLUT;
    gtVRamW = w;
    gtVRamX = x;
    gtVRamY = y;
    gtVRamH = h;
    gtVRamTP = GetTPage(1, mode, x, y);
    gtCLUT = (clutY << 6) | ((clutX >> 4) & 0x3f);
}

/* particleGlassTexture: sets the three uv pairs (and CLUT / tpage words) of a glass-shard triangle by mapping its screen points into the glass texture rectangle: u = gtVRamX + (x - D_8011F7B2) * gtVRamW / D_8011F7B6 made page-relative and doubled, v = gtVRamY + gtVRamH - (y - D_8011F7B4) * gtVRamH / D_8011F7B8. Statement form of the SF1 claude/sf1-match-main round-4 body (offsets added in the same expression as the division) on the SF2 symbols */
void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern uint16_t gtVRamTP;
    extern int16_t gtCLUT;
    extern int16_t gtVRamX;
    extern int16_t gtVRamY;
    extern int16_t gtVRamW;
    extern int16_t gtVRamH;
    extern int16_t D_8011F7B2;
    extern int16_t D_8011F7B4;
    extern int16_t D_8011F7B6;
    extern int16_t D_8011F7B8;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = gtVRamX + (x0 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y0 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv0;
    page = gtVRamTP & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtCLUT;
    u = gtVRamX + (x1 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y1 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtVRamTP;
    u = gtVRamX + (x2 - D_8011F7B2) * gtVRamW / D_8011F7B6;
    v = gtVRamY + gtVRamH - (y2 - D_8011F7B4) * gtVRamH / D_8011F7B8;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}

/* ParticleBuildGlass: Builds the shattered-glass particle polygons: random shard triangles over the pane, each oriented with ratan2 and sized with SquareRoot0. */
typedef struct { int32_t x, y, z; } GlassVec; void ParticleBuildGlass(uint8_t *shard, GlassVec *start, GlassVec *delta, GlassVec *end, int32_t kind,
                        int32_t textured)
{
    extern int rand(void);
    extern int32_t ratan2(int32_t y, int32_t x);
    extern int32_t SquareRoot0(int32_t a);
    extern void func_8007282C(uint8_t *poly, int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                     int32_t x2, int32_t y2);
    GlassVec *pos = (GlassVec *)shard;
    int32_t midX, midY, midZ;
    int32_t cx, cy, cz;
    int32_t ax, ay, az;
    int32_t bx, by, bz;
    int32_t tx, ty, tz;
    int32_t r, tmp;

    midX = (start->x + (delta->x >> 1) + end->x) >> 1;
    midY = (start->y + (delta->y >> 1) + end->y) >> 1;
    midZ = (start->z + (delta->z >> 1) + end->z) >> 1;
    pos->x = (start->x + (delta->x >> 1) + midX) >> 1;
    cx = pos->x;
    cy = (start->y + (delta->y >> 1) + midY) >> 1;
    pos->y = cy;
    cz = (start->z + (delta->z >> 1) + midZ) >> 1;
    pos->z = cz;
    ax = start->x - cx;
    az = start->z - cz;
    bx = ax + delta->x;
    bz = az + delta->z;
    ay = start->y - cy;
    by = ay + delta->y;
    r = (rand() & 0xF) + 8;
    tx = ((midX - cx) * r) >> 3;
    tz = ((midZ - cz) * r) >> 3;
    ty = ((midY - cy) * r) >> 3;
    if (kind == 6) {
        tmp = ax; ax = az; az = tmp;
        tmp = bx; bx = bz; bz = tmp;
        tmp = tx; tx = tz; tz = tmp;
        cx = cz;
    }
    if (textured)
        func_8007282C(shard + 0x30, cx + ax, cy + ay, cx + bx, cy + by, cx + tx, cy + ty);
    else
        *(int16_t *)(shard + 0x36) = 3;
    *(int16_t *)(shard + 0x58) = ratan2(ay, ax);
    *(int16_t *)(shard + 0x5A) = SquareRoot0(ay * ay + ax * ax);
    *(int16_t *)(shard + 0x5C) = az;
    *(int16_t *)(shard + 0x2A) = ratan2(by, bx);
    *(int16_t *)(shard + 0x5E) = SquareRoot0(by * by + bx * bx);
    *(int16_t *)(shard + 0x60) = bz;
    *(int16_t *)(shard + 0x2C) = ratan2(ty, tx);
    *(int16_t *)(shard + 0x62) = SquareRoot0(ty * ty + tx * tx);
    *(int16_t *)(shard + 0x64) = tz;
    *(int16_t *)(shard + 0x24) = 0;
}

unsigned int particleMakeMask(int value)
{
    extern int Lzc(int);
    unsigned int mask = 0;
    if (value != 0) {
        if (value < 0)
            value = -value;
        mask = 0x7fffffffU >> Lzc(value);
    }
    return mask;
}

void *ParticleGlassPaneWallShatter(int32_t shooter, uint8_t *object, int32_t *low,
                                  int32_t *high, const int32_t *direction)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct {
        int16_t x, y, width, height, clutX, clutY, pad[2];
    } Texture;
    typedef struct Particle {
        int32_t x, y, z;
        struct Particle *next;
        int32_t dx, dy, dz;
        uint8_t pad[8];
        uint16_t random;
        uint16_t pad2;
        uint8_t shade;
        uint8_t pad3;
        uint16_t angle, rotation;
        uint8_t pad4[2];
        uint8_t polygon[40];
        uint16_t colors[7];
    } Particle;
    typedef struct {
        Particle *first;
        uint8_t pad[32];
        int16_t angle;
        uint8_t pad2[6];
        uint8_t size, plane, special;
    } Group;
    extern uint8_t *gameObjectsInfo;
    extern uint8_t **glassObjects __asm__("gGobjArray");
    extern int16_t *gPlayerInfo, *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t glassLevel;
    extern int16_t D_8011F7B2, D_8011F7B4, D_8011F7B6, D_8011F7B8;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void particleGlassVRamSetup(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern int32_t EGSDisplayGetGMDTextureInfo(int32_t, Texture *);
    extern int32_t particleMakeMask(int32_t);
    extern void ParticleInitDirectionZero(void);
    extern void ParticleInitEmitterMask(Vector *, Vector *);
    extern Group *glassParticleStart(int32_t, int32_t, int32_t) __asm__("ParticleStart");
    extern void particleGlassTexture(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    struct {
        Vector center, size, normal;
        Texture texture;
    } frame;
    register int32_t plane __asm__("$21") = shooter;
    register int32_t *corner __asm__("$20") = low;
    register int32_t *other __asm__("$19") = high;
    register uint32_t textured __asm__("$22") = 0;
    register int32_t shift __asm__("$23") = 1;
    int32_t special;
    register int32_t extentX __asm__("$17");
    register int32_t extentY __asm__("$18");
    register int32_t extentZ __asm__("$16");
    register int32_t push __asm__("$19");
    register Group *group __asm__("$17");
    register volatile Particle *shard __asm__("$16");
    uint8_t kind;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define TEX_BOUNDS(x, y, w, h) do { \
    register int32_t textureX __asm__("$2") = (x); \
    register int32_t textureY __asm__("$3") = (y); \
    __asm__("" : "=r"(textureX), "=r"(textureY) : "0"(textureX), "1"(textureY)); \
    *(volatile int16_t *)&D_8011F7B6 = (w); \
    *(volatile int16_t *)&D_8011F7B8 = (h); \
    *(volatile int16_t *)&D_8011F7B2 = textureX; \
    *(volatile int16_t *)&D_8011F7B4 = textureY; \
} while (0)
    KEEP(plane);
    KEEP(corner);
    KEEP(other);
    KEEP(textured);
    KEEP(shift);
    __asm__("" : : "m"(frame));
    kind = gameObjectsInfo[S16(object, 2) * 76 + 42];
    special = 0;
    if (kind == 97) {
        if (glassLevel == 16)
            particleGlassVRamSetup(480, 416, 16, 32, 768, 494, 0);
        else if (glassLevel == 17)
            particleGlassVRamSetup(480, 288, 16, 32, 768, 494, 0);
        else if (glassLevel == 8)
            particleGlassVRamSetup(752, 480, 16, 32, 768, 491, 0);
        textured = 0x10000;
        shift = 2;
        special = 16;
    } else {
        register int32_t otherKind __asm__("$2") = 125;
        KEEP(otherKind);
        if (kind == otherKind && glassLevel == 8) {
            particleGlassVRamSetup(624, 448, 32, 64, 768, 508, 0);
            textured = 0x10000;
        } else if (object) {
            uint8_t *model = PTR(PTR(object, 8), 16);
            if ((*(uint32_t *)(model + 40) & 0x4000000U) &&
                EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 32), &frame.texture) == 0) {
                textured = 0x10000;
                particleGlassVRamSetup(frame.texture.x, frame.texture.y, frame.texture.width,
                                       frame.texture.height, frame.texture.clutX, frame.texture.clutY, 1);
            }
        }
    }

    {
        register int32_t maxX __asm__("$2") = other[0];
        register int32_t minX __asm__("$3") = corner[0];
        register int32_t minZ __asm__("$5") = corner[2];
        register int32_t maxY __asm__("$3");
        register int32_t minY __asm__("$2");
        register int32_t maxZ __asm__("$2");
        __asm__("" : "=r"(maxX), "=r"(minX), "=r"(minZ) : "0"(maxX), "1"(minX), "2"(minZ));
        maxX -= minX;
        KEEP(maxX);
        extentX = maxX;
        if (maxX < 0)
            extentX = -extentX;
        KEEP(extentX);
        maxY = other[1];
        minY = corner[1];
        __asm__("" : "=r"(maxY), "=r"(minY) : "0"(maxY), "1"(minY));
        maxY -= minY;
        KEEP(maxY);
        maxZ = other[2];
        KEEP(maxZ);
        extentY = maxY;
        if (maxY < 0)
            extentY = -extentY;
        KEEP(extentY);
        maxZ -= minZ;
        KEEP(maxZ);
        extentZ = maxZ;
        if (maxZ < 0)
            extentZ = -extentZ;
        KEEP(extentZ);
    }
    /* Each later call stores the preceding result in its PSX delay slot.
       The pinned mask helper and Lzc only use v0, v1, a0 and ra. */
    __asm__ volatile(".set\tnoreorder\n\tjal particleMakeMask\n\tmove $4,%3\n\t"
                     "move $4,%4\n\tjal particleMakeMask\n\tsw $2,%0\n\t"
                     "move $4,%5\n\tjal particleMakeMask\n\tsw $2,%1\n\tsw $2,%2\n\t.set\treorder"
                     : "=m"(frame.size.x), "=m"(frame.size.y), "=m"(frame.size.z)
                     : "r"(extentX), "r"(extentY), "r"(extentZ)
                     : "$2", "$3", "$4", "$31", "memory");
    frame.center.x = (corner[0] + other[0]) >> 1;
    frame.center.y = (corner[1] + other[1]) >> 1;
    frame.center.z = (corner[2] + other[2]) >> 1;
    if (plane >= 0) {
        uint8_t *actor = glassObjects[plane];
        uint8_t *matrix;
        if (plane == gPlayerInfo[1] || (gMultiPlayerFlag && plane == gPlayer2Info[1]))
            matrix = PTR(PTR(PTR(PTR(actor, 32), 224), 0), 0);
        else
            matrix = PTR(PTR(actor, 8), 12);
        frame.normal.x = S16(matrix, 4);
        frame.normal.y = S16(matrix, 10);
        __asm__("" : : "m"(frame.normal.y));
        frame.normal.z = S16(matrix, 16);
        frame.normal.y = -frame.normal.y;
    } else {
        frame.normal = *(const Vector *)direction;
    }
    if (extentZ < extentX && extentZ < extentY) {
        plane = 3;
        push = frame.normal.z < 0 ? -16 : 16;
        extentZ = extentY;
        if (textured) {
            TEX_BOUNDS(corner[0], corner[1], extentX, extentY);
            __asm__ volatile ("# XY bounds" : : : "memory");
        }
    } else if (extentX < extentZ && extentX < extentY) {
        plane = 6;
        push = frame.normal.x < 0 ? -16 : 16;
        extentX = extentZ;
        if (textured)
            TEX_BOUNDS(corner[2], corner[1], extentZ, extentY);
        extentZ = extentY;
    } else {
        plane = 5;
        push = frame.normal.y < 0 ? -16 : 16;
        if (textured)
            TEX_BOUNDS(corner[0], corner[2], extentX, extentZ);
    }
    ParticleInitDirectionZero();
    ParticleInitEmitterMask(&frame.center, &frame.size);
    ParticleInitAngle(0x555, 0, 0);
    __asm__ volatile(".set\tnoreorder\n\tbeq %0,$0,1f\n\taddiu $4,$0,4\n\t"
                     "lui $5,0x3f\n\tj 2f\n\tori $5,$5,0x3f3f\n"
                     "1:\n\tlui $5,0xbf\n\tori $5,$5,0x9f9f\n"
                     "2:\n\tjal ParticleInitLifeColor\n\tnop\n\t.set\treorder"
                     : : "r"(textured)
                     : "$2", "$3", "$4", "$5", "$6", "$7", "$31", "memory");
    particleInitFlag = textured | 32;
    particleInitRadius = 6;
    group = glassParticleStart((extentX + extentZ) >> 2, 7, 3);
    KEEP(group);
    if (group) {
        register int32_t upShift __asm__("$20");
        register int32_t size __asm__("$2") = 6;
        shard = group->first;
        KEEP(shard);
        group->plane = plane;
        group->special = special;
        group->angle = 0;
        group->size = size;
        if (!shard)
            goto done;
        {
            register int32_t wordBits __asm__("$2") = 12;
            KEEP(wordBits);
            upShift = wordBits - shift;
        }
        KEEP(upShift);
        do {
            register int32_t tx __asm__("$7");
            register int32_t ty __asm__("$8");
            register int32_t xVelocity __asm__("$2");
            if (plane == 3) {
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t center __asm__("$3");
                tx = shard->x;
                x = shard->x;
                center = frame.center.x;
                ty = shard->y;
                x -= center;
                KEEP(x);
                y = shard->y;
                shard->dx = x >> shift;
                x = frame.center.y;
                shard->dz = push;
                y -= x;
                xVelocity = shard->dx;
                ((Particle *)shard)->dy = (uint32_t)y << upShift;
            } else if (plane == 6) {
                register int32_t coord __asm__("$2") = shard->y;
                register int32_t center __asm__("$3");
                shard->dx = push;
                center = frame.center.y;
                tx = shard->z;
                shard->dy = (uint32_t)(coord - center) << upShift;
                coord = shard->z;
                center = frame.center.z;
                ty = shard->y;
                xVelocity = (coord - center) >> shift;
                ((Particle *)shard)->dz = xVelocity;
            } else {
                register int32_t vertical __asm__("$2") = (uint32_t)push << 12;
                register int32_t coord __asm__("$3");
                register int32_t center __asm__("$4");
                KEEP(vertical);
                tx = shard->x;
                coord = shard->x;
                center = frame.center.x;
                shard->dy = vertical;
                shard->dx = (coord - center) >> shift;
                coord = shard->z;
                vertical = frame.center.z;
                ty = shard->z;
                coord -= vertical;
                KEEP(coord);
                xVelocity = shard->dx;
                shard->dz = coord >> shift;
            }
            KEEP(xVelocity);
            xVelocity = -xVelocity;
            KEEP(xVelocity);
            shard->shade = xVelocity * 2;
            shard->angle = 0x555;
            shard->colors[0] = 0;
            shard->colors[1] = 6;
            shard->colors[2] = 0;
            shard->colors[3] = 6;
            shard->colors[4] = 0;
            shard->rotation = 0xaaa;
            shard->colors[5] = 6;
            ((Particle *)shard)->colors[6] = 0;
            if (textured) {
                register uint8_t *poly __asm__("$4") = (uint8_t *)shard->polygon;
                register int32_t left __asm__("$5"), top __asm__("$6"), bottom __asm__("$2");
                KEEP(poly);
                left = tx - 6;
                KEEP(left);
                top = ty - 6;
                KEEP(top);
                tx += 6;
                KEEP(tx);
                bottom = ty + 6;
                KEEP(bottom);
                particleGlassTexture(poly, left, top, tx, top, left, bottom);
            }
            shard->random = rand();
            shard = shard->next;
        } while (shard);
    }
done:
    {
        register void *result __asm__("$2");
        __asm__("move %0,%1" : "=r"(result) : "r"(group));
        return result;
    }
#undef TEX_BOUNDS
#undef S16
#undef PTR
#undef KEEP
}

/* ===== ParticleGlassPaneWall (SF2 0x80073430) ===== */
/* ParticleGlassPaneWall: SYPHON.MAP name. Port of the matched SF3 routine (SF3
   src/recovered/particle_glass_pane_wall.c) without SF3's level-specific shatter and floor cases. */
void *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPgVec;
    typedef struct { int32_t x; int32_t y; int32_t z; } SfPgVec3;
    typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; int16_t clut_x; int16_t clut_y; int16_t pad[2]; } SfPgTexture;
    typedef struct SfPgParticle {
        uint8_t pad00[0xC];
        struct SfPgParticle *next;
        uint8_t pad10[4];
        int32_t fall;
        uint8_t pad18[0x10];
        int8_t shade;
    } SfPgParticle;
    typedef struct {
        SfPgParticle *first;
        uint8_t pad04[0x20];
        int16_t angle;
        int16_t floor;
        uint8_t pad28[5];
        uint8_t mode;
        uint8_t flag;
    } SfPgGroup;
    typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } SfPgPath;

    extern SfPgVec sf_splash_direction_8010a810;
    extern uint8_t **sfPgGobjs __asm__("gGobjArray");
    extern int16_t *gPlayerInfo;
    extern int16_t *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern int16_t numActiveParticles;
    extern int16_t D_8011F7B2;
    extern int16_t D_8011F7B4;
    extern int16_t D_8011F7B6;
    extern int16_t D_8011F7B8;
    extern int abs(int);
    extern int32_t EGSDisplayGetGMDTextureInfo(int32_t texture, SfPgTexture *out);
    extern void particleGlassVRamSetup(int32_t x, int32_t y, int32_t w, int32_t h, int32_t clut_x, int32_t clut_y, int32_t mode);
    extern void LevelGetPathInfo(int32_t id, int32_t *type, SfPgPath **path);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t particleMakeMask(int32_t extent);
    extern void ParticleInitEmitterMask(SfPgVec *origin, SfPgVec *mask);
    extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, SfPgVec *size);
    extern void ParticleInitDirection(SfPgVec *dir, int32_t a, int32_t b);
    extern SfPgGroup *sfPg_ParticleStart(int32_t count, int32_t type, int32_t mode) __asm__("ParticleStart");
    extern void ParticleBuildGlass(SfPgParticle *p, SfPgVec *pos, SfPgVec *edge, SfPgVec *center, int32_t plane, int32_t textured);
    SfPgVec center;
    SfPgVec size;
    SfPgVec push = sf_splash_direction_8010a810;
    SfPgVec delta;
    SfPgTexture tex;
    int32_t type;
    SfPgPath *path;
    int32_t id;
    /* Register-variable hint carried over from the matched SF3 routine (emits no instructions):
       retail keeps g in $s3, sharing it with the pane height; without it gcc 2.7.2 swaps $s3/$s4. */
    register SfPgGroup *g __asm__("$19");
    SfPgGroup *p;
    SfPgParticle *s;
    uint8_t *model;
    int32_t flag;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    flag = 0;
    textured = 0;
    if (obj != 0 && (*(uint32_t *)((model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10)) + 0x28) & 0x4000000)
        && EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 0x20), &tex) == 0) {
        textured = 0x10000;
        particleGlassVRamSetup(tex.x, tex.y, tex.w, tex.h, tex.clut_x, tex.clut_y, 1);
    }
    id = *(int16_t *)(obj + 2);
    dx = abs(max[0] - min[0]);
    path = 0;
    dy = max[1] - min[1];
    LevelGetPathInfo(id, &type, &path);
    if (path != 0) {
        floor = path->point->y + 0x20;
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if ((shooter == gPlayerInfo[1] || (gMultiPlayerFlag != 0 && shooter == gPlayer2Info[1]))
            && particleFloorY < floor - 0x20)
            flag = 16;
        floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    particleInitRadius = size.y >> 2;
    if (shooter >= 0) {
        SfPgVec3 spos;
        int32_t *at = (int32_t *)*(uint8_t **)(*(uint8_t **)(sfPgGobjs[shooter] + 8) + 0xC);
        spos.x = at[5];
        spos.y = at[6];
        spos.z = at[7];
        spos.y = -spos.y;
        delta.x = spos.x - center.x;
        delta.y = spos.y - center.y;
        delta.z = spos.z - center.z;
    } else {
        delta = *(SfPgVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (textured) {
            D_8011F7B2 = min[0];
            D_8011F7B4 = min[1];
            D_8011F7B6 = dx;
            D_8011F7B8 = dy;
        }
    } else {
        plane = 6;
        if (textured) {
            D_8011F7B2 = min[2];
            D_8011F7B4 = min[1];
            D_8011F7B6 = dz;
            D_8011F7B8 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size);
    ParticleInitAngle(0x555, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xBF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    particleInitFlag = textured | 0x581;
    ParticleInitDirection(&push, 0x1FF, 0);
    g = sfPg_ParticleStart((rows + cols) * 2, 7, 3);
    if (g != 0) {
        g->flag = flag;
        g->floor = floor;
    }
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        ParticleInitDirection(&push, 0, 0);
        particleInitRadius = size.y >> 3;
        p = sfPg_ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2996;
            p->floor = floor;
        }
        p = sfPg_ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        SfPgVec pos;
        SfPgVec edge;

        g->mode = plane;
        rand();
        stepY = (max[1] - min[1]) / rows;
        edge.x = 0;
        edge.z = 0;
        pos.y = min[1];
        for (i = 0; i < rows; i++) {
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            pos.x = min[0];
            pos.z = min[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = -(rand() & 0x1F);
            s = s->next;
            if (s == 0)
                return g;
            pos.x = max[0];
            pos.z = max[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = rand() & 0x1F;
            s = s->next;
            if (s == 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        edge.y = 0;
        pos.x = min[0];
        pos.z = min[2];
        for (i = 0; i < cols; i++) {
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            pos.y = max[1];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            s = s->next;
            if (s == 0)
                return g;
        }
    }
    return g;
}

/* 0x80076110: ParticleGlassPaneCeiling (MAP order: after ParticleGlassPaneWall 0x8007587C).
 * Shatters a ceiling glass pane: resolves the drop floor from the object's path (or ParticleFindFloor), sizes the emitter from the pane extents, spawns the shard group plus two
 * dust puffs when the particle budget allows, then seeds the two pane edge rows through ParticleBuildGlass
 * with a random fall speed and shade. Shape follows SF1's matched ParticleGlassPaneWall (0x80052480);
 * reconstructed against US retail. Built with --expand-div (div trap checks present in retail). */
#include <stdint.h>
void *ParticleGlassPaneCeiling(int32_t id, int32_t gobjId, int32_t *min, int32_t *max)
{
typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } GlassVec;
typedef struct GlassParticle {
    uint8_t pad00[0x0C];
    struct GlassParticle *next;
    uint8_t pad10[4];
    int32_t fall;
    uint8_t pad18[0x10];
    uint8_t shade;
} GlassParticle;
typedef struct {
    GlassParticle *first;
    uint8_t pad04[0x20];
    int16_t angle;
    int16_t floor;
    uint8_t pad28[5];
    uint8_t mode;
} GlassGroup;
typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } GlassPath;

extern int32_t D_80114D70[];
extern int32_t particleInitFlag;
extern int16_t particleInitRadius;
extern int16_t numActiveParticles;
extern int rand(void);
extern int abs(int);
extern void LevelGetPathInfo(int32_t id, int32_t *type, GlassPath **path);
extern int32_t ParticleFindFloor(int32_t y);
extern int32_t particleMakeMask(int32_t extent);
extern void ParticleInitEmitterMask(GlassVec *origin, GlassVec *mask);
extern void ParticleInitDirection(int32_t *dir, int32_t a, int32_t b);
extern GlassGroup *ParticleStart(int32_t count, int32_t type, int32_t mode);
extern void ParticleBuildGlass(GlassParticle *p, GlassVec *pos, GlassVec *edge, GlassVec *center, int32_t plane, int32_t textured);


    GlassVec center;
    GlassVec size;
    int32_t type;
    GlassPath *path;
    GlassGroup *g;
    GlassGroup *p;
    GlassParticle *s;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t cols;
    int32_t rows;
    int32_t shade;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    path = 0;
    LevelGetPathInfo(gobjId, &type, &path);
    if (path != 0)
        floor = path->point->y + 0x20;
    else
        floor = ParticleFindFloor(min[1]);
    dx = abs(max[0] - min[0]);
    dy = abs(max[1] - min[1]);
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    cols = (rand() & 3) + 1;
    rows = (rand() & 3) + 1;
    ParticleInitEmitterMask(&center, &size);
    ParticleInitAngle(0x555, 0, 0);
    ParticleInitLifeColor(1, 0xBF9F9F);
    particleInitFlag = 0x581;
    ParticleInitDirection(D_80114D70, 0, 0);
    particleInitRadius = size.x >> 2;
    g = ParticleStart((cols + rows) * 2, 7, 3);
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        particleInitRadius = size.x >> 4;
        p = ParticleStart(6, 7, 2);
        if (p != 0)
            p->angle = -0x2996;
        particleInitRadius = size.x >> 3;
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        GlassVec pos;
        GlassVec edge;
        g->mode = 3;
        g->floor = floor;
        shade = rand() & 0x3F;
        stepY = (max[1] - min[1]) / cols;
        stepX = (max[0] - min[0]) / cols;
        edge.z = 0;
        pos.x = min[0];
        pos.y = min[1];
        for (i = 0; i < cols; i++) {
            pos.z = min[2];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.y = (r * stepY) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            pos.z = max[2];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            pos.x += stepX;
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            s = s->next;
            if (s == 0)
                return g;
        }
        stepY = (max[1] - min[1]) / rows;
        stepZ = (max[2] - min[2]) / rows;
        edge.x = 0;
        pos.y = min[1];
        pos.z = min[2];
        for (i = 0; i < rows; i++) {
            pos.x = min[0];
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            pos.x = max[0];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, 3, 0);
            pos.y += stepY;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = shade >> (r & 1);
            s = s->next;
            if (s == 0)
                return g;
        }
        }
    return g;
}
