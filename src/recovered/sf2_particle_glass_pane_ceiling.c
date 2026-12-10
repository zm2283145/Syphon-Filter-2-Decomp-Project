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
