#include "sf/recovered.h"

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
