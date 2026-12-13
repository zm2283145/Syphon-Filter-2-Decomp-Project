#include "sf/recovered.h"

void playerWeaponActionUpdate(uint8_t *player, uint32_t action)
{
    typedef struct {
        int32_t position[4];
    } Position;
    typedef struct {
        uint8_t pad[74];
        int16_t type;
    } ObjectInfo;
    extern uint8_t **actors __asm__("gGobjArray");
    extern uint8_t *firstActor __asm__("sf2_joystick_actor_0");
    extern uint8_t *secondActor __asm__("sf2_joystick_actor_1");
    extern ObjectInfo *objects __asm__("gameObjectsInfo");
    extern int npcGetActive(int, int);
    extern int TargetViewConeCheck(int, int32_t *, int32_t *, int, int, int32_t *);
    extern void CASRequestAction(int, int);
    struct {
        Position origin, target;
        volatile int32_t axis[4];
        int32_t distance, pad4c;
        volatile int32_t targetAxis[4];
        volatile uint32_t action;
        int32_t pad64;
        int32_t selected;
        int32_t pad6c;
    } scratch;
    register uint8_t *gobj __asm__("$19") = player;
    register int32_t candidate __asm__("$17");
    register int32_t closest __asm__("$20");
    register int32_t unset __asm__("$21");
    register int32_t finishAction __asm__("$22");
    register uint8_t *other __asm__("$16");
    register int32_t offset __asm__("$18");
    register int32_t *targetPos __asm__("$23");
    register int32_t temp __asm__("$8");
    register int32_t absent __asm__("$2");
    register int32_t noCandidate __asm__("$3");
    uint8_t *state;

#define READ_PTR(base, off) (*(uint8_t **)((base) + (off)))
#define READ_S16(base, off) (*(int16_t *)((base) + (off)))
#define READ_I32(base, off) (*(int32_t *)((base) + (off)))
#define RESULT_ONE(result) ({ \
        register int32_t expected __asm__("$8") = 1; \
        __asm__ ("" : "=r"(expected) : "0"(expected)); \
        (result) == expected; \
    })
    temp = -1;
    __asm__ ("" : "=r"(temp), "=r"(gobj) : "0"(temp), "1"(gobj));
    closest = -1;
    __asm__ ("" : "=r"(closest) : "0"(closest) : "$31");
    scratch.action = action;
    *(volatile int32_t *)&scratch.selected = temp;
    {
        register uint8_t *weapon __asm__("$2") = READ_PTR(gobj, 32);
        __asm__ ("" : "=r"(weapon) : "0"(weapon));
        state = weapon + 4;
    }
    if (gMultiPlayerFlag) {
        uint8_t *peer = firstActor;
        if (gobj == peer) {
            register uint8_t *second __asm__("$2") = secondActor;
            __asm__ ("" : "=r"(second) : "0"(second));
            candidate = READ_S16(second, 2);
            __asm__ ("" : "=r"(candidate) : "0"(candidate));
            absent = -1;
        } else {
            candidate = READ_S16(peer, 2);
            __asm__ ("" : "=r"(candidate) : "0"(candidate));
            absent = -1;
        }
    } else {
        candidate = npcGetActive(0, 5);
        absent = -1;
    }
    __asm__ ("" : "=r"(absent) : "0"(absent));
    *(volatile int32_t *)(state + 16) = absent;
    temp = scratch.action;
    __asm__ ("" : "=r"(temp) : "0"(temp));
    finishAction = temp == 19 ? 119 : 117;
    scratch.origin = **(const Position **)(gobj + 12);
    if (candidate < 0) {
        noCandidate = -1;
        goto compare;
    }
    targetPos = scratch.target.position;
    do {
        register int32_t *from __asm__("$4");
        register int32_t range __asm__("$16");
        register uintptr_t otherSlot __asm__("$2");
        unset = READ_I32(state, 16);
        __asm__ ("" : "=r"(unset) : "0"(unset));
        if (unset != -1)
            break;
        offset = candidate * sizeof(uint8_t *);
        __asm__ ("" : "=r"(offset) : "0"(offset));
        otherSlot = offset + (uintptr_t)actors;
        __asm__ ("" : "=r"(otherSlot) : "0"(otherSlot));
        other = *(uint8_t **)otherSlot;
        if (other) {
            if (READ_S16(READ_PTR(other, 24), 8) <= 0)
                goto next_candidate;
            {
                register const uint8_t *matrix __asm__("$3") = READ_PTR(READ_PTR(gobj, 8), 12);
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t *to __asm__("$5");
                from = scratch.origin.position;
                __asm__ ("" : "=r"(from), "=r"(matrix) : "0"(from), "1"(matrix));
                scratch.axis[0] = READ_S16(matrix, 4);
                y = READ_S16(matrix, 10);
                __asm__ ("" : "=r"(y) : "0"(y) : "$5");
                to = targetPos;
                __asm__ ("" : "=r"(to), "=r"(y) : "0"(to), "1"(y));
                scratch.axis[1] = y;
                z = READ_S16(matrix, 16);
                __asm__ ("" : "=r"(z) : "0"(z));
                scratch.axis[1] = -y;
                scratch.axis[2] = z;
                scratch.target = **(const Position **)(other + 12);
                EGSGeometry_GetFuzzyDistancePoint2Point(from, to, &scratch.distance);
            }
            temp = scratch.action;
            __asm__ ("" : "=r"(temp) : "0"(temp));
            if (temp == 19) {
                /* Each object info entry spans 19 words. */
                register uintptr_t index __asm__("$2") = offset + candidate;
                register uintptr_t base __asm__("$3");
                __asm__ ("" : "=r"(index) : "0"(index));
                index = index * 4 - candidate;
                base = (uintptr_t)objects;
                __asm__ ("" : "=r"(index), "=r"(base) : "0"(index), "1"(base));
                index = index * 4 + base;
                __asm__ ("" : "=r"(index) : "0"(index));
                if (((const ObjectInfo *)index)->type != 32) {
                    int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position,
                                                    (int32_t *)scratch.axis, 288, 967, targetPos);
                    if (RESULT_ONE(check)) {
                        finishAction = 119;
                        if (closest == unset || scratch.distance < closest) {
                            closest = scratch.distance;
                            scratch.selected = candidate;
                        }
                        goto next_candidate;
                    }
                    temp = scratch.action;
                    __asm__ ("" : "=r"(temp) : "0"(temp));
                }
            }
            if (temp != 20)
                goto next_candidate;
            {
                register int32_t oppositeYaw __asm__("$5");
                register const uint8_t *anim __asm__("$2") = READ_PTR(other, 8);
                register const uint8_t *matrix __asm__("$3");
                register uint8_t *view __asm__("$4");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t axisZ __asm__("$4");
                register int32_t axisX __asm__("$5");
                __asm__ ("" : "=r"(anim) : "0"(anim));
                axisZ = scratch.axis[2];
                matrix = READ_PTR(anim, 12);
                axisX = scratch.axis[0];
                __asm__ ("" : "=r"(axisZ), "=r"(matrix), "=r"(axisX)
                            : "0"(axisZ), "1"(matrix), "2"(axisX));
                scratch.targetAxis[0] = READ_S16(matrix, 4);
                y = READ_S16(matrix, 10);
                scratch.targetAxis[1] = y;
                z = READ_S16(matrix, 16);
                __asm__ ("" : "=r"(z) : "0"(z));
                scratch.targetAxis[1] = -y;
                *(int32_t *)&scratch.targetAxis[2] = z;
                offset = ratan2(axisZ, axisX);
                oppositeYaw = ratan2(scratch.targetAxis[2], scratch.targetAxis[0]);
                if (gMultiPlayerFlag)
                    goto alternate;
                view = READ_PTR(gobj, 32);
                __asm__ ("" : "=r"(view) : "0"(view));
                if (!(READ_S16(READ_PTR(READ_PTR(view, 224), 0), 6) & 16) &&
                    READ_PTR(other, 16)[12] != 15 && !READ_I32(view, 516) &&
                    RESULT_ONE(READ_PTR(gobj, 16)[12])) {
                    int32_t difference = offset - oppositeYaw;
                    if (difference < 0)
                        difference = -difference;
                    if (difference < 750) {
                        int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position,
                                                        (int32_t *)scratch.axis, 224, 1536, targetPos);
                        temp = 1;
                        __asm__ ("" : "=r"(temp) : "0"(temp));
                        finishAction = 117;
                        if (check == temp) {
                            finishAction = 131;
                            READ_I32(state, 16) = candidate;
                        }
                        goto next_candidate;
                    }
                }
            }
alternate:
            range = gMultiPlayerFlag ? 160 : 224;
            {
                int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position, (int32_t *)scratch.axis,
                                                range, 739, targetPos);
                if (RESULT_ONE(check)) {
                    finishAction = 117;
                    if (closest == -1 || range < closest) {
                        closest = range;
                        scratch.selected = candidate;
                    }
                }
            }
        }
next_candidate:
        candidate = npcGetActive(-1, 5);
    } while (candidate >= 0);
    noCandidate = -1;
compare:
    __asm__ ("" : "=r"(noCandidate) : "0"(noCandidate));
    if (closest != noCandidate && *(volatile int32_t *)(state + 16) == noCandidate) {
        temp = *(volatile int32_t *)&scratch.selected;
        __asm__ ("" : "=r"(temp) : "0"(temp));
        READ_I32(state, 16) = temp;
    }
    if (READ_I32(state, 16) >= 0)
        READ_I32(state, 48) &= ~0x10000;
    CASRequestAction(READ_S16(gobj, 2), 6);
    CASRequestAction(READ_S16(gobj, 2), finishAction);
#undef READ_I32
#undef READ_S16
#undef READ_PTR
#undef RESULT_ONE
}
