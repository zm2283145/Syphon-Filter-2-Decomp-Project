#include "sf/recovered.h"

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
