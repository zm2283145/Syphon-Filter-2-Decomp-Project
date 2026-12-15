#include "sf/recovered.h"

/* AUTHORED name: OBJ_RAIN.BNR +0x0000 (no SYPHON.MAP symbol). RAIN message dispatcher: kill (9) frees the group, 0x18 spawns a burst, 0x11/4 resets the wind vector and starts the rain. */
void OBJ_RAIN_0000(uint8_t *msg)
{
    typedef struct { int32_t x, y, z, pad; } RainVec;
    extern int32_t D_8011F804;
    extern uint8_t D_8011F828;
    extern uint8_t D_8011F82C;
    extern uint8_t externalWindFlag;
    extern RainVec particleWind;
    extern const RainVec OBJ_RAIN_D_0F30;
    extern uint8_t OBJ_RAIN_D_0F78;
    extern uint8_t OBJ_RAIN_D_0FA0;
    extern void OBJ_RAIN_03D4(int32_t group);
    extern void OBJ_RAIN_0C18(int32_t which);
    extern void OBJ_RAIN_0394(void);
    extern void OBJ_RAIN_01C4(int32_t value);
    RainVec wind;
    int32_t type = *(uint16_t *)msg;

    if (type == 9) {
        OBJ_RAIN_03D4(D_8011F804);
    } else if (type == 0x18) {
        OBJ_RAIN_0C18(*(int32_t *)(msg + 4));
    } else if (type == 0x11 || type == 4) {
        wind = OBJ_RAIN_D_0F30;
        OBJ_RAIN_0394();
        externalWindFlag = 1;
        particleWind.x = wind.x;
        particleWind.y = wind.y;
        particleWind.z = wind.z;
    } else if (type == 2) {
        type = 0x10;
        OBJ_RAIN_D_0F78 = 0;
        OBJ_RAIN_D_0FA0 = 0;
    }
    if (type == 0x10 || type == 5) {
        OBJ_RAIN_01C4(*(int32_t *)(msg + 8));
        type = 0x19;
    }
    if (type == 0x19) {
        D_8011F82C = 1;
        D_8011F828 = 1;
    }
}

/* AUTHORED name: OBJ_RAIN.BNR +0x0140 (no SYPHON.MAP symbol). Animates the rain sway angle from two module phase counters through the cosine table. The allocation starts at +0x140 (the earlier +0x144 boundary guess missed the HI16 load in the first slot). */
void OBJ_RAIN_0140(uint8_t *obj)
{
    extern int16_t cosTable[];
    extern int16_t OBJ_RAIN_D_0F80;
    extern int16_t OBJ_RAIN_D_0F88;
    int32_t a;
    int32_t b;
    int32_t x;
    int32_t y;

    a = OBJ_RAIN_D_0F80;
    OBJ_RAIN_D_0F80 += 0xC0;
    x = -cosTable[((a + 1024) >> 7) & 31] >> 3;
    b = OBJ_RAIN_D_0F88;
    OBJ_RAIN_D_0F88 += 0x100;
    y = (-cosTable[((b + 1024) >> 7) & 31] >> 3) - 0x4000;
    *(int16_t *)(obj + 0x24) = x + y;
}

/* AUTHORED name: OBJ_RAIN.BNR +0x01C4 (no SYPHON.MAP symbol). Creates the rain particle group once, seeding position, direction and mask from the module tables. */
void OBJ_RAIN_01C4(int32_t value)
{
    typedef struct { int32_t x, y, z, pad; } RainVec;
    extern int32_t D_8011F804;
    extern uint8_t D_8011F828;
    extern int16_t D_8011F6B0;
    extern int32_t particleInitFlag;
    extern uint8_t *gPlayerInfo;
    extern const RainVec OBJ_RAIN_D_0F30;
    extern const RainVec OBJ_RAIN_D_0F40;
    extern uint8_t OBJ_RAIN_D_0F78;
    extern uint8_t OBJ_RAIN_D_0FA0;
    extern void ObjectIDGetPosition(int16_t id, RainVec *pos);
    extern void ParticleInitEmitterMask(RainVec *emitter, RainVec *mask);
    extern void ParticleInitDirection(RainVec *direction, int32_t spread, int32_t zero);
    extern uint8_t *ParticleStart(int32_t a, int32_t b, int32_t c);
    RainVec mask;
    RainVec pos;
    RainVec dir;
    int32_t kind;
    uint8_t *info;
    uint8_t *group;

    D_8011F828 = 1;
    if (D_8011F804 != 0)
        return;
    kind = 0x46;
    mask = OBJ_RAIN_D_0F40;
    pos = OBJ_RAIN_D_0F30;
    dir = OBJ_RAIN_D_0F30;
    info = (uint8_t *)(value * 76 + (int32_t)gameObjectsInfo);
    if (*(uint16_t *)(info + 0x4A) & 1)
        OBJ_RAIN_D_0F78 = 1;
    if (*(uint16_t *)(info + 0x4A) & 2) {
        OBJ_RAIN_D_0FA0 = 1;
        kind = 2;
    }
    ObjectIDGetPosition(*(int16_t *)(gPlayerInfo + 2), &pos);
    pos.y += 0x1FF;
    ParticleInitEmitterMask(&pos, &mask);
    ParticleInitLifeColor(1, 0x202020);
    particleInitFlag = 0x2000400;
    ParticleInitDirection(&dir, 0, 0);
    group = ParticleStart(kind, 1, 1);
    *(int32_t *)(group + 0x38) = 5;
    if (group != 0) {
        D_8011F804 = (int32_t)group;
        *(int16_t *)(group + 0x28) = D_8011F6B0 = value;
    }
}

/* OBJ_RAIN.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_rain_* section symbols. */

/* AUTHORED name: OBJ_RAIN.BNR +0x0394 (no SYPHON.MAP symbol). Frees the weather particle group; bal caller +0x94. */
void OBJ_RAIN_0394(void)
{
    extern int32_t D_8011F804;
    extern uint8_t D_8011F828;
    extern void ParticleGroupFree(int32_t group);
    D_8011F828 = 0;
    if (D_8011F804 != 0) {
        ParticleGroupFree(D_8011F804);
        D_8011F804 = 0;
    }
}

/* Authored name. OBJ_RAIN.BNR +0x3D4 updates the rain group and projects
 * streaks and splashes with the transform installed on first use. */
void OBJ_RAIN_03D4(int32_t groupAddress)
{
    uint8_t *group = (uint8_t *)groupAddress;
    typedef uint32_t Transform[24];
    extern Transform OBJ_RAIN_D_0458;
    extern uint8_t OBJ_RAIN_D_0F74;
    extern void EGSDisplayTransformWorldToScreen(void *, void *);
    extern void (*OBJ_RAIN_D_0F70)(void *, void *);
    extern void OBJ_RAIN_0140(uint8_t *);
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct Particle {
        int32_t x, y, z;
        struct Particle *next;
        int32_t vx, vy, vz, pad;
        uint32_t flags;
        int16_t life, remaining;
        uint8_t pad28, seed, pad2a[6];
    } Particle;
    typedef struct { uint32_t tag; uint16_t depth, pad; uint32_t flags, c0, xy0, c1, xy1; } Line;
    extern Vec particleWind;
    extern uint8_t *gPlayerInfo;
    extern uint8_t OBJ_RAIN_D_0FA0;
    extern uint16_t cameraFlags;
    extern int32_t particleWeatherZOffset(int32_t *, int32_t *);
    extern int32_t targetDistanceLimit, particleInHotboxCounter, particleHotboxDepth;
    extern int16_t *gLevData2;
    extern int32_t sf_particle_find_floor_override_8011f7c8;
    extern int16_t particleFloorY;
    extern int rand(void);
    extern void ParticleSplash(int32_t *, int32_t);
    Vec center, old, dir, screen, position;
    int32_t floor, dim, color, depth;
    register int32_t level __asm__("$3");
    int32_t xs, ys, zs;
    uint8_t *camera;
    register uint8_t *actor __asm__("$5");
    int16_t *s;
    SfFrame *frame;
    Particle *cur;

    if (!OBJ_RAIN_D_0F74) {
        register void *dest __asm__("$4") = OBJ_RAIN_D_0458;
        register void *src __asm__("$5") = EGSDisplayTransformWorldToScreen;
        register uint32_t count __asm__("$6") = sizeof(Transform) / sizeof(uint32_t);
        __asm__ volatile ("" : "=r"(dest), "=r"(src), "=r"(count)
                          : "0"(dest), "1"(src), "2"(count) : "$9", "$10", "$11");
        EGSMiscMemcpy(dest, src, count);
        {
            register void *entry __asm__("$8") = OBJ_RAIN_D_0458;
            /* Preserve the previous-pointer read before publishing the copy. */
            __asm__ volatile ("" : : "r"(OBJ_RAIN_D_0F70), "r"(entry));
            __asm__ volatile ("" : "=r"(OBJ_RAIN_D_0F70) : "0"(entry) : "$8");
        }
        OBJ_RAIN_D_0F74 = 1;
    }

    /* Retain the storage label and let GCC branch past the in-text object.
     * The copied transform occupies 24 words. These are data, never C credit. */
    __asm__ volatile ("" : : "i"(&&storage));
    goto ready;
storage:
    __asm__ volatile (".type OBJ_RAIN_D_0458,@object\n"
                      "OBJ_RAIN_D_0458:\n"
                      ".space %0\n"
                      ".size OBJ_RAIN_D_0458,.-OBJ_RAIN_D_0458"
                      : : "i"(sizeof(Transform)));
ready:
    camera = **(uint8_t ***)(*(uint8_t **)(gPlayerInfo + 32) + 224);
    cur = *(Particle **)group;
    OBJ_RAIN_0140(group);
    xs = particleWind.x >> 3;
    ys = (int16_t)(*(int16_t *)(group + 0x24) >> 8);
    if (!OBJ_RAIN_D_0FA0)
        zs = particleWind.z >> 3;
    else {
        xs = 0;
        zs = 0;
        ys /= 2;
    }
    actor = *(uint8_t **)(gPlayerInfo + 8);
    {
        register int16_t *light __asm__("$2") = *(int16_t **)(actor + 0x1c);
        level = (light[2] + light[3] + light[4]) >> 1;
    }
    if (level > 4096)
        level = 4096;
    level = (level >> 6) + 64;
    color = 0x50000000 | ((level << 16) + (level << 8) + level);
    level >>= 1;
    dim = (level << 16) + (level << 8) + level;
    if (cameraFlags & 16) {
        color &= 0xff00ff00;
        dim &= 0xff00;
    }
    frame = *(SfFrame **)(*(uint8_t **)(actor + 24) + 52);
    position.x = frame->x_14;
    position.y = frame->y_18;
    position.z = frame->z_1c;
    position.y = -position.y;
    depth = particleWeatherZOffset(&position.x, &dir.x) + 1;
    if (depth > targetDistanceLimit * 2 / 3) {
        if (particleInHotboxCounter < 20) {
            if (depth == particleHotboxDepth + 1)
                depth = 0;
        } else
            depth = -1;
    }
    {
        register int16_t *levels __asm__("$3") = gLevData2;
        levels += *levels;
        floor = *levels - 96;
    }
    if (sf_particle_find_floor_override_8011f7c8 != (int32_t)0x80000001)
        floor = sf_particle_find_floor_override_8011f7c8;
    {
        SfFrame *base = *(SfFrame **)camera;
        center.x = base->x_14;
        center.y = base->y_18;
        center.z = base->z_1c;
    }
    center.y = -center.y;
    s = *(int16_t **)camera;
    dir.x = s[2];
    dir.y = s[5];
    dir.z = s[8];
    dir.y = -dir.y;
    center.x += dir.x >> 3;
    center.y -= 320;
    center.z += dir.z >> 3;

    while (cur) {
        Particle *p = cur;
        Line *line = (Line *)(cur + 1);
        int32_t z;
        if (cur->remaining <= (cur->seed & 1)) {
            cur->x = center.x + (rand() & 1023) - 511;
            cur->z = center.z + (rand() & 1023) - 511;
            {
                int32_t y = ((cur->seed & 31) << 3) - 1023;
                cur->y = center.y - y;
            }
            if (OBJ_RAIN_D_0FA0) {
                cur->y = particleFloorY + 448;
                cur->vy = 0;
            }
            cur->remaining = 3;
        }
#define WRAP(axis, low, high) \
        if (p->axis < center.axis + low) { \
            p->axis += 1023; \
            if (!depth) p->flags |= 0x08000000; \
        } \
        if (p->axis > center.axis + high) { \
            p->axis -= 1023; \
            if (!depth) p->flags |= 0x08000000; \
        }
        WRAP(x, -511, 511)
        if (!OBJ_RAIN_D_0FA0) {
            WRAP(y, 0, 1023)
        }
        WRAP(z, -511, 511)
#undef WRAP
        old = *(Vec *)p;
        if (!OBJ_RAIN_D_0FA0)
            p->y += ys;
        else {
            p->y += p->vy;
            p->vy--;
            line->pad = 0;
        }
#define DRAW_LINE(endColor) \
        { \
            register int32_t total __asm__("$2") = screen.z + depth; \
            register int32_t adjust __asm__("$3") = *(int8_t *)(group + 46); \
            z = (total >> 2) - (total >> 4); \
            adjust -= 16; \
            z += adjust; \
        } \
        if (z < 0) z = 0; \
        line->c0 = color; \
        line->depth = z; \
        line->c1 = endColor; \
        ((uint8_t *)line)[15] |= 2
#define XY(xval) (-((uint32_t)screen.y << 16) + (uint16_t)(xval))
        if (p->y <= floor) {
            if (depth < 0 || (p->flags & 0x08000000)) {
                line->xy0 = line->xy1 = 0x04000400;
                p->remaining = 1;
                if (depth > 0)
                    p->flags &= ~0x08000000;
            } else if (OBJ_RAIN_D_0FA0) {
                ParticleSplash(&p->x, 0x20303c);
                p->remaining = 0;
            } else {
                int32_t width = 4 - p->remaining;
                p->y = floor;
                OBJ_RAIN_D_0F70(p, &screen);
                if (screen.z > 0) {
                    line->xy0 = XY(screen.x - width);
                    line->xy1 = XY(screen.x + width);
                    DRAW_LINE(color);
                } else
                    line->xy0 = line->xy1 = 0x04000400;
            }
            p->remaining--;
        } else {
            p->x += xs >> 2;
            p->z += zs >> 2;
            EGSDisplayTransformWorldToScreen(&old, &screen);
            if (screen.z > 0 && depth >= 0) {
                line->xy1 = XY(screen.x);
                OBJ_RAIN_D_0F70(p, &screen);
                if (screen.z > 0) {
                    line->xy0 = XY(screen.x);
                    DRAW_LINE(dim);
                } else
                    line->xy0 = line->xy1 = 0x04000400;
            } else
                line->xy0 = line->xy1 = 0x04000400;
        }
#undef XY
#undef DRAW_LINE
        cur = p->next;
    }
}

/* AUTHORED name: OBJ_RAIN.BNR +0x0C18 (no SYPHON.MAP symbol). Spawns a rain splash/drip burst for the given trigger using the module position, direction and mask tables. */
void OBJ_RAIN_0C18(int32_t which)
{
    typedef struct { int32_t x, y, z, pad; } RainVec;
    extern const RainVec OBJ_RAIN_D_0F50;
    extern const RainVec OBJ_RAIN_D_0F60;
    extern uint8_t OBJ_RAIN_D_0FA0;
    extern uint8_t particleHotboxFlag;
    extern int16_t numActiveParticles;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern uint8_t *gPlayerInfo;
    extern void ParticleInitLifeColorFade(int32_t life, int32_t color);
    extern void ParticleInitEmitterMask(RainVec *emitter, RainVec *mask);
    extern void ParticleInitDirection(RainVec *direction, int32_t spread, int32_t zero);
    extern uint8_t *ParticleStart(int32_t a, int32_t b, int32_t c);
    RainVec position;
    RainVec direction;
    RainVec mask;
    int32_t color;
    int32_t level;
    int32_t *m;
    int16_t *s;
    uint32_t *bits;
    int32_t bit;
    int32_t k;
    int32_t t;
    int32_t i;
    uint8_t *group;

    direction = OBJ_RAIN_D_0F50;
    mask = OBJ_RAIN_D_0F60;
    if (particleHotboxFlag != 0)
        return;
    if (numActiveParticles + 16 >= 90)
        return;
    if (OBJ_RAIN_D_0FA0 != 0) {
        color = 0x146446;
    } else {
        s = *(int16_t **)(*(uint8_t **)(gPlayerInfo + 8) + 0x1C);
        level = (s[2] + s[3] + s[4]) >> 1;
        if (level > 0x1000)
            level = 0x1000;
        level = (level >> 6) + 0x40;
        color = ((level + (level >> 2)) << 16) + (level << 8) + level;
    }
    k = which ? 7 : 1;
    m = ((int32_t **)*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 8) + 0x18))[k];
    position.x = m[5];
    position.y = m[6];
    position.z = m[7];
    position.y = -position.y;
    position.y = particleFloorY;
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(8, color);
    {
        int16_t *h = *(int16_t **)(*(uint8_t **)(gPlayerInfo + 8) + 0xC);
        direction.x = h[2];
        direction.y = h[5];
        direction.z = h[8];
    }
    direction.y = -direction.y;
    t = direction.x;
    direction.x = direction.z;
    direction.z = -t;
    bits = *(uint32_t **)(gPlayerInfo + 0x10);
    particleInitFlag = 0xD08;
    bit = 3;
    if ((uint32_t)bits & 3) {
        bit += ((uint32_t)bits & 3) * 8;
        bits = (uint32_t *)((uint32_t)bits & ~3);
    }
    {
        int32_t word = bit >> 5;
        int32_t shift = bit & 31;
        uint32_t one = 1;
        direction.y = (bits[word] & (one << shift)) ? 0x200 : 0x100;
    }
    position.x += direction.x >> 9;
    position.z += direction.z >> 9;
    for (i = 0; i < 2; i++) {
        ParticleInitEmitterMask(&position, &mask);
        ParticleInitDirection(&direction, 0x7FF, 3);
        group = ParticleStart(8, 7, 1);
        if (group != 0)
            *(int8_t *)(group + 0x2E) = -10;
        direction.x = -direction.x;
        direction.z = -direction.z;
        position.x += direction.z >> 8;
        position.z += direction.x >> 8;
    }
}
