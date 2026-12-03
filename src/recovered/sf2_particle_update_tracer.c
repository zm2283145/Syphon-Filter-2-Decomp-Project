#include "sf/recovered.h"

#include "sf/recovered.h"

/* ParticleUpdateTracer: SYPHON.MAP name. Ages each tracer particle of the group (freeing expired ones), projects its
 * head and tail to screen space to build the line endpoints and depth-based brightness, then advances both by the
 * particle velocity. Clears tracerGroup once the group is empty. */
void ParticleUpdateTracer(uint8_t *group)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern uint8_t *tracerGroup;
    extern void ParticleFree(uint8_t *group, uint8_t *particle, uint8_t *prev);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *p;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *t;
    Vec3 scr;
    Vec3 tail;
    int z;
    int c;
    int b;

    p = *(uint8_t **)group;
    prev = 0;
    while (p) {
        next = *(uint8_t **)(p + 12);
        t = p;
        if (--*(int16_t *)(p + 38) == 0) {
            ParticleFree(group, p, prev);
        } else {
            *(int *)(p + 72) = 0x04000400;
            *(int *)(p + 64) = 0x04000400;
            tail.x = *(int16_t *)(p + 88);
            tail.y = *(int16_t *)(p + 42);
            tail.z = *(int16_t *)(p + 44);
            ParticleTransformWorldToScreen(p, &scr);
            if (scr.z > 0) {
                *(int *)(p + 72) = (uint16_t)scr.x - (scr.y << 16);
                z = scr.z;
                ParticleTransformWorldToScreen(&tail, &scr);
                if (scr.z > 0) {
                    *(int *)(p + 64) = (uint16_t)scr.x - (scr.y << 16);
                    z = (z + scr.z) / 2;
                    c = (z >> 2) - (z >> 4);
                    b = *(int8_t *)(group + 46) - 16;
                    c += b;
                    if (c < 0) {
                        c = 0;
                    }
                    *(int16_t *)(p + 52) = c;
                }
            }
            *(int *)(t + 0) += *(int *)(t + 16);
            *(int16_t *)(t + 88) += *(int *)(t + 16);
            c = *(int *)(t + 20) / 4096;
            *(int *)(t + 4) += c;
            *(int16_t *)(t + 42) += c;
            *(int *)(t + 8) += *(int *)(t + 24);
            *(int16_t *)(t + 44) += *(int *)(t + 24);
            prev = p;
        }
        p = next;
    }
    if (*(uint8_t **)group == 0) {
        tracerGroup = 0;
    }
}

