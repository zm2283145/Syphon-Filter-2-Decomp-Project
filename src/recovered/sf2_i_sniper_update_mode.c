#include "sf/recovered.h"

/* Adapted under MIT from Syphon-Filter-3-Decomp-Project,
 * src/recovered/i_sniper_update_mode.c at ca2d0eb7e39d51e6a6e31f546b884dc3e593528e.
 * The SF2 camera and HUD bindings, mode cases, and switch table are separate. */
void iSniperUpdateMode(uint8_t *gobj, int32_t mode)
{
    typedef struct {
        int32_t x, y, z, pad;
    } SniperVector;
    extern void JoystickSetCamtrollerModeSniper(uint8_t *, int32_t, int32_t);
    extern void JoystickSetCamtrollerModeGrenade(uint8_t *, int32_t, int32_t);
    extern void JoystickSetCamtrollerModeAim(uint8_t *, int32_t, int32_t);
    extern void JoystickSetCamtrollerModeLook(uint8_t *, int32_t, int32_t);
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int32_t, uint8_t *);
    extern void CameraShiftTarget(uint8_t *, uint8_t *);
    extern uint8_t gMissionFailed[], gDifficultyHard[];
    extern SniperVector sniperMoveStart, sniperMoveLimits, sniperMoveIn, sniperMoveOut, sniperShakeLimits;
    extern void *memset(void *, int32_t, uint32_t);
    extern int32_t rand(void);
    struct {
        union {
            struct { SniperVector start, limits, in, out; } move;
            struct { SniperVector limits, copy, point; } shake;
        } vectors;
        volatile int32_t mode;
        uint32_t pad;
        uint8_t *volatile iface;
    } scratch;
    register uint8_t *object __asm__("$19");
    register uint8_t *data __asm__("$16");
    register uint8_t *player __asm__("$18");
    register uint8_t *state __asm__("$20");
    register uint32_t active __asm__("$22");
    register int32_t ui __asm__("$23");
    register int32_t target __asm__("$21");
    register uint8_t *iface __asm__("$8");
    register uint8_t *stateArg __asm__("$4");
    register uint32_t highest __asm__("$2");
    register int32_t selected __asm__("$8");
    int32_t value;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define PLAYER_CAMERA (*(uint8_t **)(player + 164))
#define ACTIVATE(value) (player[212] = (value))
#define MOVE_CAMERA(view_, flag_, from_, to_, value_) do { \
    register uint8_t *camera_ __asm__("$5"); \
    register uint8_t *fromValue_ __asm__("$4"); \
    register int32_t duration_ __asm__("$6"); \
    register uint8_t *viewArg_ __asm__("$7"); \
    __asm__ ("lw %0,164(%4)\n\tmove %3,%5\n\tsb %6,212(%4)\n\t" \
             "addiu %1,%0,%7\n\tlw %2,%8(%0)" \
             : "=r"(camera_), "=r"(fromValue_), "=r"(duration_), "=r"(viewArg_) \
             : "r"(player), "r"(view_), "r"(flag_), "i"(from_), "i"(value_) : "memory"); \
    CameraSetMoveValue(fromValue_, camera_ + (to_), duration_, viewArg_); \
} while (0)
    object = gobj;
    BIND(object);
    scratch.mode = mode;
    data = *(uint8_t **)(object + 32);
    BIND(data);
    active = 0;
    BIND(active);
    state = data + 512;
    BIND(state);
    player = *(uint8_t **)(data + 224);
    BIND(player);
    iface = *(uint8_t **)(data + 216);
    BIND(iface);
    /* The exact leaf at 0x80048548 uses only v0/v1/a0/a1; save the UI
     * pointer in the call's delay slot before it is needed by either path. */
    stateArg = state;
    __asm__ (".set\tnoreorder\n\tjal iSniperGetHighestSetMode\n\t"
             "sw %3,%1\n\t.set\treorder"
             : "=r"(highest), "=m"(scratch.iface)
             : "r"(stateArg), "r"(iface) : "$3", "$5", "memory");
    selected = scratch.mode;
    BIND(selected);
    ui = 0;
    if (highest < (uint32_t)selected) {
        register uint8_t *camera __asm__("$5");
        register uint8_t *view __asm__("$16");
        register int32_t switchIndex __asm__("$3");
        register uint32_t dispatchOffset __asm__("$2");
        static const void *const destinations[] = {
            &&aim, &&scope, &&sniper, &&shortScope, &&aim,
            &&shortScope, &&grenade, &&grenade, &&look,
        };
        value = 173;
        BIND(value);
        target = -1;
        BIND(target);
        switchIndex = selected - 1;
        BIND(switchIndex);
        *(int32_t *)(data + 516) = selected;
        if ((uint32_t)switchIndex >= 9)
            goto invalid;
        __asm__ ("sll %0,%1,2" : "=r"(dispatchOffset) : "r"(switchIndex));
        goto *(void *)*(const void *const *)((const uint8_t *)destinations + dispatchOffset);
sniper:
            JoystickSetCamtrollerModeSniper(object, 1, 0);
            ui = 3;
            if (!state[409])
                *(int32_t *)(state + 96) = 827;
            target = *(int32_t *)(state + 96);
            value = 216;
            active = 1;
            goto applyMode;
scope:
            ui = *(int32_t *)(*(uint8_t **)(object + 32) + 204) == 32 ? 6 : 4;
            JoystickSetCamtrollerModeSniper(object, 1, 0);
            if (!state[409])
                *(int32_t *)(state + 92) = 827;
            target = *(int32_t *)(state + 92);
            value = 173;
            active = 1;
            goto applyMode;
shortScope:
            ui = 2;
            JoystickSetCamtrollerModeSniper(object, 1, 0);
            target = 367;
            active = 1;
            goto applyMode;
grenade:
            JoystickSetCamtrollerModeGrenade(object, 1, 0);
            selected = scratch.mode;
            BIND(selected);
            if (selected == 8) {
                register uint8_t *sequenceView __asm__("$17");
                register int32_t enabled __asm__("$16");
                register uint8_t *firstCamera __asm__("$4");
                register uint8_t *firstViewArg __asm__("$5");
                scratch.vectors.move.start = sniperMoveStart;
                scratch.vectors.move.limits = sniperMoveLimits;
                scratch.vectors.move.in = sniperMoveIn;
                scratch.vectors.move.out = sniperMoveOut;
                __asm__ ("" : : "m"(scratch.vectors.move));
                *(SniperVector *)(player + 176) = scratch.vectors.move.start;
                *(SniperVector *)(player + 196) = scratch.vectors.move.limits;
                sequenceView = player + 168;
                BIND(sequenceView);
                firstViewArg = sequenceView;
                BIND(firstViewArg);
                firstCamera = PLAYER_CAMERA;
                BIND(firstCamera);
                enabled = 1;
                ACTIVATE(enabled);
                BIND(enabled);
                CameraSetTarget(firstCamera + 2268, firstViewArg);
                *(SniperVector *)(player + 176) = scratch.vectors.move.in;
                *(SniperVector *)(player + 196) = scratch.vectors.move.limits;
                MOVE_CAMERA(sequenceView, enabled, 2440, 2472, 2272);
                *(SniperVector *)(player + 176) = scratch.vectors.move.out;
                *(SniperVector *)(player + 196) = scratch.vectors.move.limits;
                MOVE_CAMERA(sequenceView, enabled, 2424, 2456, 2272);
            }
            goto applyMode;
aim:
            JoystickSetCamtrollerModeAim(object, 1, 0);
            active = 1;
            goto applyMode;
look:
            JoystickSetCamtrollerModeLook(object, 1, 0);
            goto applyMode;
invalid:
            *(int32_t *)(data + 516) = 0;
applyMode:
        {
            register int32_t enabled __asm__("$17");
            register uint8_t *fromValue __asm__("$4");
            register int32_t duration __asm__("$6");
            register uint8_t *viewArg __asm__("$7");
            register uint8_t *targetView __asm__("$5");
            view = player + 168;
            BIND(view);
            __asm__ ("move %4,%6\n\tlw %0,164(%5)\n\taddiu %3,$0,1\n\t"
                     "sw %7,176(%5)\n\tsb %3,212(%5)\n\t"
                     "addiu %1,%0,156\n\tlw %2,4(%0)"
                     : "=&r"(camera), "=&r"(fromValue), "=&r"(duration), "=&r"(enabled), "=&r"(viewArg)
                     : "r"(player), "r"(view), "r"(value) : "memory");
            CameraSetMoveValue(fromValue, camera + 188, duration, viewArg);
            targetView = view;
            if (target > 0) {
                register uint8_t *targetCamera __asm__("$4") = PLAYER_CAMERA;
                BIND(targetCamera);
                *(int32_t *)(player + 176) = target;
                ACTIVATE(enabled);
                CameraSetTarget(targetCamera, targetView);
            }
        }
        if (ui && !gMissionFailed[0])
            InterfaceSetMode((uint32_t)scratch.iface, ui);
    }
    {
        register uint32_t shake __asm__("$2");
        register int32_t factor __asm__("$16");
        register int32_t randomValue __asm__("$2");
        register int32_t sign __asm__("$3");
        register int32_t high __asm__("$8");
        register int32_t quotient __asm__("$4");
        register uint8_t *shakeView __asm__("$5");
        BIND(active);
        if (gMultiPlayerFlag) {
            shake = (uint8_t)active;
            goto hasDifficulty;
        }
        if (!gDifficultyHard[0])
            goto updateState;
        shake = (uint8_t)active;
hasDifficulty:
        BIND(shake);
        if (!shake)
            goto updateState;
        scratch.vectors.shake.limits = sniperShakeLimits;
        memset(&scratch.vectors.shake.point, 0, sizeof(SniperVector));
        /* Signed reciprocal for truncating division by 113. */
        factor = 0x487E0000;
        randomValue = rand();
        factor |= 0xDE05;
        __asm__ ("mult %4,%5\n\tsra %0,%4,31\n\tmfhi %1\n\tsra %2,%1,5\n\tsubu %2,%2,%0"
                 : "=&r"(sign), "=&r"(high), "=&r"(quotient), "=r"(factor)
                 : "r"(randomValue), "3"(factor));
        scratch.vectors.shake.point.x = randomValue - quotient * 113 - 56;
        randomValue = rand();
        __asm__ ("mult %5,%6\n\taddiu %3,%7,168\n\tsra %0,%5,31\n\t"
                 "sw $0,%4\n\tmfhi %1\n\tsra %2,%1,5\n\tsubu %2,%2,%0"
                 : "=&r"(sign), "=&r"(high), "=&r"(quotient), "=&r"(shakeView),
                   "=m"(scratch.vectors.shake.point.z)
                 : "r"(randomValue), "r"(factor), "r"(player));
        scratch.vectors.shake.point.y = randomValue - quotient * 113 - 56;
        scratch.vectors.shake.copy = scratch.vectors.shake.point;
        __asm__ ("" : : "m"(scratch.vectors.shake.copy));
        *(SniperVector *)(player + 176) = scratch.vectors.shake.copy;
        *(SniperVector *)(player + 196) = scratch.vectors.shake.limits;
        ACTIVATE(1);
        CameraShiftTarget(PLAYER_CAMERA + 2268, shakeView);
    }
updateState:
    {
        register uint32_t selected __asm__("$8") = scratch.mode;
        BIND(selected);
        if (selected < 10)
            *(uint32_t *)(state + 8) |= 1u << selected;
        else
            (*(uint8_t **)(object + 8))[8] &= ~0x10;
    }
#undef ACTIVATE
#undef MOVE_CAMERA
#undef PLAYER_CAMERA
#undef BIND
}
