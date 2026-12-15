#include "sf/recovered.h"

void particleGroupAdd(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    groupUpdateList[groupUpdateListIndex] = group[0x30];
    group[0x31] = groupUpdateListIndex;
    groupUpdateListIndex++;
    numActiveGroups++;
}

void particleGroupDelete(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    extern unsigned char *particleGroupPool;
    groupUpdateListIndex--;
    numActiveGroups--;
    groupUpdateList[group[0x31]] = groupUpdateList[groupUpdateListIndex];
    particleGroupPool[groupUpdateList[groupUpdateListIndex] * 60 + 0x31] = group[0x31];
    groupUpdateList[groupUpdateListIndex] = 255;
}

void particleDeletePoly(uint8_t *p, int sprite)
{
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0"); /* retail reaches gMultiPlayerFlag with lui here */
    extern uint8_t *camera;
    extern uint8_t *camera2;
    extern uint8_t *camera2Particle;
    if (sprite) {
        EGSDisplayDeleteSprite(camera, p + 48);
        if (gMultiPlayerFlagFar[0]) {
            EGSDisplayDeleteSprite(camera2, camera2Particle + p[41] * 96 + 4);
            (camera2Particle + p[41] * 96)[92] = 0;
        }
    } else {
        EGSDisplayDeletePoly((SfAddress)camera, p + 48);
        if ((*(unsigned int *)(p + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0])
            EGSDisplayDeletePoly((SfAddress)camera2, camera2Particle + p[41] * 96 + 4);
    }
}

void particleAddPoly(uint8_t *particle, int32_t sprite)
{
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void *camera;
    extern void *camera2;
    extern uint8_t *camera2Particle;

    camera = **(void ***)(*(uint8_t **)(*(uint8_t **)gPlayerInfo + 32) + 224);
    if (sprite) {
        EGSDisplayAddSprite(camera, particle + 48);
        if (gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x55C) + 32) + 224);
            EGSDisplayAddSprite(camera2, camera2Particle + particle[41] * 96 + 4);
            (camera2Particle + particle[41] * 96)[92] = 1;
        }
    } else {
        EGSDisplayAddPoly(camera, particle + 48);
        if ((*(uint32_t *)(particle + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x55C) + 32) + 224);
            EGSDisplayBuildTile1(camera2Particle + particle[41] * 96 + 4, 0, 400);
            EGSDisplayAddPoly(camera2, camera2Particle + particle[41] * 96 + 4);
        }
    }
}

/* ParticleFree: unlinks particle p from its group, deletes its poly, marks it dead, resets an emptied group (particleGroupDelete) and releases the particle's pool record. Port of the SF3 twin (SF3 claude/sf3-match-main dec71e6) with SF2's next pointer at +0x0C and SF2 data addresses */
void ParticleFree(struct SfParticleGroup {
    uint8_t *first;
    uint8_t pad04[4];
    uint32_t flags;
    uint8_t pad0c[0x20 - 0x0C];
    int16_t count;
    uint8_t pad22[6];
    int16_t light;
    uint8_t pad2a[2];
    uint8_t limit;
    uint8_t player2;
    uint8_t bias;
    uint8_t b2f;
    uint8_t pad30[4];
    int32_t mode;
    int32_t type;
} *group, uint8_t *p, uint8_t *prev)
{
    /* SF2 MAIN 0x8006CB4C (720 bytes), SYPHON.MAP prototype name. Ported from the SF3 twin (SF3 0x8006EFBC,
     * claude/sf3-match-main dec71e6); SF2 keeps the particle's next pointer at +0x0C (SF3: +0x1C). Unlinks particle p from
     * its group, deletes its poly, marks it dead, resets an emptied group and releases the particle's pool record
     * (2-bit camera field of the 116-byte record at D_8012FC9C[index]; free-slot hint D_8011F800). */
    typedef struct SfParticleGroup SfParticleGroup;
    typedef struct {
        uint8_t pad00[0x20];
        uint32_t rgb : 24;
        uint32_t active : 1;
        uint32_t cameras : 2;
        uint32_t rest : 5;
        int16_t angle;
        int16_t life;
        uint8_t pad28[116 - 0x28];
    } SfParticle;
    extern uint16_t numActiveParticles;
    extern SfParticleGroup *particleGroupPool;
    extern int16_t D_8011F7C0;
    extern uint8_t *fireLightGroup;
    extern int16_t D_8011F800;
    extern SfParticle D_8012FC9C[];
    extern void particleDeletePoly(uint8_t *p, int32_t both);
    extern void particleGroupDelete(uint8_t *group);
    uint8_t *next;
    uint32_t flags;
    int32_t i;

    if (group->mode != 6) {
        if (group->type != 4)
            particleDeletePoly(p, 0);
        else if (group->player2 || gMultiPlayerFlag)
            particleDeletePoly(p, 1);
    }
    *(int16_t *)(p + 0x26) = -0x8000;
    next = group->first;
    numActiveParticles--;
    if (p == next) {
        if ((group->first = *(uint8_t **)(p + 0x0C)) == 0) {
            group->count = 0;
            D_8011F7C0 = (group - particleGroupPool) / sizeof(SfParticleGroup);
            group->b2f = 0;
            group->player2 = 0;
            group->bias = 0;
            group->type = 5;
            if (fireLightGroup == (uint8_t *)group)
                fireLightGroup = 0;
            group->light = -1;
            group->limit = 0xFF;
            group->flags = 0;
            particleGroupDelete((uint8_t *)group);
        }
    } else {
        *(uint8_t **)(prev + 0x0C) = *(uint8_t **)(p + 0x0C);
    }
    flags = *(uint32_t *)(p + 0x20);
    i = p[0x29];
    *(uint8_t **)(p + 0x0C) = 0;
    if (flags & 0x1000000) {
        if ((flags & 0x6000000) == 0x2000000) {
            D_8012FC9C[i].cameras &= 2;
        } else {
            D_8012FC9C[i].cameras &= 1;
            numActiveParticles++;
        }
        if (D_8012FC9C[i].cameras == 0) {
            if (i < D_8011F800 && D_8012FC9C[i].life == -0x8000)
                D_8011F800 = i;
            D_8012FC9C[i + 1].life = -0x8000;
        }
    } else if (i < D_8011F800 && !(flags & 0x6000000)) {
        D_8011F800 = i;
    }
}

void ParticleGroupFree(int *group)
{
    extern int *tracerGroup;
    extern int *shellGroup;
    extern void ParticleFree(int *, int, int);
    if (group == tracerGroup)
        tracerGroup = 0;
    if (group == shellGroup)
        shellGroup = 0;
    while (group[0])
        ParticleFree(group, group[0], 0);
}

/* ParticlePoolAllocate: Allocates a run of particle records from the free pool for a new particle group, linking them and initialising their flags. */
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size)
{
    typedef struct SfPpPart {
    uint8_t pad00[0x0C];
    struct SfPpPart *link;
    uint8_t pad10[0x20 - 0x10];
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[76 - 0x2A];
} SfPpPart;
    typedef struct {
    uint8_t pad00[0x0C];
    SfPpPart *link;
    uint8_t pad10[0x20 - 0x10];
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[116 - 0x2A];
} SfPpRec;
    typedef struct {
    SfPpPart *first;
    uint8_t pad04[60 - 4];
} SfPpGroup;

    extern int32_t D_8011F764;
    extern int16_t numActiveGroups;
    extern int16_t numGroups;
    extern int16_t D_8011F7C0;
    extern SfPpGroup *particleGroupPool;
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t particleInitLife;
    extern int16_t D_8011F800;
    extern SfPpRec D_8012FC9C[];
    extern void particleGroupAdd(uint8_t *group);
    SfPpGroup *found = 0;
    int32_t first = -1;
    SfPpPart *last = 0;
    SfPpPart *p;
    int32_t i;
    int32_t j;
    int32_t total;
    int32_t shift;
    uint32_t f;

    D_8011F764 = 0;
    if (flags == 0) {
        if (numActiveGroups < numGroups) {
            for (i = 0; i < numGroups; i++) {
                if (++D_8011F7C0 >= numGroups)
                    D_8011F7C0 = 0;
                if (particleGroupPool[D_8011F7C0].first == 0) {
                    found = &particleGroupPool[D_8011F7C0];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)flags;
    }
    if (found != 0) {
        if (!(particleInitFlag & 0x200000) && count >= 4) {
            total = numActiveParticles + count;
            if (total >= 91) {
                shift = 1;
                if (count >= 9 && total >= 97)
                    shift = 2;
                count >>= shift;
                particleInitLife = (particleInitLife >> shift) | 1;
            }
        }
        for (i = D_8011F800 & 0xFFFE; i < 119; i += 2) {
            if (D_8012FC9C[i].life != -0x8000 || D_8012FC9C[i].cameras != 0)
                continue;
            if (first < 0)
                first = i;
            else
                last->link = (SfPpPart *)&D_8012FC9C[i];
            if (size > 0 && count >= 3 && D_8012FC9C[i + 1].life == -0x8000) {
                p = (SfPpPart *)&D_8012FC9C[i];
                p->idx = i;
                p->active = 0;
                p->cameras = 3;
                for (j = 0; j < 2; j++) {
                    p->link = p + 1;
                    p = p + 1;
                    p->idx = i;
                    p->active = 1;
                    p->cameras = j + 1;
                }
                last = p;
                D_8011F764 += 2;
                count -= 3;
            } else {
                D_8012FC9C[i].active = 0;
                D_8012FC9C[i].cameras = 0;
                D_8012FC9C[i].idx = i;
                D_8011F764++;
                last = (SfPpPart *)&D_8012FC9C[i];
                if (--count <= 0)
                    break;
                if (D_8012FC9C[i + 1].life != -0x8000)
                    continue;
                last->link = (SfPpPart *)((uint8_t *)D_8012FC9C + (i + 1) * 116);
                last = last->link;
                count--;
                D_8012FC9C[i + 1].active = 0;
                D_8012FC9C[i + 1].cameras = 0;
                D_8012FC9C[i + 1].idx = i + 1;
                D_8011F764++;
            }
            if (count <= 0)
                break;
        }
        if (first < 0)
            return 0;
        if (flags == 0) {
            last->link = 0;
            particleGroupAdd((uint8_t *)found);
        } else {
            last->link = found->first;
        }
        found->first = (SfPpPart *)&D_8012FC9C[first];
        if (D_8011F800 < i)
            D_8011F800 = i;
    }
    numActiveParticles += D_8011F764;
    return (uint8_t *)found;
}

void ParticleInitEmitterPoint(void *point)
{
    struct vec16 { int w[4]; };
    extern int emitterType;
    extern struct vec16 emitterPos1;
    emitterType = 0;
    emitterPos1 = *(struct vec16 *)point;
}

void ParticleInitEmitterMask(int *position, int *mask)
{
    struct vec4 { int w[4]; };
    extern int emitterType;
    extern struct vec4 emitterMask;
    extern int emitterPos1[];
    emitterType = 1;
    emitterMask = *(struct vec4 *)mask;
    emitterPos1[0] = position[0] - (emitterMask.w[0] >> 1);
    emitterPos1[1] = position[1] - (emitterMask.w[1] >> 1);
    emitterPos1[2] = position[2] - (emitterMask.w[2] >> 1);
}

void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size)
{
    struct v4 { int32_t v[4]; };
    extern void ParticleInitEmitterMask_l(int32_t *center, int32_t *mask) __asm__("ParticleInitEmitterMask");
    extern int32_t emitterType;
    extern struct v4 emitterPos1;
    extern struct v4 emitterPos2;
    extern int32_t emitterMask[];
    extern int32_t emitterLineSlope;
    int dx = p2[0] - p1[0];
    int dz = p2[2] - p1[2];

    if (dx == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = 0;
        mask[1] = size[1];
        mask[2] = size[2];
        center[0] = p1[0];
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = (p1[2] + p2[2]) >> 1;
        ParticleInitEmitterMask_l(center, mask);
    } else if (dz == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = size[0];
        mask[1] = size[1];
        mask[2] = 0;
        center[0] = (p1[0] + p2[0]) >> 1;
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = p1[2];
        ParticleInitEmitterMask_l(center, mask);
    } else {
        int slope = (dz << 8) / dx;
        emitterType = 3;
        emitterPos1 = *(struct v4 *)p1;
        emitterPos2 = *(struct v4 *)p2;
        emitterMask[0] = 127;
        emitterMask[1] = size[1];
        emitterLineSlope = slope;
    }
}

void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third)
{
    sf2_particle_angle.half_00 = (uint16_t)first;
    sf2_particle_angle.half_02 = (uint16_t)second;
    sf2_particle_angle.word_04 = third;
}

void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color)
{
    sf2_particle_life_color_word0 = life;
    sf2_particle_life_color_word1 = color;
    sf2_particle_life_color_word2 = 0;
    sf2_particle_life_color_word3 = 0;
}

void ParticleInitLifeColor(uint32_t life, uint32_t color)
{
    uint16_t flags = ((SfCameraFlagsView *)gCameraArray)->flags;
    sf2_particle_life_color_word0 = life;
    if (flags & 0x10) {
        int32_t gray = (int32_t)((color >> 16) & 0xffu) +
                       ((int32_t)(color & 0xff00u) >> 8) +
                       (int32_t)(color & 0xffu);
        sf2_particle_life_color_word1 = (gray >> 2) << 8;
    } else {
        sf2_particle_life_color_word1 = color;
    }
    sf2_particle_life_color_word2 = 0;
    sf2_particle_life_color_word3 = 0;
}

void ParticleInitLifeColorMask(int life, int color, int mask)
{
    extern int particleInitLife;
    extern int particleInitColor;
    extern int particleInitColorMask;
    extern int particleInitColorDelta;
    particleInitLife = life;
    if (*(uint16_t *)(gCameraArray + 6) & 0x10)
        particleInitColor = ((int)((((unsigned int)color >> 16) & 0xff) + ((color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        particleInitColor = color;
    particleInitColorMask = mask;
    particleInitColorDelta = 0;
}

void ParticleInitLifeColorFade(int life, unsigned int color)
{
    extern int particleInitLife;
    extern int particleInitColor;
    extern int particleInitColorMask;
    extern int particleInitColorDelta;
    extern int Lzc(int);
    int c;
    int shift;
    particleInitLife = life;
    if (*(unsigned short *)(gCameraArray + 6) & 0x10)
        c = ((int)(((color >> 16) & 0xff) + ((int)(color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        c = color;
    particleInitColor = c;
    particleInitColorMask = 0;
    shift = 31 - Lzc(life);
    particleInitColorDelta = ((((c & 0xff0000) - ((c & 0xff0000) >> 2)) >> shift) & 0xff0000)
        | ((((c & 0xff00) - ((c & 0xff00) >> 2)) >> shift) & 0xff00)
        | ((((c & 0xff) - ((c & 0xff) >> 2)) >> shift) & 0xff);
}

void ParticleInitLifeColorMaskFade(int a, int b, int mask)
{
    extern void ParticleInitLifeColorFade(int, int);
    extern int particleInitColorMask;
    ParticleInitLifeColorFade(a, b);
    particleInitColorMask = mask;
}

void ParticleInitDirectionZero(void)
{
    sf2_particle_direction_word0 = 0;
    sf2_particle_direction_word1 = 0;
    sf2_particle_direction_vector[0] = 0;
    sf2_particle_direction_vector[1] = 0;
    sf2_particle_direction_vector[2] = 0;
}

void ParticleInitDirection(int *direction, int spread, int shift)
{
    extern int particleInitVel[];
    extern int particleInitVelMask;
    extern int particleInitVelShift;
    int half = spread >> 1;
    particleInitVel[0] = direction[0] - half;
    particleInitVel[1] = direction[1] - half;
    particleInitVelMask = spread >> 8;
    particleInitVelShift = shift;
    particleInitVel[2] = direction[2] - half;
}

void ParticleInitNegativeDirection(int *direction, int spread, int shift)
{
    extern int particleInitVel[];
    extern int particleInitVelMask;
    extern int particleInitVelShift;
    int half = spread >> 1;
    particleInitVel[0] = -direction[0] - half;
    particleInitVel[1] = -direction[1] - half;
    particleInitVelMask = spread >> 8;
    particleInitVelShift = shift;
    particleInitVel[2] = -direction[2] - half;
}

/* 0x8006D758: ParticleStart (SYPHON.MAP name). Allocates a particle group
   (freeing up to four idle groups and retrying on failure), seeds each
   particle from the emitter globals and builds its draw primitive. The
   particle colour is a 24-bit bitfield, which reproduces retail's
   read-mask-or store. */
void *ParticleStart(int32_t count, int32_t arg1, int32_t kind)
{
    typedef struct SfPsVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPsVec;
    typedef struct SfPsParticle {
        int32_t x; int32_t y; int32_t z; struct SfPsParticle *next; int32_t vx; int32_t vy; int32_t vz;
        uint8_t pad1c[4]; uint32_t rgb : 24; uint32_t code : 8; int16_t angle; int16_t life; int8_t spinDelta; uint8_t pad29;
        int16_t spin; int16_t half; uint8_t pad2e[2]; uint32_t prim[1];
    } SfPsParticle;
    typedef struct SfPsGroup {
        SfPsParticle *head; int32_t delta; uint32_t flags; uint8_t pad0c[24]; int16_t fade; uint16_t floorY;
        uint8_t pad28[2]; uint8_t lifeHalf; uint8_t radius; uint8_t pad2c[8]; int32_t arg1; int32_t kind;
        uint8_t pad3c[0];
    } SfPsGroup;
    typedef struct SfPsPoolEntry { SfPsParticle *head; uint8_t pad04[4]; uint32_t flags; uint8_t pad0c[48]; } SfPsPoolEntry;
    extern int rand(void);
    extern uint8_t sfPs_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int32_t sfPs_particleInitLife __asm__("particleInitLife");
    extern uint32_t sfPs_particleInitColor __asm__("particleInitColor");
    extern uint32_t sfPs_particleInitColorMask __asm__("particleInitColorMask");
    extern int32_t sfPs_particleInitColorDelta __asm__("particleInitColorDelta");
    extern int32_t sfPs_emitterLineSlope __asm__("emitterLineSlope");
    extern int32_t sfPs_emitterType __asm__("emitterType");
    extern int16_t sfPs_D_8011F784 __asm__("D_8011F784");
    extern int16_t sfPs_D_8011F786 __asm__("D_8011F786");
    extern int32_t sfPs_D_8011F788 __asm__("D_8011F788");
    extern int32_t sfPs_particleInitVelMask __asm__("particleInitVelMask");
    extern int32_t sfPs_particleInitVelShift __asm__("particleInitVelShift");
    extern uint16_t sfPs_particleInitRadius __asm__("particleInitRadius");
    extern uint16_t sfPs_particleFloorY __asm__("particleFloorY");
    extern uint32_t sfPs_particleInitFlag __asm__("particleInitFlag");
    extern uint8_t sfPs_D_8011F7FC __asm__("D_8011F7FC");
    extern SfPsPoolEntry *sfPs_particleGroupPool __asm__("particleGroupPool");
    extern int16_t sfPs_numGroups __asm__("numGroups");
    extern SfPsVec sfPs_emitterMask __asm__("emitterMask");
    extern SfPsVec sfPs_particleInitVel __asm__("particleInitVel");
    extern SfPsVec sfPs_emitterPos1 __asm__("emitterPos1");
    extern SfPsVec sfPs_emitterPos2 __asm__("emitterPos2");
    extern void *sfPs_gHwayTexture __asm__("gHwayTexture_8011468C");
    extern SfPsGroup *sfPs_ParticlePoolAllocate(int32_t count, int32_t a, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void sfPs_ParticleGroupFree(SfPsPoolEntry *group) __asm__("ParticleGroupFree");
    extern void sfPs_EGSDisplayBuildPoly3FT(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("EGSDisplayBuildPoly3FT");
    extern void sfPs_EGSDisplayBuildPoly3F(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPs_EGSTextureCreateSprite(void *texture, uint32_t *prim, int32_t w, int32_t h, int32_t u, int32_t v) __asm__("EGSTextureCreateSprite");
    extern void sfPs_EGSDisplayBuildLineF(uint32_t *prim, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPs_EGSDisplayBuildLineG(uint32_t *prim, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfPs_particleAddPoly(SfPsParticle *p, int32_t sprite) __asm__("particleAddPoly");
    SfPsGroup *group;
    SfPsParticle *p;
    SfPsParticle *q;
    SfPsPoolEntry *entry;
    uint32_t *prim;
    int32_t n = count;
    int32_t shift;
    int32_t flags;
    int32_t tries;
    int32_t i;
    int32_t type;
    int32_t r0;
    int32_t r1;
    uint32_t rgb;
    int16_t spin;

    shift = (rand() & 1) + 2 + (n >> 5);
    flags = 0;
    if (kind < 3) {
        flags = -(sfPs_gMultiPlayerFlag == 0) & 0x4C;
    }
    group = sfPs_ParticlePoolAllocate(n, 0, flags);
    if (group == 0) {
        tries = 4;
        for (i = 0; i < sfPs_numGroups; i++) {
            entry = (SfPsPoolEntry *)(i * 60 + (int32_t)sfPs_particleGroupPool);
            if (!(entry->flags & 0x2000000) && entry->head != 0 && entry->head->life != -0x8000) {
                sfPs_ParticleGroupFree(entry);
                if (--tries <= 0) {
                    break;
                }
            }
        }
        if (tries != 4) {
            group = sfPs_ParticlePoolAllocate(count, 0, flags);
        }
    }
    if (group != 0) {
    if (sfPs_D_8011F7FC != 0) {
        n = 0;
    }
    p = group->head;
    group->radius = sfPs_particleInitRadius;
    group->arg1 = arg1;
    group->kind = kind;
    if (sfPs_gMultiPlayerFlag != 0) {
        sfPs_particleInitFlag |= 0x1000000;
    }
    group->flags = sfPs_particleInitFlag;
    group->lifeHalf = sfPs_particleInitLife >> 1;
    group->delta = sfPs_particleInitColorDelta;
    group->fade = -0x2916;
    group->floorY = sfPs_particleFloorY;
    while (p != 0) {
        q = p;
        if (sfPs_emitterType == 1) {
            p->x = sfPs_emitterPos1.x + (sfPs_emitterMask.x & rand());
            p->y = sfPs_emitterPos1.y + (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (sfPs_emitterMask.z & rand());
        } else if (sfPs_emitterType == 0) {
            p->x = sfPs_emitterPos1.x;
            p->y = sfPs_emitterPos1.y;
            p->z = sfPs_emitterPos1.z;
        } else {
            p->x = sfPs_emitterPos1.x + (rand() & sfPs_emitterMask.x) * (sfPs_emitterPos2.x - sfPs_emitterPos1.x) / sfPs_emitterMask.x;
            p->y = sfPs_emitterPos1.y - (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (((p->x - sfPs_emitterPos1.x) * sfPs_emitterLineSlope) >> 8);
        }
        if (sfPs_particleInitVelMask != 0) {
            q->vy = (sfPs_particleInitVel.y + ((sfPs_particleInitVelMask & rand()) << 8)) << sfPs_particleInitVelShift;
            q->vx = (sfPs_particleInitVel.x + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
            q->vz = (sfPs_particleInitVel.z + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
        } else {
            q->vx = sfPs_particleInitVel.x >> (12 - sfPs_particleInitVelShift);
            q->vy = sfPs_particleInitVel.y << sfPs_particleInitVelShift;
            q->vz = sfPs_particleInitVel.z >> (12 - sfPs_particleInitVelShift);
        }
        q->x += q->vx;
        q->y += q->vy >> 12;
        q->z += q->vz;
        if (sfPs_D_8011F7FC == 0) {
            q->life = sfPs_particleInitLife + (n-- >> shift);
        } else {
            n += sfPs_D_8011F7FC;
            q->life = n;
        }
        type = group->kind;
        if ((uint32_t)(type - 2) < 2) {
            prim = q->prim;
            if (sfPs_particleInitColorMask == 0) {
                q->rgb = sfPs_particleInitColor;
            } else {
                r0 = rand();
                r1 = rand();
                rgb = ((r0 & 0xFF) << 16) + ((r1 & 0xFF) << 8) + (rand() & 0xFF);
                q->rgb = sfPs_particleInitColor + (rgb & sfPs_particleInitColorMask);
            }
            q->angle = rand();
            spin = sfPs_D_8011F784 + ((sfPs_D_8011F786 & rand()) - (sfPs_D_8011F786 >> 1));
            q->spin = spin;
            q->half = (spin >> 1) + 0x800;
            q->spinDelta = (sfPs_D_8011F788 & rand()) - (sfPs_D_8011F788 >> 1);
            if (group->flags & 0x10000) {
                sfPs_EGSDisplayBuildPoly3FT(prim, sfPs_particleInitColor, 400, 0, 400, 0, 400, 0);
            } else {
                sfPs_EGSDisplayBuildPoly3F(prim, sfPs_particleInitColor, 400, 400, 400);
            }
            sfPs_particleAddPoly(q, 0);
        } else if (type == 4) {
            sfPs_EGSTextureCreateSprite(sfPs_gHwayTexture, q->prim, 0x80, 0x80, 0, 0);
            q->rgb = sfPs_particleInitColor;
            if (sfPs_gMultiPlayerFlag != 0) {
                sfPs_particleAddPoly(q, 1);
            }
        } else if (type == 0) {
            sfPs_EGSDisplayBuildLineF(q->prim, sfPs_particleInitColor, 400, 400);
            sfPs_particleAddPoly(q, 0);
        } else if (type == 1) {
            q->rgb = sfPs_particleInitColor;
            sfPs_EGSDisplayBuildLineG(q->prim, 0, 400, 400, sfPs_particleInitColor);
            sfPs_particleAddPoly(q, 0);
        }
        p = q->next;
    }
    }
    return group;
}

/* ParticleDamageDelay: SYPHON.MAP name (ported from the SF3 main-a match) (ParticleStart, ParticleDamageDelay, ParticleTaserRetract in both
 * games; SF3 484 vs SF2 480 bytes, SF2 weapon numbers). Returns the hit delay (in frames) for game object id from the distance between its
 * weapon tip (WeaponGetTip) and pos: (distance - 512) >> 9, or distance >> 7 for object types 21 and 28, clamped at 0.
 * Returns 0 for type 8, for objects not in states 1/2 (+38), for non-player objects without bit 7 of their first
 * collision word, and for players in a vehicle/override mode (+516) using types 13, 14, 15, 16 or 32. */
/* Inline helper (name is a guess): weapon/damage types a player in mode +516 ignores. */
int32_t ParticleDamageDelay(int32_t id, int32_t *pos)
{
    auto inline uint8_t iParticleTypeIsShielded(int32_t type)
    {
        return (uint32_t)(type - 15) < 2 || (uint32_t)(type - 13) < 2 || type == 32;
    }
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* authored name (second player info pointer) */
    extern void WeaponGetTip(uint8_t *gobj, int32_t *tip);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t type;
    int32_t tip[4];
    int32_t dist;
    int32_t delay;

    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info)
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        type = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    if ((gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && *(int32_t *)(*(uint8_t **)(gobj + 32) + 516) != 0) {
        if (iParticleTypeIsShielded(type))
            return 0;
    }
    if (type == 8)
        return 0;
    if ((uint32_t)(gobj[38] - 1) >= 2)
        return 0;
    if (gobj != gPlayerInfo && gobj != sf_gPlayer2Info && !(**(uint32_t **)(gobj + 28) & 0x80))
        return 0;
    WeaponGetTip(gobj, tip);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, pos, &dist);
    if (type != 21 && type != 28)
        delay = (dist - 512) >> 9;
    else
        delay = dist >> 7;
    if (delay < 0)
        delay = 0;
    return delay;
}

void ParticleTaserRetract(void)
{
    extern short particleTaserState;
    extern uint32_t mPointSrcLights[];
    if (particleTaserState != 3) {
        particleTaserState = 3;
        if (mPointSrcLights[1])
            EGSDisplayPointSourceOff(&mPointSrcLights[1]);
    }
}

void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}

/* ParticleTaserGetDestination: SYPHON.MAP name (ported from the SF3 main-a match) (ParticleTaserSetTarget, ParticleTaserGetDestination in
 * both games; SF2 retail 352 bytes = SF3, prototype 276). Fills dest with the point the taser wire runs to: the target model's bone
 * taserTargetBone (y negated; lowered by 8 unless in scope mode, else offset by sf_taser_target_offset_8012fc5c), or - with no target
 * model - the sniper target point (scope mode) or the shooter's aim position (+20 -> +92). Globals use the MAP names except the authored
 * sf_taser_target_offset_8012fc5c. */
void ParticleTaserGetDestination(uint8_t *target, int32_t *dest)
{
    typedef struct { int32_t v[4]; } SfTaserVec4;
    extern uint8_t taserTargetBone;
    extern uint8_t taserSniperFlag;
    extern uint8_t *taserShooter;
    extern int32_t sf_taser_target_offset_8012fc5c[];
    extern SfTaserVec4 *SniperGetTargetV(uint8_t *gobj, int32_t *scratch) __asm__("SniperGetTarget");
    int32_t tmp[2];
    uint8_t **bones;

    if (target != 0 && *(uint8_t **)(target + 8) != 0
        && (bones = *(uint8_t ***)(*(uint8_t **)(target + 8) + 24)) != 0) {
        uint8_t *bone = bones[taserTargetBone];

        dest[0] = *(int32_t *)(bone + 20);
        dest[1] = *(int32_t *)(bone + 24);
        dest[2] = *(int32_t *)(bone + 28);
        dest[1] = -dest[1];
        if (!taserSniperFlag) {
            dest[1] -= 8;
        } else {
            dest[0] += sf_taser_target_offset_8012fc5c[0];
            dest[1] += sf_taser_target_offset_8012fc5c[1];
            dest[2] += sf_taser_target_offset_8012fc5c[2];
        }
    } else if (taserSniperFlag) {
        *(SfTaserVec4 *)dest = *SniperGetTargetV(taserShooter, tmp);
    } else {
        *(SfTaserVec4 *)dest = *(SfTaserVec4 *)(*(uint8_t **)(taserShooter + 20) + 92);
    }
}

/* ParticleTaser: starts the taser wire effect: target gobj from gTaserGobjID, shooter tip (WeaponGetTip), sniper flag from the shooter record (+0x20 -> +0x204), target offset from the target bone, normalised wire direction and segment count from the fuzzy distance, particle group (ParticleStart(32, 4, 1)), point light at the tip, and the player animation byte. Port of the SF3 matcher's reconstruction (claude/sf3-match-main) with SF2 data addresses (taser record 0x8012FC2C..0x8012FC64, gp words 0x8011F794..0x8011F7A3, light 0x80133350) */
void ParticleTaser(uint8_t *shooter, int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t **sfTaserGobjs[] __asm__("gGobjArray");
    extern SfTaserVec SfTaserTip __asm__("D_8012FC2C");
    extern SfTaserVec SfTaserTipStart __asm__("D_8012FC3C");
    extern int32_t SfTaserDirection[4] __asm__("D_8012FC4C");
    extern int32_t taserTargetOffset[3] __asm__("D_8012FC5C");
    extern int16_t SfTaserLength __asm__("D_8011F79C");
    extern int16_t SfTaserLengthStart __asm__("D_8011F79E");
    extern int16_t SfTaserSegments __asm__("D_8011F7A0");
    extern uint8_t *SfTaserGroup __asm__("D_8011F794");
    extern uint8_t *taserShooterGobj __asm__("taserShooter");
    extern uint8_t SfTaserPlayerAnim __asm__("D_8011F7A3");
    extern uint8_t taserScopeMode __asm__("taserSniperFlag");
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t particleInitFlag;
    extern int32_t D_80133350[];
    extern int32_t mPointSrcLights[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t sf_taser_fuzzy_distance(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sf_taser_point_params(void *light, int32_t scale, int32_t color) __asm__("EGSDisplayPointSourceParams");
    extern void sf_taser_point_on(void *light) __asm__("EGSDisplayPointSourceOn");
    extern void sf_taser_set_position(int32_t frame, int32_t relative, void *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(int32_t *dir, int32_t a1, int32_t a2);
    extern uint8_t *ParticleStart(int32_t count, int32_t kind, int32_t flags);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    SfTaserBone *bone;
    int32_t mode;

    if (sfTaserTargetId[0] >= 0)
        gobj = sfTaserGobjs[0][sfTaserTargetId[0]];
    WeaponGetTip(shooter, &SfTaserTip.x);
    mode = *(int32_t *)(*(uint8_t **)(shooter + 0x20) + 0x204);
    taserShooterGobj = shooter;
    taserScopeMode = mode;
    if (gobj != 0) {
        bone = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone];
        target.x = bone->x;
        target.y = bone->y;
        target.z = bone->z;
        target.y = -target.y;
        taserTargetOffset[0] = pos[0] - target.x;
        taserTargetOffset[1] = pos[1] - target.y;
        taserTargetOffset[2] = pos[2] - target.z;
    } else {
        taserTargetOffset[0] = 0;
        taserTargetOffset[1] = 0;
        taserTargetOffset[2] = 0;
    }
    dir.x = SfTaserTip.x - pos[0];
    dir.y = SfTaserTip.y - pos[1];
    dir.z = SfTaserTip.z - pos[2];
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    sf_taser_fuzzy_distance(&SfTaserTip, pos, &dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    particleInitFlag = 0x2200020;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection(SfTaserDirection, 0, 0);
    group = ParticleStart(32, 4, 1);
    if (group != 0) {
        group[47] = 0;
        *(int32_t *)(group + 56) = 5;
        *(int16_t *)(group + 36) = 0;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        sf_taser_set_position(D_80133350[11], 0, &SfTaserTip);
        sf_taser_point_params(D_80133350, 100, 0xFF0000);
        if (D_80133350[0] == 0) {
            sf_taser_point_on(D_80133350);
            mPointSrcLights[0] = 1;
        }
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(shooter + 0x14) + 0x48);
}

/* ParticleUpdateTaser (SF2 0x8006E548, 2712 bytes; SYPHON.MAP name, prototype 0x8006D8EC, 2704 B): per-frame update of the
 * taser arc particle chain. Port of the SF3 twin (SF3 0x80070938, also 2712 bytes, D:/Claude/SF3 claude-main
 * src/recovered/particle_update_taser.c) to SF2's symbols: the particle 'next' link is at +12 in SF2 (+28 in SF3), and the
 * tip/start/direction vectors and taser state words are SF2's D_ addresses. Natural C, no forcing. The point-source call
 * uses an int32 local declaration of EGSDisplayPointSourceParams (the shared header types its second argument int16_t),
 * as sf2_particle_update_fire_light.c does. */

/* ParticleUpdateTaser: taser arc chain update (wave/spiral offsets per segment, line colours, screen transform, wall hit) */
typedef struct { int32_t x, y, z, pad; } TaserVector; typedef struct TaserParticle TaserParticle; typedef struct { uint8_t pad00[4]; int16_t depth; uint8_t pad06[6]; uint32_t color0, xy0, color1, xy1; } TaserLine; struct TaserParticle { uint8_t pad00[12]; TaserParticle *next; uint8_t pad10[22]; int16_t life; uint8_t pad28[8]; TaserLine line; }; typedef struct { TaserParticle *first; uint8_t pad04[42]; int8_t depthBias; } TaserGroup; extern int16_t particleTaserState; extern uint8_t *taserShooter; extern int16_t gTaserGobjID; extern uint8_t *gPlayerInfo[]; extern TaserVector D_8012FC2C, D_8012FC3C; extern int32_t D_8012FC4C[4]; extern uint8_t D_80133350[]; extern TaserGroup *D_8011F794; extern int16_t D_8011F79C, D_8011F79E, D_8011F7A0; extern int32_t D_8011F72C, D_8011F730, D_8011F734; extern uint8_t D_8011F7A3; extern int16_t numActiveParticles; extern void EGSDisplayPointSourceParams_l(void *light, int32_t radius, int32_t color) __asm__("EGSDisplayPointSourceParams"); extern void ParticleTaserGetDestination(uint8_t *target, TaserVector *out); extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t arg, int32_t arg2); extern void ParticleFree(TaserGroup *group, TaserParticle *particle, TaserParticle *previous); extern void EGSDisplayTransformWorldToScreen(TaserVector *point, TaserVector *out); extern void *ParticleHitWall(int32_t id, TaserVector *point, int32_t *direction, int32_t color); void ParticleUpdateTaser(uint8_t *unusedGroup)
{
    TaserParticle *previous = 0;
    uint8_t *target = 0;
    int32_t color = 100;
    int32_t index = 0;
    TaserVector screen;
    TaserVector last;
    TaserVector point;
    TaserVector direction;
    TaserParticle *particle;
    TaserLine *line;
    int16_t remaining;
    int32_t x, y, z;
    int32_t arcPhase, arcStep;
    int32_t waveX, waveY;
    int32_t wavePhase, spiralPhase, waveStep;
    int32_t xAmplitude, yAmplitude;
    int32_t vertical, ripple, verticalRipple;
    int32_t oldDepth, depth, brightness;

    if (particleTaserState != 3 && *(int16_t *)(*(uint8_t **)(taserShooter + 24) + 8) <= 0)
        particleTaserState = 3;
    if (gTaserGobjID >= 0)
        target = (uint8_t *)gGobjArray[gTaserGobjID];
    if (particleTaserState != 3)
        ParticleTaserGetDestination(target, &D_8012FC3C);
    direction.x = D_8012FC2C.x - D_8012FC3C.x;
    direction.y = D_8012FC2C.y - D_8012FC3C.y;
    direction.z = D_8012FC2C.z - D_8012FC3C.z;
    GTEMath_VectorNormal((uint32_t *)&direction, (uint32_t *)&direction);
    D_8012FC4C[0] = -direction.x >> 4;
    D_8012FC4C[1] = -direction.y >> 4;
    D_8012FC4C[2] = -direction.z >> 4;
    EGSDisplayPointSourceParams_l(D_80133350, rand() % 64 + 90, ((rand() & 127) + 127) << 16);
    particle = D_8011F794->first;
    point = D_8012FC2C;
    remaining = D_8011F79E;
    if (remaining > 0) {
        int32_t segments;
        remaining--;
        arcPhase = 512;
        arcStep = ((D_8011F79C - remaining) << 5) / D_8011F79C;
        segments = D_8011F7A0;
        D_8011F79E = remaining;
        waveY = 0;
        D_8011F72C = segments * 2;
        waveX = D_8011F72C;
        D_8011F730 = 0;
        D_8011F734 = 0;
        D_8012FC3C.x = remaining * D_8012FC2C.x / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.x / D_8011F79C;
        D_8012FC3C.y = remaining * D_8012FC2C.y / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.y / D_8011F79C;
        D_8012FC3C.z = remaining * D_8012FC2C.z / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.z / D_8011F79C;
        if (particleTaserState == 3) {
            D_8011F79E = 0;
        } else if (remaining <= 0) {
            int32_t playerId;
            D_8011F730 = waveX + segments;
            if ((rand() & 3) == 0)
                D_8011F730 = -D_8011F730;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&D_8012FC3C, 480);
        }
    } else {
        if (particleTaserState == 1) {
            int32_t playerId;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&D_8012FC3C, 480);
        }
        arcPhase = 512;
        arcStep = 32;
        if (D_8011F72C > 0)
            D_8011F72C -= D_8011F72C >> 4;
        if (D_8011F730 > 0)
            D_8011F730 -= D_8011F72C >> 4;
        waveX = D_8011F72C * rsin(D_8011F734) >> 12;
        waveY = D_8011F730 * rsin(D_8011F734) >> 12;
        D_8011F734 += ((D_8011F7A0 >> 1) << 12) / 360;
    }
    wavePhase = (gSystemTick[0] & 127) * (128 - (D_8011F7A0 >> 1));
    spiralPhase = wavePhase;
    waveStep = ((D_8011F7A0 >> 2) << 12) / 360;
    while (particle != 0) {
        TaserParticle *next = particle->next;
        if (particleTaserState == 3) {
            if (--particle->life == 0) {
                ParticleFree(D_8011F794, particle, previous);
                D_8011F730 = 256;
            } else {
                previous = particle;
            }
        }
        if (particle->life != -32768) {
            line = &particle->line;
            if (index < 8) {
                xAmplitude = waveX;
                yAmplitude = waveY / (8 - index);
            } else if (index >= 30 && particleTaserState == 2) {
                xAmplitude = waveX >> ((index - 29) * 2);
                yAmplitude = waveY >> ((index - 29) * 2);
            } else {
                xAmplitude = waveX;
                yAmplitude = waveY;
            }
            last = point;
            x = (31 - index) * D_8012FC2C.x / 31 + index * D_8012FC3C.x / 31;
            y = (31 - index) * D_8012FC2C.y / 31 + index * D_8012FC3C.y / 31;
            z = (31 - index) * D_8012FC2C.z / 31 + index * D_8012FC3C.z / 31;
            arcPhase += arcStep;
            point.x = x + ((yAmplitude / 16) * rsin(spiralPhase) >> 12);
            point.z = z + ((yAmplitude / 16) * rcos(spiralPhase) >> 12);
            vertical = xAmplitude * (rsin(arcPhase) - rsin(512)) >> 12;
            ripple = yAmplitude * rsin(wavePhase) >> 12;
            verticalRipple = ripple / 16;
            wavePhase += waveStep;
            spiralPhase += waveStep * 2;
            point.y = y + (vertical + verticalRipple);
            line->color0 = ((color << 16) + (color << 8) + color) | 0x50000000;
            brightness = vertical + ripple;
            if (brightness <= 0) {
                color = (brightness >> 1) + 100;
            } else {
                color = brightness + 100;
                if (color >= 201)
                    color = 255;
            }
            if (color < 0)
                color = 0;
            line->color1 = (color << 16) + (color << 8) + color;
            EGSDisplayTransformWorldToScreen(&last, &screen);
            oldDepth = screen.z;
            if (oldDepth > 0) {
                line->xy0 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                EGSDisplayTransformWorldToScreen(&point, &screen);
                if (screen.z > 0) {
                    int32_t depthSum, depthBias;
                    line->xy1 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                    depthSum = screen.z + oldDepth;
                    depthBias = D_8011F794->depthBias - 16;
                    depth = depthSum >> 3;
                    depth -= depthSum >> 5;
                    depth += depthBias;
                    if (depth < 0)
                        depth = 0;
                    line->depth = depth;
                } else {
                    line->xy0 = line->xy1 = 0x04000400;
                }
            } else {
                line->xy0 = line->xy1 = 0x04000400;
            }
            previous = particle;
        }
        particle = next;
        index++;
    }
    if (D_8011F794->first == 0)
        particleTaserState = 0;
    else if (particleTaserState == 2 && D_8011F7A3 != 25 && numActiveParticles < 96)
        ParticleHitWall(-1, &point, D_8012FC4C, 0xFFC8C8);
}

/* ParticleTracer (SF2 0x8006EFE0, 2192 bytes; SYPHON.MAP name): muzzle effects for one shot. An NPC shooter gets a
 * tracer line from the weapon tip towards the target every 'rate'-th shot; a player shooter ejects a shell from
 * bone 8 with a randomised velocity, shaded by the sector light.
 * SfTrPos / SfTrAxis are the two bone helpers (translation with y flipped; second column of the y-flipped bone
 * matrix). They take the vector by pointer: inlined with a constant argument their stores use the constant
 * address directly, while the caller's own accesses to the same globals go through an address register - which
 * is why retail reloads tip.y / dir through s5 / s1 right after those stores. Struct and field names are local
 * guesses (offset-named where unknown). */

/* ParticleTracer: tracer line for NPC shots, ejected shell for player shots */
typedef struct SfTrVec { int32_t x, y, z, pad; } SfTrVec; typedef struct SfTrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTrMat; static inline void SfTrPos(SfTrMat *f, SfTrVec *v) { v->x = f->t[0]; v->y = f->t[1]; v->z = f->t[2]; v->y = -v->y; } static inline void SfTrAxis(SfTrMat *m, SfTrVec *v) { SfTrMat mt; mt.m[0][0] = m->m[0][0]; mt.m[0][1] = -m->m[0][1]; mt.m[0][2] = m->m[0][2]; mt.m[1][0] = -m->m[1][0]; mt.m[1][1] = m->m[1][1]; mt.m[1][2] = -m->m[1][2]; mt.m[2][0] = m->m[2][0]; mt.m[2][1] = -m->m[2][1]; mt.m[2][2] = m->m[2][2]; v->x = mt.m[0][1]; v->y = mt.m[1][1]; v->z = mt.m[2][1]; } void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused)
{
    /* FORCED: one empty asm statement in the shell arm (scheduler barrier before light9 = light * 9); marked at the site. Typed extern aliases retain the local particle layouts */
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; })
    typedef struct SfTrAnim {
        int32_t active;
        uint8_t pad_04[8];
        SfTrMat *frame;
        uint8_t pad_10[8];
        SfTrMat **frames;
        int16_t *light;
    } SfTrAnim;
    typedef struct SfTrNpcInfo { uint8_t pad_00[58]; uint8_t shots; } SfTrNpcInfo;
    typedef struct SfTrNpc { uint32_t flags; uint8_t pad_04[4]; SfTrNpcInfo *info; } SfTrNpc;
    typedef struct SfTrGobj {
        uint8_t type;
        uint8_t pad_01;
        int16_t id;
        uint8_t pad_04[4];
        SfTrAnim *anim;
        uint8_t pad_0c[4];
        void *bits;
        uint8_t pad_14[8];
        SfTrNpc *npc;
        uint8_t *player;
        uint8_t pad_24[2];
        uint8_t state;
    } SfTrGobj;
    typedef struct SfTrParticle {
        int32_t x, y, z;
        uint8_t pad_0c[4];
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color : 24;
        uint32_t code : 8;
        int16_t seed;
        int16_t life;
        int8_t flag;
        uint8_t pad_29;
        int16_t wy;
        int16_t wz;
        uint8_t pad_2e[2];
        uint32_t prim[10];
        int16_t wx;
        uint8_t pad_5a[10];
        int16_t frames;
    } SfTrParticle;
    typedef struct SfTrGroup {
        SfTrParticle *head;
        uint8_t pad_04[4];
        int32_t unk08;
        uint8_t pad_0c[24];
        int16_t wind;
        int16_t floor;
        uint8_t pad_28[6];
        uint8_t fade;
        uint8_t pad_2f[5];
        int32_t update;
        int32_t draw;
    } SfTrGroup;
    typedef struct SfTrWpn { uint8_t pad_00[16]; uint32_t pad_bits : 3; uint32_t rate : 3; uint32_t rest : 26; uint8_t pad_14[16]; } SfTrWpn;
    extern SfTrGobj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfTrGobj *sf_gPlayer2Info_ __asm__("sf_gPlayer2Info");
    extern uint8_t *gameObjectsInfo;
    extern SfTrWpn gWeaponInfo_[] __asm__("gWeaponInfo");
    extern SfTrVec D_8012FBDC;
    extern SfTrVec D_8012FBEC;
    extern struct SfTrMenu { uint16_t flags; } MenuGlobal_80120906;
    extern int16_t numActiveParticles;
    extern int16_t particleFloorY;
    extern SfTrGroup *tracerGroup;
    extern SfTrGroup *shellGroup;
    extern void WeaponGetTip_(SfTrGobj *gobj, SfTrVec *tip) __asm__("WeaponGetTip");
    extern void GTEMath_VectorNormal_(SfTrVec *in, SfTrVec *out) __asm__("GTEMath_VectorNormal");
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(SfTrVec *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern SfTrGroup *ParticlePoolAllocate_(int32_t count, SfTrGroup *group, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void EGSDisplayBuildLineG_(uint32_t *prim, int32_t a, int32_t w, int32_t h, uint32_t color) __asm__("EGSDisplayBuildLineG");
    extern void EGSDisplayBuildLineF_(uint32_t *prim, uint32_t color, int32_t w, int32_t h) __asm__("EGSDisplayBuildLineF");
    extern void particleAddPoly_(SfTrParticle *p, int32_t flags) __asm__("particleAddPoly");
    extern int rand(void);
#define g ((SfTrGobj *)gobj)
    int32_t id = g->id;
    int32_t weapon;
    int32_t dist;
    int32_t steps;
    int32_t rate;
    int32_t shots;
    SfTrGroup *grp;
    SfTrParticle *p;
    SfTrNpc *npc;
    uint32_t *prim;

    if (g == gPlayerInfo_ || g == sf_gPlayer2Info_)
        weapon = *(int32_t *)(g->player + 204);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + id * 76 + 36) & 0x3f;
    if ((uint32_t)(weapon - 18) < 2 || weapon == 17 || weapon == 20)
        return;
    if (g != gPlayerInfo_ && g != sf_gPlayer2Info_) {
        if (weapon == 8)
            return;
        if ((uint32_t)(g->state - 1) < 2 && g->anim->active != 0 && (g->npc->flags & 0x80)) {
            WeaponGetTip_(g, &D_8012FBEC);
        } else if (gameObjectsInfo[id * 76 + 42] == 24) {
            SfTrPos(g->anim->frame, &D_8012FBEC);
            weapon = g->type;
        } else {
            return;
        }
        D_8012FBDC.x = D_8012FBEC.x - target[0];
        D_8012FBDC.y = D_8012FBEC.y - target[1];
        D_8012FBDC.z = D_8012FBEC.z - target[2];
        GTEMath_VectorNormal_(&D_8012FBDC, &D_8012FBDC);
        EGSGeometry_GetFuzzyDistancePoint2Point_(&D_8012FBEC, target, &dist);
        D_8012FBDC.x = -D_8012FBDC.x >> 3;
        D_8012FBDC.y = -D_8012FBDC.y >> 3;
        D_8012FBDC.z = -D_8012FBDC.z >> 3;
        steps = (dist - 512) >> 9;
        if (g->npc != 0 && (g->npc->flags & 0x80)) {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = g->npc->info->shots;
        } else {
            rate = (*(uint32_t *)((uint8_t *)&gWeaponInfo_[weapon] + 16) >> 3) & 7;
            shots = rate;
        }
        if (steps >= 0 && g != gPlayerInfo_ && g != sf_gPlayer2Info_ && rate > 0 && shots % rate == 0) {
            grp = ParticlePoolAllocate_(1, tracerGroup, 0);
            if (grp != 0) {
                grp->update = 3;
                p = grp->head;
                grp->draw = 5;
                p->vx = D_8012FBDC.x;
                p->vy = D_8012FBDC.y << 12;
                tracerGroup = grp;
                p->vz = D_8012FBDC.z;
                grp->fade = 0;
                D_8012FBEC.x = target[0] - steps * D_8012FBDC.x;
                D_8012FBEC.y = target[1] - steps * D_8012FBDC.y;
                D_8012FBEC.z = target[2] - steps * D_8012FBDC.z;
                p->wx = D_8012FBEC.x - D_8012FBDC.x;
                p->wy = D_8012FBEC.y - D_8012FBDC.y;
                p->wz = D_8012FBEC.z - D_8012FBDC.z;
                p->life = steps + 2;
                p->x = D_8012FBEC.x;
                p->y = D_8012FBEC.y;
                p->z = D_8012FBEC.z;
                p->color = 0x96C8;
                prim = p->prim;
                if (MenuGlobal_80120906.flags & 0x10)
                    p->color = 0x9600;
                EGSDisplayBuildLineG_(prim, 0, 400, 400, p->color);
                particleAddPoly_(p, 0);
            }
        }
    } else if (numActiveParticles < 90 && *(int32_t *)(g->player + 516) == 0 && !BIT_ARRAY_TEST(g->bits, 0x24)
               && !(MenuGlobal_80120906.flags & 0x10) && weapon != 13) {
        int32_t light;
        int32_t light9;
        int32_t tmp;
        int32_t c;
        int16_t *l = g->anim->light;

        light = (l[2] + l[3] + l[4]) >> 1;
        if (light > 4096)
            light = 4096;
        SfTrPos(g->anim->frames[8], &D_8012FBEC);
        D_8012FBEC.y += 8;
        SfTrAxis(g->anim->frames[8], &D_8012FBDC);
        D_8012FBDC.x = -D_8012FBDC.x;
        D_8012FBDC.z = -D_8012FBDC.z;
        tmp = D_8012FBDC.z << 3;
        D_8012FBDC.y = -D_8012FBDC.y;
        /* FORCED: empty asm statement = scheduler barrier (no instruction). Without it sched1 floats the light
         * shift (priority 1) above both rand() calls into the matrix copy; retail keeps 'light * 9' right before
         * the first rand() and 'light9 >> 8' right after the second. */
        __asm__("");
        light9 = light * 9;
        D_8012FBDC.y = (rand() & 0x1FFF) | 0x8000;
        D_8012FBDC.z = (rand() & 0x1FFF) - (D_8012FBDC.x << 3);
        light = light9 >> 8;
        D_8012FBDC.x = tmp + (rand() & 0x1FFF);
        grp = ParticlePoolAllocate_(1, shellGroup, 0);
        if (grp != 0) {
            SfTrVec hand;
            int32_t floor = particleFloorY;

            p = grp->head;
            SfTrPos(g->anim->frames[7], &hand);
            shellGroup = grp;
            if (hand.y + 32 < floor)
                floor = hand.y + 32;
            grp->wind = -0x2916;
            grp->floor = floor;
            grp->unk08 = 0;
            grp->update = 5;
            grp->draw = 5;
            p->x = D_8012FBEC.x;
            p->y = D_8012FBEC.y;
            p->z = D_8012FBEC.z;
            p->life = 60;
            p->vx = D_8012FBDC.x >> 12;
            p->vy = D_8012FBDC.y;
            p->vz = D_8012FBDC.z >> 12;
            p->seed = rand() & 0x7FF;
            p->flag = -1;
            p->frames = 7;
            c = light9 >> 10;
            EGSDisplayBuildLineF_(p->prim, (c << 16) + ((light - c) << 8) + light, 400, 400);
            particleAddPoly_(p, 0);
        }
    }
#undef g
#undef BIT_ARRAY_TEST
}

/* sf_func_8006F870: bullet-impact particle burst. Emits the hit spray along the surface normal, then a blood or secondary spray depending on whether the hit gobj is an NPC or a player. */
void *sf_func_8006F870(int32_t owner, int32_t gidx, int32_t *pos, uint32_t *dir) {
    #define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    typedef struct {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfVec;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterPoint(SfVec *);
    extern void ParticleInitLifeColorFade(int32_t, int32_t);
    extern void ParticleInitDirection(SfVec *, int32_t, int32_t);
    extern uint8_t *ParticleStart(int32_t, int32_t, int32_t);
    extern uint8_t **gobjArr[] __asm__("gGobjArray");
    extern uint8_t mpFlag[] __asm__("gMultiPlayerFlag");
    SfVec norm;
    SfVec pt;
    SfVec fwd;
    uint8_t *gobj;
    uint8_t *p;
    uint8_t *q;
    int32_t flags;
    int32_t sort;
    int32_t bit;

    sort = -0x10;
    flags = 0;
    gobj = 0;
    if (gidx >= 0) {
        gobj = gobjArr[0][gidx];
        if ((gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
            return 0;
        }
        sort = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    GTEMath_VectorNormal(dir, (uint32_t *)&norm);
    pt.vx = pos[0] + (norm.vx >> 10);
    pt.vy = pos[1] + (norm.vy >> 10);
    pt.vz = pos[2] + (norm.vz >> 10);
    ParticleInitEmitterPoint(&pt);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(0xF, 0xC8);
    if (gobj != 0 && (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])) {
        int16_t *m = (int16_t *)***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xE0);
        fwd.vx = m[2];
        fwd.vy = m[5];
        fwd.vz = m[8];
        flags = 8;
        fwd.vy = -fwd.vy;
        if (norm.vx * fwd.vx + norm.vz * fwd.vz > 0) {
            sort += 0x32;
        } else {
            sort -= 0x14;
        }
    }
    ParticleInitDirection(&norm, 0x1FFF, 1);
    if (gobj != 0) {
        particleInitFlag = flags | 0x20830;
    } else {
        particleInitFlag = flags | 0x830;
    }
    p = ParticleStart(0x14, 7, 1);
    if (p != 0) {
        *(int16_t *)(p + 0x24) = -0x400;
        *(int16_t *)(p + 0x1E) = gidx;
        *(int8_t *)(p + 0x2E) = sort;
        if ((owner < 0 && !mpFlag[0]) || gobj == 0) {
            return p;
        }
        if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
            uint8_t *a = *(uint8_t **)(gobj + 0x18);
            int32_t hp = *(int16_t *)(a + 8);
            int32_t lim = *(int16_t *)(a + 0xC);
            if (hp <= 0) {
                return p;
            }
            if (lim < 0x33 && lim < hp) {
                return p;
            }
            if (*(uint8_t **)(gobj + 0xC) == 0) {
                return p;
            }
            ParticleInitLifeColorFade(0xF, 0xC8);
            particleInitFlag = 0x20910;
            ParticleInitDirection(&norm, 0x7FFF, 0);
            q = ParticleStart(8, 7, 1);
            if (q != 0) {
                *(int8_t *)(q + 0x2E) = sort;
                *(int16_t *)(q + 0x24) = -0x148B;
                *(int16_t *)(q + 0x1E) = gidx;
                *(uint16_t *)(q + 0x26) = *(uint16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106);
            }
        } else {
            *(int8_t *)(p + 0x2E) = sort;
            bit = 1;
            if (BFT(*(uint8_t **)(gobj + 0x10), bit)) {
                ParticleInitEmitterPoint(&pt);
                ParticleInitAngle(0x555, 0, 0xFF);
                ParticleInitLifeColorFade(0xF, 0x80);
                particleInitFlag = 0x40428;
                ParticleInitDirection(&norm, 0x1FF, 0);
                particleInitRadius = 6;
                q = ParticleStart(6, 7, 2);
                if (q != 0) {
                    *(int8_t *)(q + 0x2E) = sort;
                    *(int16_t *)(q + 0x24) = -0x10;
                    *(int16_t *)(q + 0x1E) = gidx;
                }
            }
        }
    }
    return p;
}
#undef BFT
