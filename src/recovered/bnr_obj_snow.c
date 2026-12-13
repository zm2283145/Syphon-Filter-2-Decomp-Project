#include "sf/recovered.h"

/* OBJ_SNOW.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_snow_* section symbols. */

/* AUTHORED name: OBJ_SNOW.BNR +0x0774 (no SYPHON.MAP symbol). Same body as OBJ_RAIN_0394; bal caller +0x10C. */
void OBJ_SNOW_0774(void)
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

/* AUTHORED name: OBJ_SNOW.BNR +0x05E8 (no SYPHON.MAP symbol). Starts the snow particle group from the module direction static +0xE28 ($s7 base); bal caller +0x748. */
void *OBJ_SNOW_05E8(int32_t source)
{
    extern const SfOffset4 OBJ_SNOW_D_0E28;
    extern int16_t particleInitRadius;
    extern void ParticleInitDirection(SfOffset4 *direction, int32_t spread, int32_t zero);
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    SfOffset4 direction;
    uint8_t *group;
    direction = OBJ_SNOW_D_0E28;
    ParticleInitAngle(0x555, 0x3FF, 0xFF);
    ParticleInitLifeColor(3, 0);
    ParticleInitDirection(&direction, 0, 0);
    particleInitRadius = 8;
    group = ParticleStart(source, 2, 2);
    if (group != 0) {
        *(int32_t *)(group + 0x38) = 5;
        *(int16_t *)(group + 0x24) = -0xA46;
    }
    return group;
}

/* AUTHORED name: OBJ_SNOW.BNR +0x069C (no SYPHON.MAP symbol). Creates the snow emitter at the player (mask static +0xE38 via $s7) through +0x5E8; bal caller +0x26C. */
void OBJ_SNOW_069C(void)
{
    extern const SfOffset4 OBJ_SNOW_D_0E38;
    extern void *D_8011F804;
    extern uint8_t D_8011F828;
    extern uint8_t *gPlayerInfo;
    extern uint32_t particleInitFlag;
    extern void ObjectIDGetPosition(int32_t id, SfOffset4 *position);
    extern void ParticleInitEmitterMask(SfOffset4 *emitter, SfOffset4 *mask);
    extern void *OBJ_SNOW_05E8(int32_t source);
    SfOffset4 mask;
    SfOffset4 position;
    void *group;
    D_8011F828 = 2;
    if (D_8011F804 == 0) {
        mask = OBJ_SNOW_D_0E38;
        ObjectIDGetPosition(*(int16_t *)(gPlayerInfo + 2), &position);
        particleInitFlag = 0x2000400;
        position.word[0] <<= 4;
        position.word[1] <<= 4;
        position.word[2] <<= 4;
        ParticleInitEmitterMask(&position, &mask);
        group = OBJ_SNOW_05E8(0x46);
        if (group != 0)
            D_8011F804 = group;
    }
}

/* AUTHORED name: OBJ_SNOW.BNR +0x0330 (no SYPHON.MAP symbol). Updates the snow particle list relative to the player (or partner) position. */
void OBJ_SNOW_0330(int32_t id)
{
    typedef struct { int32_t x, y, z, pad; } SnowVec;
    typedef struct SnowP { int32_t x; int32_t y; int32_t z; struct SnowP *next; int32_t vx, vy, vz; uint8_t pad1c[0xA]; int16_t h26; uint8_t pad28[0x3C]; int16_t h64; } SnowP;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *D_8012AAD0;
    extern uint32_t particleInitFlag;
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint(SnowVec *v);
    extern void ParticleInitNegativeDirection(SnowVec *v, int32_t a, int32_t b);
    extern SnowP **ParticleInitEffectTexture(int32_t a, int32_t b, int32_t c);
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
    uint8_t *obj;
    int32_t *m;
    int16_t *h;
    SnowP **e;
    SnowP *p;
    int32_t set;
    SnowVec a;
    SnowVec b;

    obj = (uint8_t *)gGobjArray[id];
    if ((obj == gPlayerInfo || obj == D_8012AAD0) && *(int32_t *)(*(uint8_t **)(obj + 0x20) + 0x204) != 0)
        return;
    m = **(int32_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    a.x = m[5];
    a.y = m[6];
    a.z = m[7];
    a.y = -a.y + 11;
    h = **(int16_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    b.x = h[2];
    b.y = h[5];
    b.z = h[8];
    b.y = -b.y;
    ParticleInitLifeColorNoInfrared(8, 0x646464);
    ParticleInitEmitterPoint(&a);
    ParticleInitNegativeDirection(&b, 0, 3);
    particleInitFlag = 0;
    e = ParticleInitEffectTexture(6, 100, -1);
    if (e == 0)
        return;
    p = *e;
    set = testBit(*(uint32_t **)(obj + 0x10), 1) != 0;
    b.x = (p->vx >> 3) + (p->vx >> 5);
    b.y = (p->vy >> 3) + (p->vx >> 5);
    b.z = (p->vz >> 3) + (p->vz >> 5);
    while (p != 0) {
        p->vx += b.x;
        p->vy += b.y;
        p->vz += b.z;
        b.x <<= 1;
        b.y <<= 1;
        b.z <<= 1;
        p->x -= p->vx;
        p->z -= p->vz;
        if (!set)
            p->h64 = p->h64 > 1;
        p->h26 = p->h64 - (rand() & 3);
        p = p->next;
    }
    *((uint8_t *)e + 0x2E) = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(obj + 8)) + 20;
}
