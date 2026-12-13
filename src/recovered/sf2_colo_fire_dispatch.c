#include "sf/recovered.h"

void SF2Mission_ColoFireDispatch(uint8_t *message)
{
#define I16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define I32(base, offset) (*(int32_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define POSITION(vector) do {                       \
    uint8_t *model = PTR(PTR(object, 8), 12);       \
    int32_t y, z;                                   \
    (vector).x = I32(model, 20);                    \
    y = I32(model, 24);                             \
    (vector).y = y;                                 \
    __asm__ volatile("" : : "m"((vector).y));       \
    z = I32(model, 28);                             \
    (vector).y = -y;                                \
    (vector).z = z;                                 \
} while (0)
    typedef struct {
        int32_t x, y, z;
        uint32_t opaque;
    } ColoPoint;
    extern int32_t PathHandleEx(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern void ParticleFireMove(int16_t, int32_t *);
    extern void ParticleFireHide(int16_t);
    extern char *ParticleFindGroup(int32_t);
    extern void ParticleInitEmitterPoint(void *);
    extern void ParticleInitDirection(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleInitEffectTexture(int32_t, int32_t, int32_t);
    extern uint8_t *ParticleExplosion(int32_t, int32_t *, int32_t, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern int32_t ObjectRestorePositionNPathInfo(uint8_t *, const uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t PathSetupEX(void *, uint8_t);
    extern int32_t rand(void);
    extern int32_t particleInitFlag;
    extern uint8_t sf_colo_path_options[];
    extern ColoPoint sf_colo_fire_direction[];
    struct {
        uint8_t end;
        uint8_t unused[7];
        ColoPoint position;
        ColoPoint direction;
    } scratch;
    register uint8_t *object __asm__("$17");
    register uint8_t *group __asm__("$18");
    register ColoPoint *direction __asm__("$19");
    int32_t kind, id, draw;
    uint8_t *emitter;

    object = (uint8_t *)(uintptr_t)gGobjArray[I32(message, 8)];
    kind = U16(message, 0);
    if (kind == 9) {
        if (!PTR(object, 12) || !(object[0] & 8))
            return;
        PathHandleEx(object, (int32_t)(uintptr_t)sf_colo_path_options, 1, 0, -1, -1, &scratch.end);
        if (!scratch.end) {
            {
                register ColoPoint *point __asm__("$16") = &scratch.position;
                if (object[39] & 2)
                    goto hide;
                __asm__("" : "=r"(point) : "0"(point));
                POSITION(scratch.position);
                ParticleFireMove(I16(object, 2), &point->x);
                ParticleFireMove((int16_t)(U16(object, 2) | 0x1000), &point->x);
            }
            if (gExeTick == 32) {
                register int32_t n __asm__("$16") = 0;
                register int32_t group_id __asm__("$4");
                /* Keep the counter and stack pointer live across the group lookup. */
                __asm__("" : "=r"(n) : "0"(n));
                group_id = I16(object, 2);
                __asm__ volatile("" : "=r"(group_id) : "0"(group_id));
                direction = &scratch.direction;
                group = (uint8_t *)ParticleFindGroup(group_id);
                __asm__("" : "=r"(direction) : "0"(direction));
                do {
                    register int32_t extent __asm__("$3");
                    scratch.direction = sf_colo_fire_direction[0];
                    ParticleInitLifeColorNoInfrared(16, 0x808080);
                    ParticleInitEmitterPoint(&scratch.position);
                    draw = rand();
                    extent = (I32(PTR(group, 0), 16) >> 1) + 31;
                    __asm__("" : "=r"(extent) : "0"(extent));
                    scratch.direction.x = (draw & 63) - extent;
                    draw = rand();
                    extent = (I32(PTR(group, 0), 24) >> 1) + 31;
                    __asm__("" : "=r"(extent) : "0"(extent));
                    scratch.direction.z = (draw & 63) - extent;
                    scratch.direction.y = rand() & 63;
                    particleInitFlag = 0;
                    ParticleInitDirection(&direction->x, 0, 0);
                    emitter = ParticleInitEffectTexture(7, 1365, -1);
                    if (emitter) {
                        U32(emitter, 4) = 0x80004000U;
                        I16(emitter, 20) = 2;
                    }
                    n++;
                } while (n < 2);
                ParticleExplosion(-1, &scratch.position.x, 0, 8192, 1);
            }
            id = I16(object, 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        } else {
hide:
            object[0] &= 0xf7;
            I16(PTR(object, 24), 8) = -1;
            object[39] = (object[39] & 0xfe) | 2;
            ParticleFireHide(I16(object, 2));
            ParticleFireHide((int16_t)(U16(object, 2) | 0x1000));
        }
    } else if (kind == 5) {
        object[0] |= 0x40;
    } else if (kind == 4) {
        object[0] &= 0xbf;
    } else if (kind == 16) {
        register uint32_t flags __asm__("$4") = object[0];
        __asm__("" : "=r"(flags) : "0"(flags));
        if (!(flags & 8) && I16(PTR(object, 24), 8) > 0) {
            register uint32_t enabled __asm__("$2");
            register uint8_t *graphics __asm__("$3") = PTR(object, 8);
            enabled = flags | 8;
            __asm__("" : "=r"(enabled) : "0"(enabled));
            __asm__("" : "=r"(graphics) : "0"(graphics));
            object[0] = enabled;
            graphics[8] &= 0xf7;
            id = I16(object, 2);
            object[39] |= 1;
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
            {
                register ColoPoint *point __asm__("$16");
                register int32_t *position __asm__("$5");
                register int32_t strength __asm__("$6");
                register uint8_t *model __asm__("$3") = PTR(PTR(object, 8), 12);
                register int32_t component __asm__("$2");
                register int32_t z __asm__("$3");
                __asm__ volatile("" : "=r"(model) : "0"(model));
                point = &scratch.direction;
                __asm__ volatile("" : "=r"(point) : "0"(point));
                component = I32(model, 20);
                __asm__ volatile("" : "=r"(component) : "0"(component));
                position = &point->x;
                __asm__ volatile("" : "=r"(position) : "0"(position));
                scratch.direction.x = component;
                __asm__ volatile("" : : "m"(scratch.direction.x));
                component = I32(model, 24);
                __asm__ volatile("" : "=r"(component) : "0"(component));
                strength = 4096;
                __asm__ volatile("" : "=r"(strength) : "0"(strength));
                scratch.direction.y = component;
                __asm__ volatile("" : : "m"(scratch.direction.y));
                z = I32(model, 28);
                __asm__ volatile("" : "=r"(z) : "0"(z));
                scratch.direction.y = -component;
                scratch.direction.z = z;
                emitter = ParticleFireShow(I16(object, 2), position, strength, 17);
                I16(emitter, 26) = 0;
                emitter = ParticleFireShow((int16_t)(U16(object, 2) | 0x1000), &point->x, 6144, 16);
            }
            I16(emitter, 26) = 0;
        }
    } else if (kind == 39) {
        ObjectSavePosition(object, message);
    } else if (kind == 40) {
        if ((uint8_t)ObjectRestorePositionNPathInfo(object, message)) {
            id = I16(object, 2);
            object[0] &= 0xf7;
            SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
        } else if (I16(PTR(object, 24), 8) > 0) {
            PTR(object, 8)[8] |= 8;
        } else {
            object[39] |= 2;
        }
    } else if (kind == 2) {
        register uint8_t *actor __asm__("$4");
        register uint8_t *graphics __asm__("$3");
        register int32_t reset __asm__("$2");
        register uint32_t flags __asm__("$2");
        object[38] = 0;
        LevelCreateGOBJ(I16(object, 2), 0);
        actor = object;
        __asm__("" : "=r"(actor) : "0"(actor));
        reset = 255;
        __asm__("" : "=r"(reset) : "0"(reset));
        actor[37] = reset;
        __asm__("" : : "m"(actor[37]));
        flags = actor[0];
        __asm__("" : "=r"(flags) : "0"(flags));
        graphics = PTR(actor, 8);
        __asm__("" : "=r"(graphics) : "0"(graphics));
        actor[0] = flags & 0xb7;
        graphics[8] |= 8;
        PathSetupEX(actor, 1);
    }
#undef POSITION
#undef PTR
#undef U32
#undef I32
#undef U16
#undef I16
}
