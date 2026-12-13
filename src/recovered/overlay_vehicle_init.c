#include "sf/recovered.h"

void VEHICLEObjInit(uint8_t *object, int32_t unused, uint32_t options)
{
    extern void InitCallee_8015BB50(int32_t id, int32_t value);
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, uint32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, uint32_t, int32_t, int32_t, int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(void *, int32_t);

    (void)unused;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 7;
    object[0x25] = 0xaa;
    TargetInitGobj(object, *(void **)(object + 0x14), 3);
    if (options & 1)
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;

    {
        register uint32_t keepMotion __asm__("$8") = 0xff00ffff;
        register uint8_t *pathObject __asm__("$4") = object;
        register int32_t pathMode __asm__("$5") = 1;
        register uint32_t state1 __asm__("$6");
        register uint32_t state0 __asm__("$2");
        register uint32_t state24 __asm__("$3");
        register uint32_t flagsMask __asm__("$7");
        register uint32_t flags __asm__("$2");
        register uint32_t toggle __asm__("$6");
        register uint32_t motionMode __asm__("$2");
        register uint32_t combined __asm__("$3");

        __asm__ ("" : "=r"(keepMotion), "=r"(pathObject), "=r"(pathMode)
                    : "0"(keepMotion), "1"(pathObject), "2"(pathMode) : "memory");
        state1 = object[1];
        state0 = object[0];
        state24 = object[0x24];
        __asm__ volatile ("" : "=r"(state1), "=r"(state0), "=r"(state24)
                             : "0"(state1), "1"(state0), "2"(state24));
        flagsMask = 0xfffff0ff;
        __asm__ volatile ("" : "=r"(flagsMask) : "0"(flagsMask) : "memory");
        *(uint32_t *)(object + 0x10) = 0;
        __asm__ ("" : "=r"(state0) : "0"(state0) : "memory");
        state0 &= 0x95;
        __asm__ ("" : "=r"(state0) : "0"(state0));
        object[0] = state0;
        flags = *(uint32_t *)(object + 4);
        __asm__ ("" : "=r"(flags), "=r"(state1) : "0"(flags), "1"(state1));
        state1 &= 0x80;
        __asm__ ("" : "=r"(state1) : "0"(state1));
        object[1] = state1;
        toggle = object[0];
        __asm__ ("" : "=r"(toggle), "=r"(state24) : "0"(toggle), "1"(state24));
        state24 |= 0x80;
        __asm__ ("" : "=r"(state24) : "0"(state24));
        object[0x24] = state24;
        __asm__ ("" : "=r"(flags) : "0"(flags) : "memory");
        flags &= flagsMask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(object + 4) = flags;
        motionMode = options & 4 ? 3 : 0;
        __asm__ ("" : "=r"(motionMode), "=r"(toggle) : "0"(motionMode), "1"(toggle) : "memory");
        motionMode <<= 16;
        combined = *(uint32_t *)(object + 4);
        object[0] = toggle & 0xef;
        combined &= keepMotion;
        combined |= motionMode;
        __asm__ ("" : "=r"(combined) : "0"(combined));
        *(uint32_t *)(object + 4) = combined;
        PathSetupEX(pathObject, pathMode);
    }
    if (*(uint32_t *)(object + 0xc) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7f;
        MovementGobjInit(object, 0, 0, 0, 0);
    }
    PhysicsGobjBasicInit(object, 0xa000, 1);
    CollisionGobjBasicInit(object, *(uint32_t *)(*(uint8_t **)(object + 0xc) + 4),
                           0x406, 0x800, -1, 0xc00);
    if ((object[1] & 0x80) ||
        !(*(uint16_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 74) & 2)) {
        (*(uint8_t **)(object + 8))[0xb] |= 0x40;
    } else {
        (*(uint8_t **)(object + 8))[8] |= 8;
    }
    *(uint32_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 48) = 0;
    GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(object + 8) + 12, 0);
    *(uint32_t *)(object + 4) &= 0xffff0fff;
}
