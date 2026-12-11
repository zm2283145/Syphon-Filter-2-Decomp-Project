#include "sf/recovered.h"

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
