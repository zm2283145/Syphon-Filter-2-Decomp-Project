#include "sf/recovered.h"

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
