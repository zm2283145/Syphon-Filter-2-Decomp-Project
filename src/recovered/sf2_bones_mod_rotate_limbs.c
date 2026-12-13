#include "sf/recovered.h"

void iBonesModRotateLegsAndArms(uint8_t *input_actor)
{
    typedef struct SkeletonFlags {
        unsigned char rotate_arms : 1;
        unsigned char type_five : 1;
        unsigned char type_two : 1;
        unsigned char type_one : 1;
        unsigned char type_three : 1;
        unsigned char type_zero : 1;
        unsigned char type_four : 1;
        unsigned char movement_one : 1;
        unsigned char moving_left : 1;
        unsigned char moving_right : 1;
        unsigned char moving_forward : 1;
        unsigned char no_legs : 1;
        unsigned char no_arms : 1;
        unsigned char left_override : 1;
        unsigned char right_override : 1;
        unsigned char forward_override : 1;
        unsigned char arms_max : 1;
        unsigned char limbs_override : 1;
        unsigned char limbs_forward : 1;
        unsigned char special_arms : 1;
        unsigned char arms_direction : 1;
        unsigned char movement_two : 1;
        unsigned char movement_side : 1;
    } SkeletonFlags;
    extern int32_t iBonesModGetSkeletonType(uint8_t *);
    extern void iBonesModRotateLeg(uint8_t *, int32_t, const int32_t *, int32_t,
                                  int32_t, int32_t, int32_t, const uint8_t *);
    extern void iBonesModRotateArm(uint8_t *, int32_t, const int32_t *, int32_t,
                                  int32_t, const uint8_t *);
    extern int32_t mBonesModLegRotateAmount[6][7];
    extern int32_t mBonesModLegTwistAmount[6];
    extern int16_t mBonesModArmRotateAmount[6];
    extern uint8_t *bonesActorOne;
    extern uint8_t *bonesActorTwo;
    extern uint8_t *bonesObjectInfo;
    extern uint32_t bonesWeaponTable[][9];
    register uint8_t *actor __asm__("$20") = input_actor;
    register uint8_t *skeleton __asm__("$23");
    register int32_t type __asm__("$21");
    register int32_t *axis_arg __asm__("$22");
    register int32_t left __asm__("$19");
    register int32_t right __asm__("$17");
    register int32_t tilt __asm__("$18");
    register SkeletonFlags *flags_arg __asm__("$16");
    register uint32_t bit_one __asm__("$7");
    register uint8_t first_flags __asm__("$8");
    register uint8_t second_flags __asm__("$6");
    register unsigned initial_left __asm__("$6");
    register unsigned previous_byte __asm__("$2");
    int32_t axis[4];
    SkeletonFlags flags;
    int16_t *basis;
    unsigned state, index;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define MOVEMENT (*(uint8_t *volatile *)(actor + 16))
#define BIT_SET(p, n, one, base_reg, bit_reg, mask_reg, word_reg, first) __extension__ ({ \
    register uintptr_t base __asm__(base_reg) = (uintptr_t)(p);              \
    register int32_t bit __asm__(bit_reg);                                    \
    register int32_t quotient __asm__("$2");                                 \
    register unsigned misalignment __asm__("$2");                           \
    register uint32_t mask __asm__(mask_reg);                                 \
    register uint32_t word __asm__(word_reg);                                 \
    KEEP(base);                                                             \
    misalignment = base & 3;                                                \
    KEEP(misalignment);                                                     \
    bit = (n);                                                              \
    if (misalignment) {                                                     \
        register unsigned offset __asm__("$2") = misalignment << 3;         \
        __asm__("addiu %0,%1,%2" : "=r"(bit) : "r"(offset), "i"(n));        \
        base &= ~(uintptr_t)3;                                               \
    }                                                                       \
    if ((n) == 19)                                                           \
        __asm__("move %0,$0" : "=r"(initial_left) : "r"(bit), "r"(base));     \
    quotient = bit >> 5;                                                     \
    if (__builtin_constant_p(one)) {                                        \
        __asm__("andi %0,%0,31\n\taddiu %1,$0,1" : "=r"(bit), "=r"(mask)    \
                : "0"(bit), "r"(quotient));                                 \
    } else                                                                  \
        bit &= 31;                                                          \
    __asm__("" : "=r"(quotient), "=r"(bit) : "0"(quotient), "1"(bit));         \
    quotient <<= 2;                                                         \
    quotient += base;                                                       \
    KEEP(quotient);                                                         \
    if (first) {                                                             \
        mask = (__builtin_constant_p(one) ? mask : (one)) << bit;             \
        KEEP(mask);                                                         \
        __asm__("lw %0,%2\n\tlbu %1,%3" : "=r"(word), "=r"(previous_byte)  \
                : "m"(*(const uint32_t *)(uintptr_t)quotient),              \
                  "m"(((uint8_t *)&flags)[1]));                             \
    } else {                                                                \
        word = *(const uint32_t *)(uintptr_t)quotient;                       \
        KEEP(word);                                                         \
        mask = (__builtin_constant_p(one) ? mask : (one)) << bit;             \
    }                                                                       \
    if (first) {                                                            \
        word &= mask;                                                       \
        KEEP(word);                                                         \
        mask = -1;                                                          \
    }                                                                       \
    (word & mask) != 0;                                                      \
})
    KEEP(actor);
    {
        register uint8_t *type_arg __asm__("$4") = input_actor;
        KEEP(type_arg);
        skeleton = *(uint8_t **)(actor + 8);
        KEEP(skeleton);
        type = iBonesModGetSkeletonType(type_arg);
    }
    KEEP(type);
    flags.rotate_arms = type != 4;
    flags.type_five = type == 5;
    flags.type_two = type == 2;
    flags.type_one = type == 1;
    flags.type_three = type == 3;
    flags.type_zero = type == 0;
    flags.type_four = type == 4;
    {
        register unsigned mode __asm__("$3");
        register uint8_t previous __asm__("$2") = ((uint8_t *)&flags)[0];
        __asm__ volatile ("lw %0,%3\n\tli %1,1\n\tlbu %0,12(%0)\n\tandi %2,%2,127"
                          : "=&r"(mode), "=&r"(bit_one), "=r"(previous)
                          : "m"(MOVEMENT), "2"(previous));
        mode ^= 1;
        KEEP(mode);
        mode = mode == 0;
        KEEP(mode);
        mode <<= 7;
        __asm__("" : "=r"(mode), "=r"(previous) : "0"(mode), "1"(previous));
        first_flags = previous | mode;
        KEEP(first_flags);
        ((uint8_t *)&flags)[0] = first_flags;
    }
    {
        register unsigned first_enabled __asm__("$3");
        register uint8_t old __asm__("$5");
        register unsigned filtered __asm__("$3");
        register unsigned combined __asm__("$3");
        register unsigned enabled __asm__("$2");
        register uint8_t *current __asm__("$2");
        first_enabled = BIT_SET(MOVEMENT, 1, bit_one, "$3", "$4", "$4", "$3", 1);
        KEEP(first_enabled);
        __asm__("andi %0,%0,0xfe\n\tor %1,%0,%2"
                : "=r"(previous_byte), "=r"(old) : "r"(first_enabled), "0"(previous_byte));
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 2, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 1;
        __asm__("andi %1,%0,0xfd\n\tor %0,%1,%2"
                : "=r"(old), "=&r"(filtered) : "r"(enabled), "0"(old));
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 3, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 2;
        __asm__("andi %0,%1,0xfb\n\tor %0,%0,%2"
                : "=&r"(combined) : "r"(old), "r"(enabled));
        ((uint8_t *)&flags)[1] = combined;
        current = MOVEMENT;
        __asm__("" : "=r"(current) : "0"(current), "m"(((uint8_t *)&flags)[1]));
        __asm__("lbu %0,%2\n\tandi %1,%1,0xf7"
                : "=r"(enabled), "=r"(combined) : "m"(current[12]), "1"(combined));
        enabled = enabled == 6;
        KEEP(enabled);
        old = combined | (enabled << 3);
        KEEP(old);
        ((uint8_t *)&flags)[1] = old;
    }
    {
        register uint8_t old __asm__("$5") = ((uint8_t *)&flags)[1];
        register unsigned filtered __asm__("$3");
        register unsigned updated __asm__("$2");
        register unsigned lean __asm__("$5");
        updated = BIT_SET(MOVEMENT, 19, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(updated);
        updated <<= 4;
        __asm__("andi %1,%2,0xef\n\tor %0,%1,%0"
                : "=r"(updated), "=&r"(filtered) : "r"(old), "0"(updated));
        __asm__("andi %0,%1,128" : "=r"(lean)
                : "r"(first_flags), "r"(updated));
        ((uint8_t *)&flags)[1] = updated;
        if (lean)
            initial_left = updated & 1;
        {
            register unsigned shifted __asm__("$3") = initial_left << 5;
            register unsigned byte __asm__("$4");
            register unsigned test __asm__("$2");
            register unsigned result __asm__("$3");
            __asm__("andi %0,%0,0xdf\n\tor %1,%0,%2"
                    : "=r"(updated), "=r"(byte) : "r"(shifted), "0"(updated));
            ((uint8_t *)&flags)[1] = byte;
            test = 0;
            if (lean) {
                test = byte & 2;
                KEEP(test);
                test = test != 0;
                KEEP(test);
            }
            __asm__("sll %0,%1,6\n\tandi %1,%2,0xbf\n\tor %0,%1,%0"
                    : "=&r"(result), "=r"(test) : "r"(byte), "1"(test));
            ((uint8_t *)&flags)[1] = result;
        }
        flags.forward_override = lean && flags.moving_forward;
    }
    {
        register uint8_t *current __asm__("$3") = MOVEMENT;
        register unsigned action __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.arms_max = (unsigned)(action - 7) < 2 ||
            BIT_SET(current, 13, bit_one, "$4", "$3", "$3", "$2", 0);
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        register unsigned override __asm__("$6");
        register unsigned prior __asm__("$2");
        register unsigned bits __asm__("$3");
        register unsigned byte __asm__("$4");
        register unsigned forward __asm__("$5");
        register unsigned trigger __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        if (action == 9)
            goto enable_limbs;
        override = 0;
        KEEP(override);
        {
            register uint8_t *aligned __asm__("$5");
            unsigned enabled;
            __asm__("move %0,%1" : "=r"(aligned) : "r"(current));
            enabled = BIT_SET(aligned, 10, 1, "$5", "$4", "$3", "$2", 0);
            forward = 0;
            if (enabled) {
enable_limbs:
                override = 1;
                KEEP(override);
                forward = 0;
                KEEP(forward);
            }
        }
        __asm__("lbu %0,%2\n\tsll %1,%3,1"
                : "=r"(prior), "=r"(bits) : "m"(((uint8_t *)&flags)[2]), "r"(override), "r"(forward));
        __asm__("andi %0,%0,0xfd\n\tor %1,%0,%2"
                : "=r"(prior), "=r"(byte) : "r"(bits), "0"(prior));
        trigger = byte & 2;
        ((uint8_t *)&flags)[2] = byte;
        if (trigger) {
            register unsigned mask __asm__("$2") = ((uint8_t *)&flags)[1] & 4;
            KEEP(mask);
            forward = mask != 0;
        }
        __asm__("sll %0,%3,2\n\tandi %1,%2,0xfb\n\tor %1,%1,%0"
                : "=&r"(bits), "=r"(prior) : "r"(byte), "r"(forward));
        ((uint8_t *)&flags)[2] = prior;
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.special_arms = action == 4 || BIT_SET(current, 12, 1, "$5", "$4", "$3", "$2", 0);
    }
    flags.arms_direction = flags.special_arms && BIT_SET(MOVEMENT, 32, 1, "$5", "$4", "$3", "$2", 0);
    flags.movement_two = MOVEMENT[12] == 2;
    flags.movement_side = flags.movement_two && (flags.moving_right || flags.moving_forward);
    if (!flags.rotate_arms && !(flags.type_four && flags.forward_override))
        return;

    {
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        basis = *(int16_t **)(skeleton + 12);
        KEEP(basis);
        second_flags = ((uint8_t *)&flags)[1];
        KEEP(second_flags);
        axis[0] = basis[2];
        __asm__("lh %0,%2\n\tla %1,%3" : "=r"(y), "=r"(axis_arg)
                : "m"(basis[5]), "m"(axis[0]));
        __asm__ volatile ("sw %1,%0" : "=m"(axis[1]) : "r"(y));
        z = basis[8];
        KEEP(z);
        KEEP(axis_arg);
        axis[1] = -y;
        axis[2] = z;
    }
    if (!(second_flags & 8)) {
        state = iBonesModGetSkeletonState((second_flags >> 5) & 1, (second_flags >> 6) & 1,
                                        second_flags >> 7, flags.limbs_forward,
                                        flags.movement_two, flags.arms_max);
        {
            register const int32_t (*amounts)[7] __asm__("$4");
            register int32_t *row __asm__("$3");
            register int32_t scaled __asm__("$3");
            register int32_t reciprocal __asm__("$5") = (int32_t)0xb60b0000u;
            register uint32_t typeOffset __asm__("$2");
            register int32_t twist __asm__("$4");
            register int32_t high __asm__("$8");
            register int32_t temp __asm__("$2");
            register int32_t correction __asm__("$3");
            register int32_t twistHigh __asm__("$5");
            register int32_t twistValue __asm__("$3");
            register int32_t isMoving __asm__("$2");
            KEEP(reciprocal);
            amounts = mBonesModLegRotateAmount;
            __asm__("" : "=r"(amounts) : "0"(amounts), "r"(reciprocal));
            {
                register uint32_t rowOffset __asm__("$3") = type * sizeof(*amounts);
                __asm__("addu %0,%1,%2" : "=r"(row) : "r"(rowOffset), "r"(amounts));
            }
            __asm__("lw %0,%2\n\tori %1,%1,0x60b7"
                    : "=r"(scaled), "=r"(reciprocal) : "m"(row[state]), "1"(reciprocal));
            scaled = (uint32_t)scaled << 12;
            __asm__ volatile ("mult %0,%1" : : "r"(scaled), "r"(reciprocal) : "hi", "lo");
            typeOffset = (uint32_t)type << 2;
            __asm__("lw %0,%1" : "=r"(twist)
                    : "m"(*(int32_t *)((uint8_t *)mBonesModLegTwistAmount + typeOffset)));
            __asm__ volatile ("mfhi %0" : "=r"(high) : "r"(twist));
            twist = (uint32_t)twist << 12;
            __asm__ volatile ("nop\n\tmult %0,%1" : : "r"(twist), "r"(reciprocal), "r"(high) : "hi", "lo");
            temp = high + scaled;
            temp >>= 8;
            KEEP(temp);
            correction = scaled >> 31;
            right = temp - correction;
            __asm__("lbu %0,%2\n\tmove %1,%3" : "=r"(isMoving), "=r"(left)
                    : "m"(((uint8_t *)&flags)[2]), "r"(right));
            isMoving &= 32;
            KEEP(isMoving);
            __asm__ volatile ("mfhi %0" : "=r"(twistHigh) : "r"(isMoving));
            twistValue = (twistHigh + twist) >> 8;
            KEEP(twistValue);
            twist >>= 31;
            KEEP(twist);
            tilt = twistValue - twist;
            if (!isMoving) {
                right += 11650;
                left -= 23300;
            }
        }
        {
            register uint8_t *arg0 __asm__("$4") = skeleton;
            register int32_t arg1 __asm__("$5") = 1;
            register int32_t *arg2 __asm__("$6") = axis_arg;
            register int32_t arg3 __asm__("$7") = tilt;
            __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                    : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
            flags_arg = &flags;
            __asm__("" : "=r"(flags_arg)
                    : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
            iBonesModRotateLeg(arg0, arg1, arg2, arg3, left, tilt, right, (const uint8_t *)flags_arg);
        }
        iBonesModRotateLeg(skeleton, 0, axis_arg, tilt, left, tilt, right, (const uint8_t *)flags_arg);
    }
    if (!flags.rotate_arms || flags.no_arms)
        return;
    if (actor == bonesActorOne || actor == bonesActorTwo)
        index = *(uint32_t *)(*(uint8_t **)(actor + 32) + 204);
    else
        index = *(uint16_t *)(bonesObjectInfo + *(int16_t *)(actor + 2) * 76 + 36) & 63;
    if (((bonesWeaponTable[index][0] >> 27) & 7) == 2)
        return;
    if (!flags.left_override && !flags.right_override && !flags.forward_override)
        return;
    if (flags.forward_override)
        goto forward_arm;
    if (flags.arms_max) {
        right = 0x88888;
        goto rotate_arms;
    }
    if (flags.left_override) {
        register int32_t reciprocal __asm__("$3") = (int32_t)0xb60b0000u;
        register uint32_t typeOffset __asm__("$2") = type * sizeof(*mBonesModArmRotateAmount);
        register int32_t swing __asm__("$2");
        register int32_t high __asm__("$9");
        register int32_t quotient __asm__("$3");
        KEEP(typeOffset);
        __asm__("lh %0,%2\n\tori %1,%1,0x60b7"
                : "=r"(swing), "=r"(reciprocal)
                : "m"(*(int16_t *)((uint8_t *)mBonesModArmRotateAmount + typeOffset)), "1"(reciprocal));
        swing = (uint32_t)swing << 12;
        __asm__ volatile ("mult %1,%2\n\tmfhi %0" : "=r"(high)
                : "r"(swing), "r"(reciprocal) : "hi", "lo");
        quotient = (high + swing) >> 8;
        KEEP(quotient);
        swing >>= 31;
        KEEP(swing);
        right = quotient - swing;
        goto rotate_arms;
    }
    right = 0x44444;
    goto rotate_arms;
forward_arm:
    right = 0x88888;
rotate_arms:
    {
        register uint8_t *arg0 __asm__("$4") = skeleton;
        register int32_t arg1 __asm__("$5") = 1;
        register int32_t *arg2 __asm__("$6") = axis;
        register int32_t arg3 __asm__("$7") = right;
        __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
        flags_arg = &flags;
        __asm__("" : "=r"(flags_arg)
                : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
        iBonesModRotateArm(arg0, arg1, arg2, arg3, right, (const uint8_t *)flags_arg);
    }
    iBonesModRotateArm(skeleton, 0, axis, right, right, (const uint8_t *)flags_arg);
#undef BIT_SET
#undef MOVEMENT
#undef KEEP
}
