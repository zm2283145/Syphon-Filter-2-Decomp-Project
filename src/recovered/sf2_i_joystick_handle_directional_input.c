#include "sf/recovered.h"

/* Map controller input into six directional slots before updating movement state. */
void iJoystickHandleDirectionalInput(uint8_t *object, const uint8_t *input)
{
    typedef struct {
        int32_t x, y, z, pad;
    } AxisVector;
    typedef struct {
        AxisVector value, normal;
        int32_t length, xSource, zSource;
        uint8_t rest[16];
    } MappedAxis;
    typedef struct {
        uint32_t firstMask, secondMask;
        int32_t x, unused, z;
        uint8_t rest[8];
    } InputAxes;
    typedef struct {
        uint8_t unused0[24];
        uint32_t flags;
        int32_t directionalBit;
        uint8_t unused1[64];
        uint8_t *axisState;
        MappedAxis axes[6];
        uint8_t unused2[20];
        int32_t previousAngle, angle;
    } Controller;
    extern void joyUpdateStrafeDir(uint8_t *, const uint8_t *);
    extern void joyMapInput(Controller *, const int32_t *, int32_t, int32_t *);
    extern void joyUpdateDeactivation(Controller *);
    extern void joySetStrafe(uint8_t *, int32_t, int32_t);
    extern void joyModifyDestination(uint8_t *);
    extern void joyVectorLength(AxisVector *, int32_t *);
    extern void joyModifyTurn(Controller *);
    extern void joyUpdateStrafeState(uint8_t *);
    extern void joyUpdateRetreat(uint8_t *);
    extern void joyUpdate51B04(uint8_t *);
    extern void joyUpdate523F4(uint8_t *);
    extern void iJoystickUpdateMovementDirection(uint8_t *);
    extern void joyUpdateFlight(uint8_t *);
    extern void joyLongJump(uint8_t *);
    extern void joyWallCollision(uint8_t *);
    extern void joyMoveCAS(int32_t, int32_t);
    register uint8_t *gobj __asm__("$18") = object;
    register const uint8_t *argPad __asm__("$5") = input;
    register const uint8_t *pad __asm__("$19");
    register uint8_t *movement __asm__("$3");
    register Controller *controller __asm__("$17");
    register uint8_t *angles __asm__("$3");
    register int32_t oldAngle __asm__("$2");
    register int32_t bit __asm__("$7");
    register uint8_t *state __asm__("$16");
    register const uint8_t *buttons __asm__("$8");
    register MappedAxis *axes __asm__("$20");
    register MappedAxis *axis __asm__("$3");
    register int32_t bank __asm__("$12");
    register const InputAxes *mapped __asm__("$7");
    register MappedAxis *current __asm__("$16");
    register MappedAxis *end __asm__("$19");
    register int32_t i __asm__("$9");
    register uint32_t alignedMask __asm__("$15");
    register uint32_t bitOne __asm__("$14");

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND_AFTER(v, prior) __asm__ ("" : "=r"(v) : "0"(v), "r"(prior))
#define WORD_AT(ptr, offset) (*(int32_t *)((ptr) + (offset)))
#define BIT_OFFSET(ptr) ((uint32_t)(ptr) & 3)
    BIND(gobj);
    movement = *(uint8_t *volatile *)(gobj + 32);
    __asm__ ("move %0,%1" : "=r"(pad) : "r"(argPad), "r"(movement));
    BIND(movement);
    controller = *(Controller **)(movement + 220);
    angles = *(uint8_t **)(movement + 224);
    BIND(angles);
    bit = *(volatile int32_t *)&controller->directionalBit;
    oldAngle = *(volatile int32_t *)&controller->angle;
    state = *(uint8_t *volatile *)&controller->axisState;
    __asm__ ("addiu %0,%1,4" : "=r"(buttons) : "r"(pad), "r"(oldAngle), "r"(state));
    BIND_AFTER(buttons, state);
    controller->previousAngle = oldAngle;
    controller->angle = WORD_AT(angles, 308);
    {
        register uint32_t misalignment __asm__("$2") = BIT_OFFSET(buttons);
        axes = controller->axes;
        if (misalignment) {
            bit += misalignment * 8;
            buttons = (const uint8_t *)((uint32_t)buttons & ~3u);
        }
    }
    BIND(axes);
    {
        register uint8_t *argObject __asm__("$4") = gobj;
        register const uint8_t *argInput __asm__("$5") = pad;
        register int32_t clearFlag __asm__("$2") = ~16;
        register uint32_t flags __asm__("$6") = *(volatile uint32_t *)&controller->flags;
        register int32_t set __asm__("$2");
        register uint32_t one __asm__("$3");
        register uint32_t *field __asm__("$2");
        register int32_t wordIndex __asm__("$2");
        BIND(argObject);
        BIND(argInput);
        BIND(clearFlag);
        BIND(flags);
        __asm__ ("li %0,1" : "=r"(one) : "r"(flags), "r"(clearFlag));
        flags &= clearFlag;
        BIND(flags);
        wordIndex = bit >> 5;
        bit &= 31;
        BIND(wordIndex);
        BIND(bit);
        field = (uint32_t *)(((uint32_t)wordIndex * 4) + (uint32_t)buttons);
        BIND(field);
        set = (*field & (one << bit)) != 0;
        BIND(set);
        controller->flags = flags | (set << 4);
        joyUpdateStrafeDir(argObject, argInput);
    }
    bank = 0;
    BIND(bank);
    {
        register int32_t unassigned __asm__("$4") = -1;
        BIND(unassigned);
        axis = axes;
        BIND(axis);
        do {
            axis->value.x = 0;
            axis->value.y = 0;
            axis->value.z = 0;
            axis->zSource = unassigned;
            axis->xSource = unassigned;
            __asm__ ("" : : : "memory");
            ++bank;
            BIND(bank);
            ++axis;
        } while (bank < 6);
    }
    joyMapInput(controller, (const int32_t *)(pad + 12), 0, (int32_t *)(state + 36));
    {
        int32_t mode = ((uint8_t *)controller)[26];
        if (mode == 1)
            WORD_AT(state, 92) = 4096;
        else if (mode == 2)
            WORD_AT(state, 92) = -4096;
        else
            WORD_AT(state, 92) = 0;
    }
    *(volatile int32_t *)(state + 96) = 0;
    *(volatile int32_t *)(state + 100) = 0;
    {
        register int32_t kind __asm__("$2");
        __asm__ ("" : : : "memory");
        kind = pad[2];
        BIND(kind);
        if (kind) {
            joyMapInput(controller, (const int32_t *)(pad + 28), 1, (int32_t *)(state + 8));
            joyMapInput(controller, (const int32_t *)(pad + 44), 1, (int32_t *)(state + 64));
        } else {
            register int32_t cleared __asm__("$0");
            __asm__ ("" : "=r"(cleared));
            WORD_AT(state, 8) = cleared;
            WORD_AT(state, 12) = cleared;
            WORD_AT(state, 16) = cleared;
            WORD_AT(state, 64) = cleared;
            WORD_AT(state, 68) = cleared;
            WORD_AT(state, 72) = cleared;
        }
    }
    joyUpdateDeactivation(controller);
    {
        register uint8_t *argObject __asm__("$4");
        register int32_t strafe __asm__("$5");
        if (((uint8_t *)controller)[26] || WORD_AT(state, 64) ||
            WORD_AT(state, 68) || WORD_AT(state, 72)) {
            argObject = gobj;
            BIND(argObject);
            strafe = 1;
            goto set_strafe;
        }
        strafe = 0;
        BIND(strafe);
        argObject = gobj;
set_strafe:
        joySetStrafe(argObject, strafe, 0);
    }
    joyModifyDestination(gobj);
    bank = 0;
    BIND(bank);
    alignedMask = ~3u;
    bitOne = 1;
    BIND(alignedMask);
    BIND(bitOne);
    __asm__ ("move %0,%1" : "=r"(mapped) : "r"(state), "r"(alignedMask), "r"(bitOne));
    do {
        register const InputAxes *values __asm__("$8");
        register const uint8_t *secondMask __asm__("$13");
        register MappedAxis *slot __asm__("$10");
        i = 0;
        values = mapped;
        secondMask = (const uint8_t *)&mapped->secondMask;
        slot = axes;
        BIND(i);
        BIND(values);
        BIND(secondMask);
        BIND(slot);
        do {
            register const uint8_t *zMask __asm__("$6");
            register uint32_t xAllowed __asm__("$11");
            register uint32_t zAllowed __asm__("$3");
            register uint8_t coupled __asm__("$4");
            register int32_t isCoupled __asm__("$2");
            {
                register const uint8_t *xMask __asm__("$4") = (const uint8_t *)&values->firstMask;
                register int32_t xBit __asm__("$3");
                register uint32_t *field __asm__("$2");
                register uint32_t mask __asm__("$3");
                register uint32_t bits __asm__("$2");
                register uint32_t misalignment __asm__("$2");
                BIND(xMask);
                misalignment = BIT_OFFSET(values);
                xBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    BIND(misalignment);
                    xBit = i + misalignment;
                    xMask = (const uint8_t *)((uint32_t)values & alignedMask);
                }
                BIND(xMask);
                __asm__ ("move %0,%1" : "=r"(zMask) : "r"(secondMask), "r"(xMask));
                {
                    register int32_t wordIndex __asm__("$2") = xBit >> 5;
                    BIND(wordIndex);
                    xBit &= 31;
                    BIND_AFTER(wordIndex, xBit);
                    field = (uint32_t *)((uint32_t)wordIndex * 4 + (uint32_t)xMask);
                }
                BIND(field);
                bits = *field;
                mask = bitOne << xBit;
                __asm__ ("" : "=r"(bits), "=r"(mask) : "0"(bits), "1"(mask));
                xAllowed = bits & mask;
                BIND(xAllowed);
            }
            {
                register int32_t zBit __asm__("$5");
                register uint32_t *field __asm__("$2");
                register uint32_t mask __asm__("$3");
                register uint32_t bits __asm__("$2");
                register uint32_t misalignment __asm__("$2");
                misalignment = BIT_OFFSET(zMask);
                zBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    BIND(misalignment);
                    zBit = i + misalignment;
                    zMask = (const uint8_t *)((uint32_t)zMask & alignedMask);
                }
                BIND(zMask);
                coupled = 0;
                BIND_AFTER(coupled, zMask);
                {
                    register int32_t wordIndex __asm__("$2") = zBit >> 5;
                    BIND(wordIndex);
                    mask = zBit & 31;
                    BIND_AFTER(wordIndex, mask);
                    field = (uint32_t *)((uint32_t)wordIndex * 4 + (uint32_t)zMask);
                }
                BIND(field);
                bits = *field;
                mask = bitOne << mask;
                __asm__ ("" : "=r"(bits), "=r"(mask) : "0"(bits), "1"(mask));
                zAllowed = bits & mask;
            }
            if (xAllowed && zAllowed && (values->x || values->z))
                coupled = 1;
            isCoupled = coupled;
            if (isCoupled)
                goto copy_x;
            BIND(coupled);
            if (!xAllowed) {
                isCoupled = coupled;
                goto select_z;
            }
            {
                register int32_t xValue __asm__("$2") = values->x;
                BIND(xValue);
                BIND(coupled);
                if (!xValue) {
                    isCoupled = coupled;
                    goto select_z;
                }
            }
copy_x:
            {
                register int32_t xValue __asm__("$2") = values->x;
                slot->xSource = bank;
                slot->value.x = xValue;
            }
            BIND(coupled);
            isCoupled = coupled;
select_z:
            BIND(isCoupled);
            if (isCoupled || (zAllowed && values->z)) {
                slot->zSource = bank;
                slot->value.z = values->z;
            }
            ++i;
            BIND(i);
            ++slot;
        } while (i < 6);
        ++bank;
        BIND(bank);
        ++mapped;
    } while (bank < 4);
    current = axes;
    BIND(current);
    end = current + 6;
    BIND(end);
    do {
        joyVectorLength(&current->value, &current->length);
        if (current->length)
            GTEMath_VectorNormal((const uint32_t *)&current->value, (uint32_t *)&current->normal);
        else {
            current->normal.x = 0;
            current->normal.y = 0;
            current->normal.z = 0;
        }
        if (current->length > 4096)
            current->value = current->normal;
        ++current;
        BIND(current);
    } while ((int32_t)current < (int32_t)end);
    joyModifyTurn(controller);
    joyUpdateStrafeState(gobj);
    iJoystickUpdateLookState(gobj);
    joyUpdateRetreat(gobj);
    joyUpdate51B04(gobj);
    joyUpdate523F4(gobj);
    iJoystickUpdateMovementDirection(gobj);
    joyUpdateFlight(gobj);
    joyLongJump(gobj);
    joyWallCollision(gobj);
    joyMoveCAS(*(int16_t *)(gobj + 2), 5);
#undef BIT_OFFSET
#undef WORD_AT
#undef BIND_AFTER
#undef BIND
}
