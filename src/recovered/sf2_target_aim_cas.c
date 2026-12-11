#include "sf/recovered.h"

void TargetAimCAS(int32_t actorId)
{
    typedef struct {
        uint8_t pad[36];
        uint16_t flags;
        uint8_t remainder[38];
    } ObjectInfo;
    typedef struct {
        uint8_t ready;
        uint8_t remainder[35];
    } WeaponInfo;
    extern const ObjectInfo *objects __asm__("gameObjectsInfo");
    extern const WeaponInfo weapons[] __asm__("playerWeaponActionReady");
    extern SfAddress firstActor __asm__("sf2_joystick_actor_0");
    extern SfAddress secondActor __asm__("sf2_joystick_actor_1");
    /* This call site passes a zero in the full O32 flag slot. */
    extern void requestAim(SfAddress, SfLosVector *, SfAddress, uint32_t,
                           uint8_t, uint8_t, int32_t) __asm__("AnimateGobjRequestAim");
    struct {
        volatile int32_t axis[4];
        SfLosVector point;
        volatile int32_t normal[4];
        volatile uint16_t matrix[9];
        uint8_t pad[14];
    } scratch;
    register int32_t actorSlot __asm__("$4") = (uint32_t)actorId << 16;
    register SfAddress *actors __asm__("$2");
    register uint8_t *gobj __asm__("$16");
    register int32_t alternate __asm__("$8");
    register int32_t weapon __asm__("$3");
    register int32_t ineligible __asm__("$4");
    uint8_t *traits;

#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
#define READ_WORD(ptr, off) (*(uint32_t *)((ptr) + (off)))
#define READ_H(ptr, off) (*(int16_t *)((ptr) + (off)))
#define IS_LOCAL() ((SfAddress)(uintptr_t)gobj == firstActor || (SfAddress)(uintptr_t)gobj == secondActor)
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define READ_CELL(out, index) \
    __asm__ volatile ("lhu %0,%1" : "=r"(out) : "m"(matrix[index]) : "memory")
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot));
    actors = gGobjArray;
    __asm__ ("" : "=r"(actors) : "0"(actors));
    actorSlot >>= 14;
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot) : "$16", "$31");
    actorSlot = (uintptr_t)actorSlot + (uintptr_t)actors;
    __asm__ ("" : "=r"(actorSlot) : "0"(actorSlot));
    gobj = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)actorSlot;
    __asm__ ("" : "=r"(gobj) : "0"(gobj) : "$8");
    alternate = 0;
    if (IS_LOCAL()) {
        weapon = READ_WORD(READ_PTR(gobj, 32), 204);
    } else {
        register int32_t objectIndex __asm__("$3") = READ_H(gobj, 2);
        register uint32_t objectFlags __asm__("$2");
        BIND1(objectIndex);
        objectFlags = objects[objectIndex].flags;
        BIND1(objectFlags);
        weapon = objectFlags & 63;
    }
    __asm__ ("" : "=r"(weapon), "=r"(alternate) : "0"(weapon), "1"(alternate) : "$4");
    ineligible = 0;
    if (!weapon || (uint32_t)(weapon - 19) < 2) {
        ineligible = 1;
    } else {
        register int32_t ready __asm__("$2") = weapons[weapon].ready;
        BIND1(ready);
        if (!ready) {
            ineligible = 1;
        } else {
            register int32_t excludedWeapon __asm__("$2") = weapon - 22;
            BIND1(excludedWeapon);
            if ((uint32_t)excludedWeapon < 2)
                ineligible = 1;
        }
    }
    __asm__ ("" : "=r"(ineligible) : "0"(ineligible));
    if (ineligible)
        return;
    if (gMultiPlayerFlag && !(READ_WORD(READ_PTR(gobj, 20), 0) & 0x00820000))
        return;
    {
        register int32_t initialFlags __asm__("$2") = READ_H(READ_PTR(gobj, 20), 0);
        register int32_t alternateByte __asm__("$3") = (uint8_t)alternate;
        BIND2(initialFlags, alternateByte);
        if (alternateByte)
            goto facing;
        if (initialFlags >= 0) {
            register uintptr_t flags __asm__("$5") = READ_WORD(gobj, 16);
            register int32_t tag __asm__("$2") = flags & 3;
            register int32_t bit __asm__("$4") = 9;
            register int32_t wordIndex __asm__("$2");
            register unsigned mask __asm__("$3");
            if (tag) {
                __asm__ ("" : "=r"(tag) : "0"(tag));
                bit = tag * 8 + 9;
                flags &= ~3u;
            }
            wordIndex = bit >> 5;
            bit &= 31;
            __asm__ ("" : "=r"(wordIndex), "=r"(bit) : "0"(wordIndex), "1"(bit));
            mask = 1;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            if (!(((const uint32_t *)flags)[wordIndex] & (mask << bit)))
                goto disable;
        }
        if (READ_PTR(gobj, 32)[1352] != 0) {
            traits = READ_PTR(gobj, 20);
            if (READ_H(traits, 0) < 0 || !(READ_WORD(traits, 0) & 0x00080000))
                goto facing;
        } else {
            goto facing;
        }
    }
disable:
    requestAim((SfAddress)(uintptr_t)gobj, 0, 0, 0, 0, 0, 7);
    return;
facing:
    {
        register uintptr_t flags __asm__("$4") = READ_WORD(gobj, 16);
        register uint32_t tag __asm__("$5") = flags & 3;
        register uintptr_t base __asm__("$6");
        register int32_t bit __asm__("$3") = 8;
        register unsigned mask __asm__("$7");
        register int32_t word __asm__("$2");
        BIND2(flags, tag);
        base = flags;
        if (tag) {
            register uintptr_t tagMask __asm__("$2");
            word = tag * 8;
            BIND1(word);
            bit = word + 8;
            BIND1(bit);
            tagMask = ~3u;
            BIND1(tagMask);
            base = flags & tagMask;
            BIND1(base);
        }
        word = bit >> 5;
        bit &= 31;
        __asm__ ("" : "=r"(word), "=r"(bit) : "0"(word), "1"(bit));
        mask = 1;
        __asm__ ("" : "=r"(mask) : "0"(mask));
        if (!(((const uint32_t *)base)[word] & (mask << bit)))
            return;
        bit = 9;
        if (tag) {
            register uintptr_t tagMask __asm__("$2");
            word = tag * 8;
            BIND1(word);
            bit = word + 9;
            BIND1(bit);
            tagMask = ~3u;
            BIND1(tagMask);
            flags &= tagMask;
            BIND1(flags);
        }
        word = bit >> 5;
        bit &= 31;
        __asm__ ("" : "=r"(word), "=r"(bit) : "0"(word), "1"(bit));
        if (((const uint32_t *)flags)[word] & (mask << bit))
            return;
    }
    if (IS_LOCAL()) {
        register uint8_t *state __asm__("$4") = READ_PTR(gobj, 32);
        register uint32_t view __asm__("$3");
        BIND1(state);
        view = READ_WORD(READ_PTR(state, 220), 472);
        BIND1(view);
        if (view >= 2) {
            register uint32_t limit __asm__("$2");
            __asm__ volatile ("addiu %0,$0,2" : "=r"(limit));
            if (view != limit)
                goto remote_axis;
        }
        {
            register const uint16_t *matrix __asm__("$3") =
                (const uint16_t *)READ_PTR(READ_PTR(READ_PTR(state, 224), 0), 0);
            register int32_t entry __asm__("$2");
            register int32_t x __asm__("$6");
            register int32_t y __asm__("$4");
            register int32_t z __asm__("$5");
            register uint32_t *normal __asm__("$2");
            READ_CELL(x, 0);
            scratch.matrix[0] = x;
            READ_CELL(entry, 1);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[1] = entry;
            READ_CELL(entry, 2);
            scratch.matrix[2] = entry;
            READ_CELL(y, 3);
            x = (uint32_t)x << 16;
            BIND1(x);
            y = -y;
            BIND1(y);
            scratch.matrix[3] = y;
            READ_CELL(entry, 4);
            x >>= 16;
            BIND1(x);
            scratch.matrix[4] = entry;
            READ_CELL(entry, 5);
            y = (uint32_t)y << 16;
            BIND1(y);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[5] = entry;
            READ_CELL(z, 6);
            y >>= 16;
            BIND1(y);
            scratch.matrix[6] = z;
            READ_CELL(entry, 7);
            z = (uint32_t)z << 16;
            BIND1(z);
            entry = -entry;
            BIND1(entry);
            scratch.matrix[7] = entry;
            READ_CELL(entry, 8);
            z >>= 16;
            BIND1(z);
            scratch.normal[0] = x;
            scratch.normal[1] = y;
            scratch.normal[2] = z;
            scratch.matrix[8] = entry;
            if (y != 0) {
                normal = (uint32_t *)scratch.normal;
                BIND1(normal);
                scratch.normal[1] = 0;
                GTEMath_VectorNormal(normal, normal);
            }
            {
                register int32_t normalZ __asm__("$2") = scratch.normal[2];
                register int32_t normalX __asm__("$3") = scratch.normal[0];
                BIND2(normalZ, normalX);
                __asm__ volatile ("sw $0,%1\n\tsubu %0,$0,%0"
                                  : "=r"(normalZ), "=m"(scratch.axis[1]) : "0"(normalZ));
                scratch.axis[0] = normalZ;
                *(int32_t *)&scratch.axis[2] = normalX;
            }
            goto aim;
        }
    }
remote_axis:
    {
        register uint8_t *matrix __asm__("$3") = READ_PTR(READ_PTR(gobj, 8), 12);
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        register uint32_t *axis __asm__("$4");
        register int32_t x __asm__("$2") = READ_H(matrix, 4);
        BIND1(x);
        scratch.axis[0] = x;
        __asm__ volatile (".set\tnoreorder\n\tlh %0,10(%4)\n\tla %2,%5\n\t"
                          "sw %0,%3\n\tlh %1,16(%4)\n\tsubu %0,$0,%0\n\t.set\treorder"
                          : "=&r"(y), "=r"(z), "=&r"(axis), "=m"(scratch.axis[1])
                          : "r"(matrix), "m"(scratch.axis[0]));
        BIND1(y);
        scratch.axis[1] = y;
        *(int32_t *)&scratch.axis[2] = z;
        if (y != 0) {
            scratch.axis[1] = 0;
            GTEMath_VectorNormal(axis, axis);
        }
    }
aim:
    {
        register int32_t dz __asm__("$2");
        register int32_t coord __asm__("$3");
        register SfAddress actor __asm__("$4");
        register int32_t priorY __asm__("$6");
        register SfAddress other __asm__("$6");
        register uint32_t mode __asm__("$7");
        register SfLosVector *point __asm__("$5");
        scratch.point.vx = EGSMathFIXMul(scratch.axis[0], 6400);
        scratch.point.vy = EGSMathFIXMul(scratch.axis[1], 6400);
        dz = EGSMathFIXMul(scratch.axis[2], 6400);
        BIND1(dz);
        __asm__ volatile (".set\tnoreorder\n\t"
                          "sw %7,%0\n\tlw %3,12(%8)\n\tlw %4,%1\n\tlw %3,0(%3)\n\t"
                          "la %5,%1\n\taddu %3,%3,%4\n\tsw %3,%1\n\t"
                          "lw %3,12(%8)\n\tlw %6,%2\n\tlw %3,4(%3)\n\t"
                          "addu %4,%8,$0\n\taddu %3,%3,%6\n\tsw %3,%2\n\t"
                          ".set\treorder"
                          : "=m"(scratch.point.vz), "=m"(scratch.point.vx), "=m"(scratch.point.vy),
                            "=&r"(coord), "=&r"(actor), "=&r"(point), "=&r"(priorY)
                          : "r"(dz), "r"(gobj)
                          : "memory");
        __asm__ volatile (".set\tnoreorder\n\t"
                          "lw %0,12(%3)\n\taddu %1,$0,$0\n\tlw %0,8(%0)\n\t"
                          "addu %2,$0,$0\n\taddu %0,%0,%4\n\t.set\treorder"
                          : "=&r"(coord), "=r"(mode), "=r"(other)
                          : "r"(actor), "r"(dz));
        scratch.point.vz = coord;
        requestAim(actor, point, other, mode, 1, 0, 7);
    }
#undef READ_CELL
#undef BIND2
#undef BIND1
#undef IS_LOCAL
#undef READ_H
#undef READ_WORD
#undef READ_PTR
}
