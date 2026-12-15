#include "sf/recovered.h"

int32_t iSniperGetHighestSetMode(const uint8_t *state)
{
    uint32_t modes = *(const uint32_t *)(state + 8);
    int32_t mode = 9;

    while (mode && !(modes & (1u << mode)))
        --mode;
    return mode;
}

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

/* iSniperClearMode: leaves the player's highest active aim/sniper mode: for modes 2/3 re-arms the sniper camera target from the player's view record (+0xA4: 827 when the camera is not in use, one word or the whole vector from +0x3C) when bit 11 of the weapon bit array is set, then restores the camtroller mode (sniper, grenade after recording the manual aim point, aim or look by mode), clears the request word and the HUD flag bit 4, resets the interface mode unless it is 10/11, clears the mode bit and the next highest set bit, and calls iSniperUpdateMode. Fresh C; 9-case switch with its jump table at 0x8010A36C */
void iSniperClearMode(uint8_t *gobj)
{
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
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfSnVec;
    extern void JoystickSetCamtrollerModeSniper(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeGrenade(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeAim(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeLook(uint8_t *gobj, int32_t a, int32_t b);
    extern void PlayerRecordGrenadeTargetPointUponManualAimRelease(uint8_t *gobj);
    extern void iSniperUpdateMode(uint8_t *gobj, int32_t mode);
    extern uint32_t sfSetMode(uint8_t *iface, int32_t mode) __asm__("InterfaceSetMode");
    uint8_t *state;
    uint8_t *player;
    uint8_t *iface;
    uint8_t *view;
    int32_t mode;
    uint8_t cleared = 0;

    state = *(uint8_t **)(gobj + 32) + 512;
    player = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 224);
    mode = iSniperGetHighestSetMode(state);
    iface = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 216);
    switch (mode) {
    case 3:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 96) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 96) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 96) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 2:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 92) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 92) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 92) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 4:
    case 6:
        JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        cleared = 1;
        break;
    case 7:
        PlayerRecordGrenadeTargetPointUponManualAimRelease(gobj);
    case 8:
        JoystickSetCamtrollerModeGrenade(gobj, 0, 0);
        cleared = 1;
        break;
    case 1:
    case 5:
        JoystickSetCamtrollerModeAim(gobj, 0, 0);
        cleared = 1;
        break;
    case 9:
        JoystickSetCamtrollerModeLook(gobj, 0, 0);
        cleared = 1;
        break;
    }
    *(int32_t *)(state + 4) = 0;
    (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    if (*(int32_t *)(iface + 100) && (uint32_t)(*(int32_t *)(iface + 96) - 10) >= 2)
        sfSetMode(iface, 1);
    if (cleared)
        *(uint32_t *)(state + 8) &= ~(1 << mode);
    mode = iSniperGetHighestSetMode(state);
    *(uint32_t *)(state + 8) &= ~(1 << mode);
    iSniperUpdateMode(gobj, mode);
#undef BIT_ARRAY_TEST
}

int SniperSetMode(uint8_t *player, unsigned char on)
{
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
        (bits_[word_] & mask_) != 0; \
    })

    extern struct { char pad[29]; unsigned char mode; char pad2[6]; } gWeaponInfo[];
    extern void iSniperUpdateMode(uint8_t *, int);
    extern void iSniperClearMode(uint8_t *);

    if (on) {
        uint8_t *state = *(uint8_t **)(player + 16);
        int mode;
        if (state[12] == 8 && !BIT_ARRAY_TEST(state, 21)) {
            mode = 9;
        } else {
            mode = gWeaponInfo[*(int *)(*(uint8_t **)(player + 32) + 204)].mode;
        }
        iSniperUpdateMode(player, mode);
    } else {
        iSniperClearMode(player);
    }
    return *(int *)(*(uint8_t **)(player + 32) + 516) == 0;
}

uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *out)
{
#define LOS_HIT_VALID(h) ({ int _v = 0; if ((h) != 0 && (uint32_t)((h)->type - 1) < 2) _v = 1; _v; })
    typedef struct { uint8_t pad0[8]; int32_t type; uint8_t pad1[60]; uint8_t *object; } LOSHit;
    extern int32_t gLevelGameObjCount;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gMultiPlayerFlag;
    uint8_t *data = *(uint8_t **)(sniper + 20);
    int32_t result = -1;

    if (out != 0) {
        LOSHit *hit = (LOSHit *)(data + 140);
        if (LOS_HIT_VALID(hit)) {
            int id = ({ int _id = -1; if (hit != 0 && (uint32_t)(hit->type - 1) < 2) _id = *(uint16_t *)(hit->object + 20) & 0x3FF; _id; });
            if (id >= 0 && id < gLevelGameObjCount
                && (gGobjArray_l[id][38] == 2 || gMultiPlayerFlag)
                && *(int32_t *)(*(uint8_t **)(sniper + 32) + 524) != 0) {
                result = id;
            }
        }
    }
    if (out != 0) {
        *out = result;
    }
    return data + 76;
}

uint8_t *SniperGetTargetHighVelocity(uint8_t *sniper, int id)
{
    extern uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *hit);
    int32_t hit;
    uint8_t *target = SniperGetTarget(sniper, &hit);

    if (hit >= 0 && hit != id) {
        uint8_t *obj = *(uint8_t **)(sniper + 32);
        int i;
        for (i = 0; i < 4; i++) {
            int16_t v = ((int16_t *)(obj + 528))[i];
            if (v < 0) break;
            if (v == id) {
                target = obj + 540 + i * 16;
                break;
            }
        }
    }
    return target;
}

/* Process the first blocking trace hit, then record up to four penetrated hits. */
void SniperCheckHits(uint8_t *input_sniper, int32_t input_weapon)
{
    typedef struct SniperHit {
        uint8_t pad0[8];
        int32_t type;
        uint8_t pad1[20];
        uint32_t details[4];
        uint8_t pad2[24];
        uint8_t *object;
    } SniperHit;
    typedef struct SniperResults {
        uint32_t pad0[3];
        uint32_t hit_flags;
        int16_t subsequent_ids[4];
        int16_t target_id;
        int16_t alternate_id;
        uint32_t subsequent_details[4][4];
    } SniperResults;
    extern int32_t losSortedCount;
    extern SniperHit *losHitsSorted[];
    extern SniperHit *losBlocker;
    extern uint8_t **sniperObjects;
    extern uint8_t *sniperObjectInfo;
    extern uint8_t *sniperPlayerOne;
    extern uint8_t *sniperPlayerTwo;
    extern uint8_t gDifficultyHard;
    extern uint8_t gNPCNightVisionStringsOn;
    extern uint8_t sniperWeaponInfo[][36];
    extern uint32_t sniperMultiplayerMode;
    extern const char *sniperTargetLabel;
    extern const char *NPCGetSpecialString(int32_t id, int32_t mode);
    extern uint32_t HMDLOSLoop(uint8_t *mesh);
    extern int32_t TextIsStringShowing(int32_t string);
    extern void TextChangeStringDuration(int32_t string, int32_t ticks);
    extern int32_t InterfaceAddMarker(int32_t window, uint8_t *target, const char *label, int32_t ticks);
    register uint8_t *sniper __asm__("$19") = input_sniper;
    register int32_t weapon __asm__("$23") = input_weapon;
    register int32_t scan;
    register int32_t id __asm__("$16");
    register uint8_t *target __asm__("$17");
    register uint32_t hit_flags __asm__("$22");
    register uint8_t can_mark __asm__("$20");
    register const char *label __asm__("$21");
    register int32_t following __asm__("$18");
    register int32_t sub_count __asm__("$20");
    struct {
        int32_t count;
        uint32_t pad0;
        SniperResults *results;
    } scratch;
    uint8_t *data;
    uint8_t *object_info;
    SniperHit *hit;
    int32_t health;
    register uint8_t *subsequent __asm__("$21");

#define WORD_AT(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define HALF_AT(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((ptr) + (offset)))
#define DATA(ptr) PTR_AT(ptr, 32)
#define DISPLAY_FLAGS(ptr) WORD_AT(PTR_AT(ptr, 20), 232)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define SMALL(value) __extension__ ({                        \
    register int32_t constant __asm__("$8") = (value);         \
    KEEP(constant);                                           \
    constant;                                                 \
})
#define LOAD_COUNT() __extension__ ({                              \
    register int32_t count_value __asm__("$8");                     \
    __asm__ volatile ("lw %0,%1" : "=r"(count_value) : "m"(scratch.count)); \
    count_value;                                                     \
})
#define CLEAR_DISPLAY_FLAGS(obj) do {                                        \
    register uint8_t *state __asm__("$4") = PTR_AT((obj), 20);               \
    register uint32_t bits __asm__("$2");                                    \
    register uint32_t mask __asm__("$3");                                    \
    __asm__ volatile ("lui %1,0xffff\n\tlw %0,%2\n\tori %1,%1,0x3fff"         \
                      : "=r"(bits), "=r"(mask) : "m"(WORD_AT(state, 232)));   \
    WORD_AT(state, 232) = bits & mask;                                        \
} while (0)
#define HIT_ID(entry) ((entry) && (unsigned)((entry)->type - 1) < 2 \
                       ? (int32_t)(*(uint16_t *)((entry)->object + 20) & 0x3ff) : -1)
#define STOPS_TRACE(obj) __extension__ ({                                                 \
    __label__ stop_ready, keep_tracing;                                                  \
    register int32_t stop __asm__("$5") = 0;                                              \
    register int32_t stopped __asm__("$2");                                               \
    if ((obj) == sniperPlayerOne || (obj) == sniperPlayerTwo) {                           \
        stop = 1;                                                                        \
    } else {                                                                             \
        register int32_t entry_id __asm__("$3") = HALF_AT((obj), 2);                       \
        register int32_t entry_offset __asm__("$2");                                    \
        register uint8_t *entry_base __asm__("$3");                                      \
        register uint8_t *entry __asm__("$4");                                           \
        KEEP(entry_id);                                                                  \
        entry_offset = entry_id * 19;                                                    \
        __asm__ volatile ("" : "=r"(entry_offset) : "0"(entry_offset) : "memory");        \
        entry_base = sniperObjectInfo;                                                  \
        __asm__ ("" : "=r"(entry_offset) : "0"(entry_offset), "r"(entry_base));          \
        entry_offset = (uint32_t)entry_offset << 2;                                      \
        __asm__("addu %0,%1,%2" : "=r"(entry) : "r"(entry_offset), "r"(entry_base));       \
        object_info = entry;                                                             \
        KEEP(stop);                                                                      \
        if (object_info[42] == 65)                                                       \
            goto keep_tracing;                                                           \
        if (!(HALF_AT(object_info, 36) & 0x4000))                                        \
            goto keep_tracing;                                                           \
        stop = 1;                                                                        \
    }                                                                                    \
    KEEP(stop);                                                                          \
    stopped = stop;                                                                       \
    KEEP(stopped);                                                                       \
    goto stop_ready;                                                                     \
keep_tracing:                                                                            \
    stopped = stop;                                                                      \
    KEEP(stopped);                                                                       \
stop_ready:                                                                              \
    stopped;                                                                             \
})
#define PENETRATION_FLAGS(word) __extension__ ({          \
    register uint32_t flags __asm__("$2") = (word) & 0x6000; \
    KEEP(flags);                                         \
    flags;                                               \
})
    KEEP(sniper);
    KEEP(weapon);
    __asm__("" : : : "$30");
    scan = 0;
    KEEP(scan);
    {
        register uint8_t *start_data __asm__("$3") = DATA(sniper);
        register int32_t reset __asm__("$2");
        register int32_t count __asm__("$8") = losSortedCount;
        KEEP(start_data);
        KEEP(count);
        reset = -1;
        KEEP(reset);
        ((volatile uint32_t *)start_data)[131] = 0;
        ((volatile int16_t *)start_data)[268] = reset;
        ((volatile int16_t *)start_data)[269] = reset;
        ((volatile int16_t *)start_data)[264] = reset;
        start_data += 512;
        KEEP(start_data);
        __asm__("" : : : "memory");
        scratch.count = count;
        scratch.results = (SniperResults *)start_data;
        if (count <= 0)
            return;
    }

    do {
        SniperResults *results;
        int32_t marker;
        register int32_t found __asm__("$4");
        register unsigned mark_allowed __asm__("$4");
        {
            register int32_t hit_index __asm__("$2") = scan << 2;
            register SniperHit *entry __asm__("$3");
            __asm__ volatile ("lw %0,losHitsSorted(%1)\n\tnop"
                              : "=r"(entry) : "r"(hit_index), "m"(losHitsSorted[0]));
            hit = entry;
        }
        label = 0;
        if (!hit)
            goto primary_missing_hit;
        {
            register unsigned actor_type __asm__("$2");
            __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(actor_type) : "m"(hit->type));
            actor_type -= 1;
            KEEP(actor_type);
            found = -1;
            if (actor_type >= 2)
                goto primary_ready;
            {
                register uint32_t object_id __asm__("$2") = *(uint16_t *)(hit->object + 20);
                KEEP(object_id);
                found = object_id & 0x3ff;
            }
            goto primary_ready;
        }
primary_missing_hit:
        found = -1;
primary_ready:
        KEEP(found);
        {
            register int32_t type __asm__("$2") = ((const volatile SniperHit *)hit)->type;
            KEEP(type);
            if (type == SMALL(2))
                goto next_scan;
            id = found;
            KEEP(id);
        }
        losBlocker = hit;
        if (id == SMALL(-1))
            return;
        {
            register uint32_t index __asm__("$3") = (uint32_t)id << 2;
            register uint8_t **objects __asm__("$2");
            KEEP(index);
            objects = sniperObjects;
            KEEP(objects);
            index += (uintptr_t)objects;
            KEEP(index);
            target = *(uint8_t **)(uintptr_t)index;
        }
        {
            register unsigned category __asm__("$2") = ((const volatile uint8_t *)target)[38];
            register int32_t npc_type __asm__("$8") = 2;
            __asm__("" : "=r"(npc_type) : "0"(npc_type), "r"(category));
            if (category != npc_type)
                goto non_npc;
            label = NPCGetSpecialString(found, 0);
            goto target_ready;
        }
non_npc:
        if (id != HALF_AT(sniperPlayerOne, 2)) {
            if (!gMultiPlayerFlag || id != HALF_AT(sniperPlayerTwo, 2))
                return;
        }
target_ready:
        CLEAR_DISPLAY_FLAGS(target);
        can_mark = 0;
        hit_flags = HMDLOSLoop(PTR_AT(target, 8));
        if (sniperWeaponInfo[weapon][0]) {
            register uint32_t mode __asm__("$2") = WORD_AT(DATA(sniper), 516);
            KEEP(mode);
            mode = mode != 5;
            KEEP(mode);
            can_mark = mode;
        }
        if (hit_flags == 0)
            goto next_target;
        mark_allowed = can_mark;
        KEEP(mark_allowed);
        if (!mark_allowed && weapon != 32)
            goto next_target;
        {
            register SniperResults *out __asm__("$8");
            __asm__ volatile ("lw %0,%1" : "=r"(out) : "m"(scratch.results));
            out->hit_flags = hit_flags;
            out->target_id = id;
        }
        if (hit_flags & 1) {
            health = HALF_AT(PTR_AT(target, 24), 8);
            if (health <= 0)
                goto mark_hit;
            if (health != 0x7fff && (!gMultiPlayerFlag || (sniperMultiplayerMode & 1))) {
                uint8_t kind = (sniperObjectInfo + id * 76)[42];
                if (mark_allowed && !gDifficultyHard) {
                    data = DATA(sniper);
                    if ((WORD_AT(data, 516) == 1 || weapon == 13) &&
                        (unsigned)(kind - 2) >= 2 && !label) {
                        marker = WORD_AT(data, 1360);
                        if (marker == SMALL(-1) || !TextIsStringShowing(marker))
                            WORD_AT(DATA(sniper), 1360) =
                                InterfaceAddMarker(WORD_AT(DATA(sniper), 216), target, sniperTargetLabel, 8);
                        else
                            TextChangeStringDuration(marker, 8);
                        if (gMultiPlayerFlag) {
                            register uint8_t *other __asm__("$18");
                            register uint32_t offset __asm__("$2") =
                                -(uint32_t)(sniper == sniperPlayerOne) & 0x55c;
                            KEEP(offset);
                            marker = WORD_AT(DATA(sniper), 1364);
                            KEEP(marker);
                            __asm__("lw %0,sniperPlayerOne(%1)" : "=r"(other)
                                    : "r"(offset), "m"(sniperPlayerOne), "m"(sniperPlayerTwo));
                            KEEP(other);
                            if (marker == SMALL(-1) || !TextIsStringShowing(marker))
                                WORD_AT(DATA(sniper), 1364) =
                                    InterfaceAddMarker(WORD_AT(DATA(other), 216), target, sniperTargetLabel, 8);
                            else
                                TextChangeStringDuration(marker, 8);
                        }
                    }
                }
                DISPLAY_FLAGS(target) |= 0x8000;
            }
        }
        {
            register int32_t active_health __asm__("$2") = HALF_AT(PTR_AT(target, 24), 8);
            register unsigned night_vision __asm__("$2");
            KEEP(active_health);
            if (active_health <= 0)
                goto mark_hit;
            night_vision = can_mark;
            KEEP(night_vision);
            if (night_vision && label && !gNPCNightVisionStringsOn) {
                register uint8_t *marker_state __asm__("$2") = DATA(sniper);
                register int32_t marker_id __asm__("$4");
                register int32_t absent __asm__("$8") = -1;
                KEEP(absent);
                KEEP(marker_state);
                marker_id = WORD_AT(marker_state, 1368);
                KEEP(marker_id);
                if (marker_id == absent)
                    WORD_AT(DATA(sniper), 1368) =
                        InterfaceAddMarker(WORD_AT(marker_state, 216), target, label, 8);
                else
                    TextChangeStringDuration(marker_id, 8);
            }
        }
mark_hit:
        {
            register uint8_t *target_state __asm__("$2") = PTR_AT(target, 20);
            register uint32_t state_flags __asm__("$3");
            KEEP(target_state);
            state_flags = WORD_AT(target_state, 232);
            KEEP(state_flags);
            WORD_AT(target_state, 232) = state_flags | 0x4000;
        }
        {
            register unsigned weapon_index __asm__("$2") = weapon - 14;
            KEEP(weapon_index);
            if (weapon_index >= 2)
                return;
        }
        sub_count = 0;
        if (!(hit_flags & 1) && (!PENETRATION_FLAGS(hit_flags) || STOPS_TRACE(target)))
            return;
        KEEP(sub_count);

        {
            register int32_t count_value __asm__("$8") = LOAD_COUNT();
            register unsigned in_range __asm__("$2");
            following = scan + 1;
            KEEP(following);
            in_range = following < count_value;
            KEEP(in_range);
            if (!in_range)
                return;
        }
        {
            register uint8_t *base __asm__("$8");
            register uint32_t offset __asm__("$2") = sub_count << 1;
            KEEP(offset);
            __asm__ volatile ("lw %0,%1" : "=r"(base) : "m"(scratch.results));
            subsequent = (uint8_t *)(offset + (uintptr_t)base);
        }
        KEEP(subsequent);
following_body:
        {
            register SniperHit *next __asm__("$19");
            register int32_t hit_index __asm__("$2") = following << 2;
            register int32_t skip_type __asm__("$8");
            register int32_t actual_type __asm__("$2");
            __asm__ volatile ("lw %0,losHitsSorted(%1)"
                              : "=r"(next) : "r"(hit_index), "m"(losHitsSorted[0]));
            actual_type = ((const volatile SniperHit *)next)->type;
            __asm__ volatile ("li %0,2" : "=r"(skip_type) : "r"(actual_type));
            if (actual_type == skip_type)
                goto next_following;
            {
                register int32_t next_id __asm__("$2") = HIT_ID(next);
                KEEP(next_id);
                id = next_id;
                KEEP(id);
            }
            if (id < 0)
                return;
            target = sniperObjects[id];
            {
                register int32_t actor_type __asm__("$8");
                register unsigned actual_type __asm__("$2") = ((const volatile uint8_t *)target)[38];
                __asm__ volatile ("li %0,2" : "=r"(actor_type) : "r"(actual_type));
                if (actual_type != actor_type)
                    return;
            }
            hit_flags = HMDLOSLoop(PTR_AT(target, 8));
            if (!(hit_flags & 1) && (!PENETRATION_FLAGS(hit_flags) || STOPS_TRACE(target)))
                return;
            {
                register unsigned offset __asm__("$2") = sub_count << 4;
                register uint8_t *base __asm__("$8");
                register uint32_t first __asm__("$3");
                register uint32_t second __asm__("$4");
                register uint32_t third __asm__("$5");
                register uint32_t fourth __asm__("$6");
                KEEP(offset);
                HALF_AT(subsequent, 16) = id;
                __asm__ volatile ("lw %0,%1" : "=r"(base) : "m"(scratch.results));
                ++sub_count;
                offset += (uintptr_t)base;
                KEEP(offset);
                __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                                  : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                                  : "m"(next->details[0]), "m"(next->details[1]),
                                    "m"(next->details[2]), "m"(next->details[3]));
                results = (SniperResults *)(uintptr_t)offset;
                results->subsequent_details[0][0] = first;
                results->subsequent_details[0][1] = second;
                results->subsequent_details[0][2] = third;
                results->subsequent_details[0][3] = fourth;
            }
            subsequent += 2;
            if (sub_count >= 4)
                return;
            HALF_AT(subsequent, 16) = SMALL(-1);
next_following:
                {
                    register int32_t count_value __asm__("$8") = LOAD_COUNT();
                    register unsigned in_range __asm__("$2");
                    ++following;
                    KEEP(following);
                    in_range = following < count_value;
                    KEEP(in_range);
                    if (in_range)
                        goto following_body;
                }
            }
        return;
next_target:
            {
                register SniperResults *out __asm__("$8");
                __asm__ volatile ("lw %0,%1" : "=r"(out) : "m"(scratch.results));
                out->alternate_id = id;
            }
            CLEAR_DISPLAY_FLAGS(target);
next_scan:
            {
                register int32_t count_value __asm__("$8") = LOAD_COUNT();
                register unsigned in_range __asm__("$2");
                ++scan;
                KEEP(scan);
                in_range = scan < count_value;
                KEEP(in_range);
                if (!in_range)
                    break;
            }
        } while (1);
#undef STOPS_TRACE
#undef HIT_ID
#undef PENETRATION_FLAGS
#undef CLEAR_DISPLAY_FLAGS
#undef SMALL
#undef LOAD_COUNT
#undef KEEP
#undef DISPLAY_FLAGS
#undef DATA
#undef PTR_AT
#undef HALF_AT
#undef WORD_AT
}

/* Claude MAIN matcher round 11: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iSniperGetLOSPoint_800497A8: authored name (static sniper helper between SniperCheckHits and SniperCheckLOS; the prototype SYPHON.MAP lists only globals). When the camera's two zoom parameters (+1956, +2004 of the mode block, scalar or vector per +1948) are equal, projects the camera frame position onto the plane through the camera target along the frame's view axis (EGSGeometry_PointProjectOnPlane); otherwise falls back to LOSGetGobjLOSTestPoint. The frame Y is negated after the Z read, which keeps retail's two stores of pos.y */
void iSniperGetLOSPoint_800497A8(uint8_t *gobj, uint8_t *camera, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct line { struct vec4 p, d; };
    int32_t zoom[2];
    struct vec4 pos;
    struct vec4 target;
    struct vec4 dir;
    struct line ln;
    uint8_t *mode;
    uint8_t *frame;

    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[0] = *(int32_t *)(mode + 1956);
    else
        *(struct vec4 *)&zoom[0] = *(struct vec4 *)(mode + 1956);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[1] = *(int32_t *)(mode + 2004);
    else
        *(struct vec4 *)&zoom[1] = *(struct vec4 *)(mode + 2004);
    if (zoom[0] == zoom[1]) {
        frame = **(uint8_t ***)camera;
        pos.x = *(int32_t *)(frame + 20);
        pos.y = *(int32_t *)(frame + 24);
        pos.z = *(int32_t *)(frame + 28);
        pos.y = -pos.y;
        GameCameraGetTargetPosition(camera, &target);
        frame = **(uint8_t ***)camera;
        dir.x = *(int16_t *)(frame + 4);
        dir.y = *(int16_t *)(frame + 10);
        dir.z = *(int16_t *)(frame + 16);
        dir.y = -dir.y;
        ln.p = target;
        ln.d = dir;
        EGSGeometry_PointProjectOnPlane(&pos, &ln, out);
    } else {
        LOSGetGobjLOSTestPoint(gobj, out);
    }
}

/* Claude MAIN matcher round 29: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SniperCheckLOS: SniperCheckLOS (SYPHON.MAP; masked similarity 0.707 to the January prototype 0x80049428, also the SF1 name). Casts the per-player sniper line of sight: outside the scope modes it builds the direction from the camera parameter vectors (weapons 7-9 use the gobj LOS test point, weapon 8 raises it by 160 and takes the Y of the move vector) and runs _LOSPointAlongAngleDirectionYXZ; with a scope it casts along the camera forward axis. It records the no-hit bit, requests the aim, runs SniperCheckHits, drops the player's three marker strings when they are gone or no longer hit, records the blocker (position, normal, whole hit, material) and copies up to seven LOS windows into the player's sniper block. Field and helper names are authored. */
typedef struct SfSlVec { int32_t x, y, z, pad; } SfSlVec; typedef struct SfSlHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSlVec normal; SfSlVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSlHit; static inline uint8_t SlIsObj(SfSlHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; } static inline int32_t SlId(SfSlHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; } void SniperCheckLOS(uint8_t *gobj)
{
    typedef struct SfSlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSlMatrix;
    typedef struct SfSlRequest {
        SfSlVec *from;
        SfSlVec *to;
        uint8_t *ignore;
        int32_t ignore_target;
        SfSlVec *dir;
        SfSlVec *angles;
        int32_t length;
        uint8_t *no_hit;
        SfSlVec *hit_pos;
        SfSlVec *hit_normal;
        int32_t hit_info;
        int32_t *window_hit;
        void *window_info;
    } SfSlRequest;
    typedef struct SfSlWindow { SfSlVec normal; SfSlVec pos; uint8_t *owner; } SfSlWindow;
    typedef struct SfSlSniper {
        uint8_t pad_00[12];
        int32_t bones_hit;
        uint8_t pad_10[8];
        int16_t gobj_hit;
        uint8_t pad_1a[74];
        int32_t window_hit[1];
        int32_t window_info[1];
        uint8_t pad_6c[16];
        int32_t windows[7];
        SfSlWindow records[7];
        int32_t window_count;
    } SfSlSniper;
    typedef struct SfSlAim {
        uint32_t flags;
        uint8_t pad_04[68];
        int16_t material;
        int16_t pad_4a;
        SfSlVec hit_pos;
        uint8_t pad_5c[16];
        SfSlVec hit_normal;
        uint8_t pad_7c[16];
        SfSlHit last;
    } SfSlAim;
    extern uint8_t sfSlHasScope(uint8_t *gobj) __asm__("SniperModeHasScope");
    extern uint8_t gMultiPlayerFlag;
    extern SfSlHit *losBlocker;
    extern int32_t losWindowCount;
    extern int32_t losWindowArray[];
    extern SfSlHit *losWindowHits[];
    extern void sfSlTestPoint(uint8_t *gobj, SfSlVec *point) __asm__("LOSGetGobjLOSTestPoint");
    extern void sfSlGetPoint(uint8_t *gobj, uint8_t *camera, SfSlVec *out) __asm__("iSniperGetLOSPoint_800497A8");
    extern int32_t sfSlAngle(SfSlRequest *req) __asm__("_LOSPointAlongAngleDirectionYXZ");
    extern int32_t sfSlDir(SfSlRequest *req) __asm__("_LOSPointAlongDirection");
    extern void sfSlAim(uint8_t *gobj, SfSlVec *point, uint32_t target, uint8_t use_gobj, uint8_t kind, uint8_t request, int32_t data) __asm__("AnimateGobjRequestAim");
    extern void sfSlHits(uint8_t *gobj, int32_t weapon) __asm__("SniperCheckHits");
    extern int32_t sfSlShowing(int32_t id) __asm__("TextIsStringShowing");
    extern void sfSlRemove(int32_t id) __asm__("TextRemoveString");
#define SL_PLAYER(g) (*(uint8_t **)((g) + 32))
#define SL_PARAM(p, flag, src, dst) \
    if (*(int32_t *)((p) + (flag)) == 0) { \
        (dst).x = ((SfSlVec *)((p) + (src)))->x; \
    } else { \
        (dst) = *(SfSlVec *)((p) + (src)); \
    }
    uint8_t *pi = SL_PLAYER(gobj);
    SfSlAim *ai = *(SfSlAim **)(gobj + 20);
    uint8_t *cam = *(uint8_t **)(pi + 224);
    int32_t weapon = *(int32_t *)(pi + 516);
    int32_t hits = *(int32_t *)(pi + 204);
    int32_t text1 = *(int32_t *)(pi + 1360);
    int32_t text3 = *(int32_t *)(pi + 1368);
    SfSlSniper *sn = (SfSlSniper *)(pi + 512);
    SfSlVec dir;
    SfSlVec pos;
    SfSlVec a;
    SfSlVec b;
    SfSlRequest req;
    uint8_t nohit;
    SfSlHit *blocker;
    int32_t t;
    int32_t n;
    int32_t i;

    if (!sfSlHasScope(gobj)) {
        if (weapon == 7 || (weapon == 8 || weapon == 9)) {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, dir)
            sfSlTestPoint(gobj, &pos);
            if (weapon == 8) {
                a = *(SfSlVec *)(*(uint8_t **)(gobj + 12) + 128);
                dir.y = a.y;
                pos.y += 160;
            }
        } else {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, a)
            SL_PARAM(*(uint8_t **)(cam + 164), 2596, 2652, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            sfSlGetPoint(gobj, cam, &pos);
        }
        req.from = &pos;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.angles = &dir;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = sn->window_hit;
        req.window_info = sn->window_info;
        sfSlAngle(&req);
    } else {
        SfSlMatrix *m;

        sfSlGetPoint(gobj, cam, &a);
        m = ***(SfSlMatrix ****)(SL_PLAYER(gobj) + 224);
        b.x = m->m[0][2];
        b.y = m->m[1][2];
        b.z = m->m[2][2];
        b.y = -b.y;
        req.from = &a;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.dir = &b;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = (int32_t *)(pi + 612);
        req.window_info = pi + 616;
        sfSlDir(&req);
    }
    ai->flags = (ai->flags & ~0x20000) | ((nohit & 1) << 17);
    sfSlAim(gobj, &ai->hit_pos, 0, 0, 0, 0, 7);
    sfSlHits(gobj, hits);
    if (text1 != -1) {
        if (!sfSlShowing(text1)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
        } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
            sfSlRemove(text1);
            *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
        }
    }
    if (gMultiPlayerFlag) {
        t = *(int32_t *)(SL_PLAYER(gobj) + 1364);
        if (t != -1) {
            if (!sfSlShowing(t)) {
                *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
            } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
                sfSlRemove(t);
                *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
            }
        }
    }
    if (text3 != -1) {
        if (!sfSlShowing(text3)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
        } else if (sn->gobj_hit == -1 || !sn->bones_hit) {
            sfSlRemove(text3);
            *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
        }
    }
    ai->material = 25;
    if (losBlocker != 0) {
        blocker = losBlocker;
        ai->hit_pos = blocker->pos;
        ai->hit_normal = blocker->normal;
        if (SlIsObj(&ai->last) && SlId(blocker) != SlId(&ai->last)) {
            if (text1 != -1) {
                sfSlRemove(text1);
                *(int32_t *)(SL_PLAYER(gobj) + 1360) = -1;
            }
            if (gMultiPlayerFlag) {
                int32_t u = *(int32_t *)(SL_PLAYER(gobj) + 1364);
                if (u != -1) {
                    sfSlRemove(u);
                    *(int32_t *)(SL_PLAYER(gobj) + 1364) = -1;
                }
            }
            if (text3 != -1) {
                sfSlRemove(text3);
                *(int32_t *)(SL_PLAYER(gobj) + 1368) = -1;
            }
        }
        ai->last = *blocker;
        {
            int32_t mat = losBlocker->poly[1];

            ai->material = mat & 0x1F;
        }
    } else {
        nohit = 1;
    }
    n = losWindowCount;
    if ((uint32_t)n > 7)
        n = 7;
    for (i = 0; i < n; i++) {
        SfSlHit *h;
        SfSlWindow *r;

        r = &sn->records[i];
        h = losWindowHits[i];
        sn->windows[i] = losWindowArray[i];
        r->normal = h->normal;
        r->pos = h->pos;
        r->owner = h->owner;
    }
    sn->window_count = n;
#undef SL_PLAYER
#undef SL_PARAM
}

/* SniperUpdate: Sniper-mode update (SF3 twin sf_func_8004B438): runs the sniper LOS check (0x80049940), reads the two aim values at +1956 / +2004 of the view's aim record (when the record's +1948 mode word is set retail copies the whole 16-byte record into the 4-byte locals - an original stack overrun kept as in SF3), sets gobj info +920 to 0 when both are zero and the joystick state bit (0x1E00 >> state) is set, else 1, then requests CAS action 43 unless the current weapon (player +204 or game-object table +36 & 0x3F) is 0, 19-20, 22-23 or its gWeaponInfo byte +12 is 0, and always action 6. */
void SniperUpdate(uint8_t *gobj)
{
    typedef struct SfSniperQuad { int32_t a, b, c, d; } SfSniperQuad;
    extern uint8_t *sfSniperPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfSniperPlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t gWeaponInfo[][36];
    extern void sf_func_80049940(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int32_t active = *(int32_t *)(info + 516);
    uint8_t *view = *(uint8_t **)(info + 224);
    uint8_t *joy = *(uint8_t **)(info + 220);
    int32_t x;
    int32_t y;
    uint8_t *aim;
    int32_t weapon;
    int32_t skip;

    if (active != 0) {
    sf_func_80049940(gobj);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        x = *(int32_t *)(aim + 1956);
    else
        *(SfSniperQuad *)&x = *(SfSniperQuad *)(aim + 1956);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        y = *(int32_t *)(aim + 2004);
    else
        *(SfSniperQuad *)&y = *(SfSniperQuad *)(aim + 2004);
    if (x == 0 && y == 0 && ((0x1E00 >> *(int32_t *)(joy + 472)) & 1))
        (*(uint8_t **)(gobj + 32))[920] = 0;
    else
        (*(uint8_t **)(gobj + 32))[920] = 1;
    if (gobj == sfSniperPlayer1 || gobj == sfSniperPlayer2)
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    skip = 0;
    if (weapon == 0 || (uint32_t)(weapon - 19) < 2 || gWeaponInfo[weapon][12] == 0 || (uint32_t)(weapon - 22) < 2)
        skip = 1;
    if (!skip)
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    CASRequestAction(*(int16_t *)(gobj + 2), 6);
    } else
        info[920] = 1;
}

/* SniperShoot (SF2 0x8004A264, 2268 bytes; SYPHON.MAP name, called by iPlayerShoot in sniper mode): fires a sniper/scoped
 * shot. Requests the shot recoil (not for grenade/gas weapons), damages every window object the sniper ray crossed, handles
 * the grenade and tear gas launchers, explosions and gas clouds, then resolves the hit: a window record, a game object
 * (bone hit flags: head shot, friendly hit, armour, plain far damage; or a fuzzy-distance near/far damage for objects
 * without bones) with DamageGOBJ and the queued extra targets and multiplayer counters, or terrain (bullet hole); the
 * no-hit case draws a tracer. Weapon damage 1022 maps to -2 (incapacitate). Fresh C written from the US retail code.
 * FORCED MATCH (3 constructs, marked FORCED below and listed in forced_match): an empty asm in the 1022 arm of the damage
 * remap helper SsDmg (gcc 2.7.2 jump.c would otherwise if-convert 'if (d != 1022) r = d; else r = -2;' into
 * 'r = -2; if (d != 1022) r = d;'; with the else arm kept, jump2 cross-jumps the remap sites in retail's direction:
 * site 2 keeps its -2, its copy joins the final site's copy, and the bones-far and distance-near sites merge into site 2),
 * an a1 register hint on the bones-hit word, and a0-a2 argument hints with an empty asm use in the tracer call.
 * Natural-looking constructs a reviewer may judge: the remap test written '!=' (else arm -2). Without the SsDmg asm
 * (the earlier '==' remap form, other hints kept) the build is 3 words off at 0x8004A6E8 (cross-jump direction). */

/* SniperShoot: sniper shot resolution and damage */
typedef struct SfSsVec { int32_t x, y, z, pad; } SfSsVec; typedef struct SfSsHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSsVec normal; SfSsVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSsHit; static inline uint8_t SsIsObj(SfSsHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; } static inline int32_t SsId(SfSsHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; } static inline uint8_t SsFriendly(uint8_t *g) { extern uint8_t *gPlayerInfo; extern uint8_t *sfSsP2 __asm__("sf_gPlayer2Info"); extern uint8_t *gameObjectsInfo; int32_t r = 0; uint8_t *info; if (g == gPlayerInfo || g == sfSsP2) r = 1; else { info = (uint8_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo); if (info[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000)) r = 1; } return r; } /* FORCED: the empty asm after r = -2 keeps jump.c from if-converting the 1022 arm (it is not a single set) so every remap site keeps the else-arm layout that jump2 cross-jumps like retail. */ static inline int32_t SsDmg(int16_t d) { int32_t r; if (d != 1022) r = d; else { r = -2; __asm__ volatile (""); } return r; } static inline int16_t SsDmgL(int32_t d) { if (d == 1022) return -2; return d; }  void SniperShoot(uint8_t *gobj)
{
    typedef struct SfSsWindow { SfSsVec normal; SfSsVec pos; uint8_t *owner; } SfSsWindow;
    typedef struct SfSsSniper {
        uint8_t pad_00[12];
        int32_t bones_hit;
        int16_t extra[4];
        int16_t gobj_hit;
        int16_t box_hit;
        uint8_t pad_1c[96];
        uint8_t *windows[7];
        SfSsWindow records[7];
        uint32_t window_count;
    } SfSsSniper;
    typedef struct SfSsAim {
        uint32_t flags;
        uint8_t pad_04[68];
        int16_t material;
        int16_t pad_4a;
        SfSsVec hit_pos;
        uint8_t pad_5c[16];
        SfSsVec hit_normal;
        uint8_t pad_7c[16];
        SfSsHit last;
    } SfSsAim;
    typedef struct SfSsWeapon {
        int16_t pad_00;
        int16_t death_action;
        uint32_t accuracy : 6;
        uint32_t near_damage : 10;
        uint32_t far_damage : 10;
        uint32_t pad_bits : 6;
        uint8_t pad_08[28];
    } SfSsWeapon;
    extern SfSsWeapon npcWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern SfSsHit *losBlocker;
    extern uint32_t sniperMultiplayerMode;
    extern int32_t playerWeaponActionPending;
    extern uint8_t *gLevData2;
    /* FORCED: duplicate_extern_alias - the sfSs* __asm__ alias names stand in for externs that recovered.h types differently. */ extern void (*sfSsHitCallback)(int16_t id) __asm__("D_8011F610");
    extern uint8_t **sfSsGobjs __asm__("gGobjArray");
    extern void sfSsRecoil(uint8_t *gobj, int32_t mode) __asm__("AnimateGobjRequestShotRecoil");
    extern void sfSsDamage(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfSsGrenade(int16_t id, SfSsVec *at) __asm__("ParticleGrenadeLauncher");
    extern void sfSsTearGas(int16_t id, SfSsVec *at) __asm__("ParticleTearGasLauncher");
    extern void sfSsExplode(int16_t id, SfSsVec *at, uint8_t mode) __asm__("DamageExplosion");
    extern void sfSsGas(int16_t id, SfSsVec *at, uint8_t mode, int32_t weapon) __asm__("DamageGasCloud");
    extern void sfSsHitWall(int32_t id, SfSsVec *at, SfSsVec *normal, int32_t color) __asm__("ParticleHitWall");
    extern void sfSsSound(int32_t kind, void *move, int32_t range, int32_t extra) __asm__("NPCSound");
    extern void sfSsSighting(uint8_t *npc) __asm__("NPCRecordPlayerSighting");
    extern void sfSsDistance(SfSsVec *a, SfSsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfSsTerrain(int16_t id, SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int16_t fx) __asm__("DamageTerrainWithBulletHole");
    extern void sfSsTracer(uint8_t *gobj, SfSsVec *at, int32_t mode) __asm__("ParticleTracer");
#define SS_DMG(d) SsDmg(d)
    int32_t dmg = 0;
    int32_t win = -1;
    uint8_t *pi = *(uint8_t **)(gobj + 32);
    int32_t flag = 1;
    int32_t weapon = *(int32_t *)(pi + 204);
    SfSsAim *ai = *(SfSsAim **)(gobj + 20);
    SfSsVec from = **(SfSsVec **)(gobj + 12);
    SfSsSniper *sn = (SfSsSniper *)(pi + 512);
    SfSsVec at;
    int32_t dist;
    uint8_t *rt;
    uint8_t head;
    uint32_t i;

    if (!(weapon == 22 || weapon == 23 || weapon == 19 || weapon == 20))
        sfSsRecoil(gobj, 0);
    else
        flag = 0;
    if (sn->window_count != 0) {
        for (i = 0; i < sn->window_count; i++) {
            uint8_t *w = sn->windows[i];

            if (w[38] == 15)
                win = i;
            else
                sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(w + 2), SsDmgL(npcWeaponInfo[weapon].near_damage), 2194);
        }
    }
    if (weapon == 21) {
        sfSsGrenade(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (weapon == 28) {
        sfSsTearGas(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (!(ai->flags & 0x20000)) {
        if (weapon == 22) {
            sfSsExplode(*(int16_t *)(gobj + 2), &ai->hit_pos, 1);
            return;
        }
        if (weapon == 23) {
            sfSsGas(*(int16_t *)(gobj + 2), &ai->hit_pos, 1, 23);
            return;
        }
        if (win >= 0) {
            SfSsWindow *rec;

            ai->last.kind = 1;
            rec = &sn->records[win];
            ai->last.owner = rec->owner;
            ai->last.normal = rec->normal;
            ai->last.pos = rec->pos;
            losBlocker = &ai->last;
            ai->hit_normal = rec->normal;
            ai->hit_pos = rec->pos;
        }
        if (SsIsObj(&ai->last)) {
            int32_t action;
            SfSsSniper *s2;
            int32_t k;

            head = 0;
            rt = sfSsGobjs[SsId(&ai->last)];
            if ((uint32_t)(rt[38] - 1) < 2) {
                register int32_t bh __asm__("a1") = sn->bones_hit; /* FORCED: a1 register hint */ if (bh) {
                    if (*(int16_t *)(*(uint8_t **)(rt + 24) + 8) != 32767) {
                        if (sfSsHitCallback)
                            sfSsHitCallback(*(int16_t *)(rt + 2));
                        if (weapon == 17 && !(sn->bones_hit & 1) && !((sn->bones_hit & 0x6000) && SsFriendly(rt))) {
                            dmg = -2;
                        } else if (sn->bones_hit & 1) {
                            if (gMultiPlayerFlag && !(sniperMultiplayerMode & 1)) {
                                dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                            } else {
                                dmg = 32767;
                                head = 1;
                            }
                        } else if (sn->bones_hit & 0x6000) {
                            dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                            if (SsFriendly(rt))
                                dmg = -dmg;
                            else if ((uint32_t)(weapon - 14) < 2)
                                dmg = 32767;
                        } else if (sn->bones_hit & 0x8000) {
                            dmg = 0;
                            sfSsHitWall(-1, &ai->hit_pos, &ai->hit_normal, 0xC0FFFF);
                        } else {
                            dmg = SS_DMG(npcWeaponInfo[weapon].far_damage);
                        }
                    } else {
                        dmg = -SS_DMG(npcWeaponInfo[weapon].near_damage);
                    }
                } else if (sn->box_hit >= 0) {
                    uint8_t *g = sfSsGobjs[sn->box_hit];

                    sfSsSound(1, *(void **)(g + 12), 480, -1);
                    sfSsSighting(g);
                }
            } else {
                int32_t *f = (int32_t *)*(uint8_t **)(*(uint8_t **)(rt + 8) + 12);

                at.x = f[5];
                at.y = f[6];
                at.z = f[7];
                at.y = -at.y;
                sfSsDistance(&from, &at, &dist);
                if (dist < 961)
                    dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                else
                    dmg = SS_DMG(npcWeaponInfo[weapon].far_damage);
            }
            if (dmg == 0)
                return;
            action = head ? 89 : npcWeaponInfo[weapon].death_action;
            s2 = (SfSsSniper *)(*(uint8_t **)(gobj + 32) + 512);
            if (gMultiPlayerFlag) {
                (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1324))[9]++;
                if (action == 89 && *(int16_t *)(*(uint8_t **)(rt + 24) + 14) != action)
                    (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1324))[7]++;
            }
            sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(rt + 2), dmg, action);
            for (k = 0; k < 4; k++) {
                if (s2->extra[k] >= 0) {
                    sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), s2->extra[k], 32767, action);
                    s2->extra[k] = -1;
                }
            }
            if (gobj[38] != 2)
                return;
            playerWeaponActionPending = playerWeaponActionPending < 0 ? 1 : playerWeaponActionPending + 1;
            return;
        }
        if (!flag)
            return;
        {
        SfSsVec dir;
        dir.x = from.x - ai->hit_pos.x;
        dir.y = from.y - ai->hit_pos.y;
        dir.z = from.z - ai->hit_pos.z;
        if (ai->material == 0)
            ai->material = gLevData2[19];
        sfSsTerrain(*(int16_t *)(gobj + 2), &ai->hit_pos, &ai->hit_normal, &dir, ai->material);
        }
    } else {
        /* FORCED: argument register hints and an empty asm use keep the tracer arguments ahead of the material store */ register uint8_t *tg __asm__("a0") = gobj; register SfSsVec *tp __asm__("a1") = &ai->hit_pos; register int32_t tz __asm__("a2") = 0; __asm__ volatile ("" : : "r"(tg), "r"(tp), "r"(tz)); ai->material = 25;
        sfSsTracer(tg, tp, tz);
    }
    playerWeaponActionPending = playerWeaponActionPending > 0 ? -1 : playerWeaponActionPending - 1;
#undef SS_DMG
}

uint32_t SniperModeHasCursor(const SfSniperOwner *owner)
{
    const SfSniperModeState *state = (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    uint32_t mode = state->mode_204;
    return mode == 7 || mode == 1;
}

uint32_t SniperModeHasZoomScope(const SfSniperOwner *owner)
{
    const SfSniperModeState *state =
        (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    return state->mode_204 - 2 < 2;
}

uint32_t SniperModeHasScope(const SfSniperOwner *owner)
{
    const SfSniperModeState *state = (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    uint32_t mode = state->mode_204;
    return mode == 2 || mode == 3 || mode == 6;
}

/* Authored name; no SYPHON.MAP entry (the prototype has SniperModeHasScope
 * directly before iTargetProbDistance). True unless the owner's mode word at
 * +0x204 of its info block is 2 or 3. */
int32_t sf_sniper_mode_outside_2_3_8004ABC4(uint8_t *owner)
{
    return (uint32_t)(*(int32_t *)(*(uint8_t **)(owner + 0x20) + 0x204) - 2) >= 2U;
}
