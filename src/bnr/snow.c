#include "sf/recovered.h"

/* AUTHORED name: OBJ_SNOW.BNR +0x0000; message dispatcher. */
void OBJ_SNOW_0000(uint8_t *message)
{
    typedef struct { int32_t x, y, z, pad; } Wind;
    extern uint8_t *D_8011F804;
    extern int16_t D_8011F83C;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F82C;
    extern uint8_t D_8011F828;
    extern uint8_t externalWindFlag;
    extern Wind particleWind;
    extern uint8_t OBJ_SNOW_D_0E50;
    extern const Wind OBJ_SNOW_D_0E28;
    extern void OBJ_SNOW_07B4(uint8_t *group);
    extern void OBJ_SNOW_0330(int32_t id);
    extern void OBJ_SNOW_0774(void);
    extern void OBJ_SNOW_069C(void);
    register int32_t infoIndex __asm__("$2") = *(int16_t *)(message + 8);
    int32_t command = *(uint16_t *)message;
    register uint8_t *infoBase __asm__("$4") = gameObjectsInfo;
    uint8_t *info;
    register int32_t objectID __asm__("$3");

    __asm__ volatile ("" : "=r"(infoIndex) : "0"(infoIndex), "r"(infoBase));
    info = infoBase + infoIndex * 76;
    __asm__ volatile ("" : : "r"(info) : "memory");
    objectID = *(int32_t *)(message + 8);

    if (command == 9) {
        if (sf2_level_index[0] != 17)
            OBJ_SNOW_07B4(D_8011F804);
    } else if (command == 24) {
        register int32_t senderID __asm__("$4") = *(int32_t *)(message + 4);
        register SfAddress *senders __asm__("$2") = (SfAddress *)gGobjArray;
        register uintptr_t senderOffset __asm__("$3");
        uint8_t *sender;
        uint32_t *senderState;

        __asm__ volatile ("" : "=r"(senderID) : "0"(senderID), "r"(senders));
        senderOffset = senderID * sizeof(SfAddress);
        sender = (uint8_t *)(uintptr_t)*(SfAddress *)(senderOffset + (uintptr_t)senders);
        senderState = *(uint32_t **)(sender + 0x1c);

        if ((!senderState || (*senderState & 0x80)) && D_8011F83C &&
            !((gExeTick + objectID) & 31))
            OBJ_SNOW_0330(senderID);
    } else if (command == 4) {
        OBJ_SNOW_0774();
        D_8011F83C = 0;
        info[0x24] = 0;
    } else if (command == 39) {
        **(uint32_t **)(message + 12) = info[0x24];
    } else if (command == 40) {
        int32_t signal;
        info[0x24] = **(uint32_t **)(message + 12);
        signal = info[0x24] ? 5 : 4;
        SysPostMessage(signal, 5, *(int32_t *)(message + 8), *(int32_t *)(message + 8), 0, 0, 0, 0);
    } else if (command == 2) {
        OBJ_SNOW_D_0E50 = infoBase[objectID * 76 + 0x4a] & 1;
        if (!OBJ_SNOW_D_0E50) {
            struct { Wind vector; int32_t reserved[2]; } wind;
            wind.vector = OBJ_SNOW_D_0E28;
            __asm__ volatile ("" : : "m"(wind));
            externalWindFlag = 1;
            particleWind.x = wind.vector.x;
            particleWind.y = wind.vector.y;
            particleWind.z = wind.vector.z;
        }
        D_8011F6B0 = *(int32_t *)(message + 8);
        if (sf2_level_index[0] != 17)
            command = 5;
    }

    if (command == 5) {
        info[0x24] = 1;
        D_8011F83C = 1;
        OBJ_SNOW_069C();
        if (D_8011F804)
            *(int16_t *)(D_8011F804 + 0x28) = D_8011F6B0;
        command = 25;
    }
    if (command == 25) {
        register int32_t first __asm__("$3") = *(volatile int32_t *)(message + 8);
        register uint8_t *settings __asm__("$5") = *(uint8_t * volatile *)&gameObjectsInfo;
        register int32_t second __asm__("$4") = *(volatile int32_t *)(message + 8);
        register uintptr_t scaledFirst __asm__("$2");
        register uint8_t *firstInfo __asm__("$2");
        register int32_t primary __asm__("$3");
        register int32_t secondary __asm__("$2");
        __asm__ volatile ("" : "=r"(first), "=r"(second) : "0"(first), "1"(second), "r"(settings));
        scaledFirst = first * 19;
        __asm__ volatile ("" : "=r"(scaledFirst) : "0"(scaledFirst), "r"(settings));
        firstInfo = (uint8_t *)((scaledFirst << 2) + (uintptr_t)settings);
        __asm__ volatile ("" : "=r"(firstInfo) : "0"(firstInfo));
        primary = *(uint16_t *)(firstInfo + 0x4a);
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        secondary = *(uint16_t *)(settings + second * 76 + 0x4a);
        __asm__ volatile ("" : "=r"(primary), "=r"(secondary) : "0"(primary), "1"(secondary));
        primary &= 2;
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        primary = !primary;
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        primary <<= 1;
        secondary &= 2;
        __asm__ volatile ("" : "=r"(secondary) : "0"(secondary), "r"(primary));
        secondary = !secondary;
        __asm__ volatile ("" : "=r"(secondary) : "0"(secondary));
        secondary <<= 1;
        D_8011F82C = primary;
        D_8011F828 = secondary;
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

/* AUTHORED name: OBJ_SNOW.BNR +0x07B4, called by BAL at +0x6C.
 * Wrap snow particles around the camera and update their triangle packets. */
void OBJ_SNOW_07B4(uint8_t *group)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        uint32_t tag;
        int16_t depth, type;
        uint32_t data, color, xy0, xy1, xy2;
    } Packet;
    typedef struct SnowParticle {
        int32_t x, y, z;
        struct SnowParticle *next;
        uint8_t pad[16];
        union {
            struct { unsigned wrapped:24, flags:8; } bits;
            uint32_t word;
        } state;
        int16_t angle;
        int16_t unused;
        int8_t rotation;
        uint8_t speed;
        int16_t angle1, angle2, pad2;
        Packet packet;
    } Particle;
    extern uint8_t *gPlayerInfo;
    extern int32_t particleWeatherZOffset(int32_t *, int32_t *);
    extern int32_t targetDistanceLimit;
    extern int32_t particleInHotboxCounter;
    extern uint8_t OBJ_SNOW_D_0E50;
    extern int32_t particleWind[];
    extern void EGSDisplayTransformWorldToScreen(Vec *, Vec *);
    extern int16_t cosTable[];
    Vec center, dir, pos, screen;
    uint8_t *player = gPlayerInfo;
    uint8_t **camera = *(uint8_t ***)(*(uint8_t **)(*(uint8_t **)(player + 32) + 224));
    Particle *current = *(Particle **)group;
    int32_t fall = *(int16_t *)(group + 36) >> 5;
    int32_t offset, floor;
    uint8_t *frame, *dirFrame, *posFrame;

    frame = *camera;
    center.x = *(int32_t *)(frame + 20);
    center.y = *(int32_t *)(frame + 24);
    center.z = *(int32_t *)(frame + 28);
    center.y = -center.y;
    dirFrame = *camera;
    dir.x = *(int16_t *)(dirFrame + 4);
    dir.y = *(int16_t *)(dirFrame + 10);
    dir.z = *(int16_t *)(dirFrame + 16);
    dir.y = -dir.y;
    center.x += (dir.x >> 2) - (dir.x >> 4);
    center.y += (dir.y >> 2) - (dir.y >> 4);
    center.z += (dir.z >> 2) - (dir.z >> 4);
    posFrame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 24) + 52);
    pos.x = *(int32_t *)(posFrame + 20);
    pos.y = *(int32_t *)(posFrame + 24);
    pos.z = *(int32_t *)(posFrame + 28);
    pos.y = -pos.y;
    offset = particleWeatherZOffset(&pos.x, &dir.x) + 1;
    if (offset > targetDistanceLimit * 2 / 3 && particleInHotboxCounter >= 20)
        offset = -1;
    floor = (center.y - 160) * 16;

    while (current) {
        Particle *p = current;
        int32_t wrapped = p->state.bits.wrapped;
        int32_t angle, light, x, y;
        uint32_t color, command;
        int32_t zsum, depth, bias;
        register Packet *packet __asm__("$17");

        if (p->x < (center.x - 511) * 16) {
            if (wrapped) p->x += 16368;
            wrapped = 1;
        }
        if (p->x > (center.x + 511) * 16) {
            if (wrapped) p->x -= 16368;
            wrapped = 1;
        }
        if (p->y < floor) {
            if (wrapped) p->y += 8000;
            wrapped = 1;
        }
        if (p->y > floor + 8000) {
            if (wrapped) p->y -= 8000;
            wrapped = 1;
        }
        if (p->z < (center.z - 511) * 16) {
            if (wrapped) p->z += 16368;
            wrapped = 1;
        }
        if (p->z > (center.z + 511) * 16) {
            if (wrapped) p->z -= 16368;
            wrapped = 1;
        }
        if (wrapped) {
            if (!offset) p->state.word |= 0x08000000;
            p->state.bits.wrapped = !p->state.bits.wrapped;
        }

        if (OBJ_SNOW_D_0E50) {
            p->x += 40 + (particleWind[0] * 2 - p->speed);
            p->y += fall - ((p->speed - 40) >> 1);
            p->z += 40 + (particleWind[2] * 2 - p->speed);
        } else {
            p->x += 40 - p->speed;
            p->y += fall - ((p->speed - 40) >> 2);
            p->z += 40 - p->speed;
        }

        p->angle += p->rotation;
        angle = p->angle;
        screen.x = p->x >> 4;
        screen.y = p->y >> 4;
        screen.z = p->z >> 4;
        EGSDisplayTransformWorldToScreen(&screen, &screen);

        packet = &p->packet;
        if (screen.z <= 0 || offset < 0 || (p->state.word & 0x08000000)) {
            packet->xy0 = packet->xy1 = packet->xy2 = 0x04000400;
            if (offset > 0) p->state.word &= ~0x08000000;
        } else {
            zsum = screen.z + offset;
            depth = (zsum >> 2) - (zsum >> 4);
            bias = *(int8_t *)(group + 46) - 16;
            depth += bias;
            if (depth < 0) depth = 0;
            p->packet.depth = depth;
            light = screen.z + (offset >> 1);
            if (light > 1400) light = 1400;
            light = ((1400 - light) >> 3) + 60;
            if (light > 255) light = 255;
            if (wrapped) light >>= 1;

            x = screen.x + (cosTable[(angle >> 7) & 31] >> 11);
            y = screen.y + (-cosTable[((angle + 1024) >> 7) & 31] >> 11);
            p->packet.xy0 = ((uint32_t)-y << 16) + (x & 65535);

            x = screen.x + (cosTable[((angle + p->angle1) >> 7) & 31] >> 11);
            y = screen.y + (-cosTable[(((angle + p->angle1) + 1024) >> 7) & 31] >> 11);
            p->packet.xy1 = ((uint32_t)-y << 16) + (x & 65535);
            color = (light << 16) + (light << 8) + light;

            /* Keep the final corner's temporaries live across the color update. */
            {
                register int32_t sine __asm__("$5");
                int32_t rot;
                register int32_t cy __asm__("$8");
                register int32_t cx __asm__("$7");

                rot = angle + p->angle2;
                cx = screen.x;
                cy = screen.y;
                x = cx + (cosTable[(rot >> 7) & 31] >> 11);
                sine = -cosTable[((rot + 1024) >> 7) & 31];
                y = cy + (sine >> 11);
                p->packet.xy2 = ((uint32_t)-y << 16) + (x & 65535);
            }
            command = 0x22000000;
            p->packet.color = color | command;
            p->packet.type = 3;
        }
        current = p->next;
    }
}
