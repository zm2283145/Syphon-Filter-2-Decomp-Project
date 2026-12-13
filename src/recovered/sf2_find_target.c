#include "sf/recovered.h"

int32_t FindTarget(uint8_t *object)
{
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } ObjectInfo;
    typedef struct {
        uint8_t ready;
        uint8_t pad0[11];
        uint32_t ownership;
        uint8_t pad1[20];
    } TargetStatus;
    typedef struct {
        int32_t x, y, z;
    } Position;
    extern uint8_t targetMultiplayer[16];
    extern uint16_t targetDistanceLimit;
    extern const volatile int16_t targetTaserSelection;
    extern uint8_t *volatile targetPlayer, *volatile targetOtherPlayer;
    extern uint8_t **volatile targetObjects;
    extern ObjectInfo *volatile targetObjectInfo;
    extern TargetStatus targetStatuses[];
    extern uint8_t (*volatile targetFilter)(int16_t);
    extern uint8_t ValidateTarget(uint8_t *, int32_t, uint8_t);
    extern int32_t NPCPickNPCTarget(int32_t);
    extern int32_t npcGetActive(int32_t, int32_t);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *, int *, int *);
    struct {
        Position position;
        uint8_t pad0[4];
        int32_t distance;
        uint8_t pad1[4];
    } scratch;
    register uint8_t *self __asm__("$16");
    register int32_t nearest __asm__("$20");
    register int32_t fallback __asm__("$23");
    register int32_t normalDistance __asm__("$21");
    register int32_t fallbackDistance __asm__("$22");
    register int32_t index __asm__("$18");
    register uint8_t *candidate __asm__("$19");
    register int32_t eligible __asm__("$17");
    register int32_t multiplayer __asm__("$2");
    register int32_t start __asm__("$4");
    register int32_t arrayOffset __asm__("$2");

#define SHORT_AT(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define WORD_AT(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    multiplayer = targetMultiplayer[0];
    normalDistance = targetDistanceLimit;
    __asm__ ("" : "=r"(normalDistance) : "0"(normalDistance), "r"(multiplayer));
    self = object;
    BIND(self);
    nearest = -1;
    BIND(nearest);
    fallback = -1;
    BIND(fallback);
    fallbackDistance = 32000;
    BIND(fallbackDistance);
    if (multiplayer) {
        register uint8_t *argObject __asm__("$4");
        register int32_t targetIndex __asm__("$5");
        register int32_t valid __asm__("$2");
        uint8_t *other = targetPlayer;
        if (self == other)
            other = targetOtherPlayer;
        nearest = SHORT_AT(other, 2);
        __asm__ ("move %0,%1" : "=r"(argObject) : "r"(self), "r"(nearest));
        targetIndex = nearest;
        __asm__ volatile (
            ".set\tnoreorder\n\t"
            "jal ValidateTarget\n\t"
            "li $6,1\n\t"
            ".set\treorder"
            : "=r"(valid), "=r"(argObject), "=r"(targetIndex) : "1"(argObject), "2"(targetIndex)
            : "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
              "$24", "$25", "$31", "hi", "lo", "memory");
        if (!(uint8_t)valid)
            nearest = -1;
        goto select_result;
    }

    {
        register int32_t type __asm__("$3") = self[38];
        BIND(type);
        if (type == 2) {
            nearest = SHORT_AT(targetPlayer, 2);
            if (PTR_AT(self, 28))
                nearest = NPCPickNPCTarget(SHORT_AT(self, 2));
            goto select_result;
        }
    }
    {
        register int32_t taser __asm__("$2");
        __asm__ volatile ("lh %0,targetTaserSelection" : "=r"(taser) : : "memory");
        if (taser >= 0)
            return taser;
    }
    start = 0;
    goto scan_next;
    do {
        register int32_t classId __asm__("$4");
        register int32_t faction __asm__("$5");
        uint8_t *health;
        register uint8_t *flags __asm__("$4");
        register uint8_t *currentPlayer __asm__("$3");
        register uint8_t **objects __asm__("$3") = targetObjects;
        register int32_t quarterIndex __asm__("$2");
        BIND(index);
        candidate = *(uint8_t **)((uint32_t)arrayOffset + (uint32_t)objects);
        start = -1;
        if (!candidate || !PTR_AT(candidate, 24))
            goto scan_next;
        if (self == targetPlayer || self == targetOtherPlayer) {
            register uint8_t *controls __asm__("$2") = PTR_AT(self, 32);
            BIND(controls);
            faction = WORD_AT(controls, 204);
            quarterIndex = index * 4;
        } else {
            register int32_t selfIndex __asm__("$3") = SHORT_AT(self, 2);
            register uint32_t status __asm__("$2") = targetObjectInfo[selfIndex].status;
            BIND(status);
            faction = status & 63;
            quarterIndex = index * 4;
        }
        {
            register int32_t classOffset __asm__("$2");
            register ObjectInfo *objectsInfo __asm__("$3") = targetObjectInfo;
            BIND(quarterIndex);
            classOffset = ((quarterIndex + index) * 4 - index) * 4;
            classId = *(uint8_t *)((uint32_t)classOffset + (uint32_t)objectsInfo + 42);
        }
        currentPlayer = targetPlayer;
        BIND(currentPlayer);
        if (self != currentPlayer && self != targetOtherPlayer) {
            eligible = 1;
        } else {
            eligible = 0;
            if (classId == 2)
                goto apply_eligibility;
            if (classId == 3) {
                int32_t controller = (targetStatuses[faction].ownership >> 6) & 1023;
                if (controller == 1022)
                    controller = -2;
                if (controller != -2)
                    goto apply_eligibility;
            }
            if (!targetStatuses[faction].ready)
                goto apply_eligibility;
            {
                uint8_t (*filter)(int16_t) = targetFilter;
                if (filter && !filter((int16_t)index))
                    goto apply_eligibility;
            }
            eligible = 1;
        }
apply_eligibility:
        BIND(eligible);
        {
            register int32_t active __asm__("$2");
            register int32_t enabled __asm__("$5");
            register uint32_t oldFlags __asm__("$3");
            register uint32_t inactiveMask __asm__("$2");
            register uint32_t enabledBit __asm__("$2");
            health = PTR_AT(candidate, 24);
            __asm__ volatile ("lh %0,8(%1)" : "=r"(active) : "r"(health) : "memory");
            flags = PTR_AT(candidate, 20);
            __asm__ (
                ".set\tnoreorder\n\t"
                "blez %1,1f\n\t"
                "move %0,$0\n\t"
                "move %0,%2\n"
                "1:\n\t"
                ".set\treorder"
                : "=&r"(enabled) : "r"(active), "r"(eligible), "r"(flags));
            __asm__ ("lui %0,0xfffe" : "=r"(inactiveMask) : "r"(enabled));
            oldFlags = WORD_AT(flags, 0);
            __asm__ ("ori %0,%0,0xffff" : "=r"(inactiveMask) : "0"(inactiveMask), "r"(oldFlags));
            oldFlags &= inactiveMask;
            BIND(oldFlags);
            enabledBit = enabled << 16;
            BIND(enabledBit);
            oldFlags |= enabledBit;
            BIND(oldFlags);
            WORD_AT(flags, 0) = oldFlags;
        }
        if (!(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 19)) ||
            index == SHORT_AT(self, 2))
            goto next;
        if (PTR_AT(self, 32)[1352] && index == SHORT_AT(PTR_AT(self, 20), 0))
            goto next;

        eligible = ValidateTarget(self, index, 1);
        {
            uint8_t *fixed = PTR_AT(candidate, 28);
            if (fixed &&
                (SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetPlayer, 2) ||
                 (targetMultiplayer[0] &&
                  SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetOtherPlayer, 2)))) {
                scratch.distance = SHORT_AT(fixed, 14);
            } else {
                uint8_t *matrix = PTR_AT(PTR_AT(candidate, 8), 12);
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                x = WORD_AT(matrix, 20);
                *(volatile int32_t *)&scratch.position.x = x;
                y = WORD_AT(matrix, 24);
                *(volatile int32_t *)&scratch.position.y = y;
                z = WORD_AT(matrix, 28);
                *(volatile int32_t *)&scratch.position.y = -y;
                *(volatile int32_t *)&scratch.position.z = z;
                EGSGeometry_GetFuzzyXZDistancePoint2Point((int *)PTR_AT(self, 12),
                                                          (int *)&scratch.position,
                                                          &scratch.distance);
            }
        }
        if (eligible == 1) {
            if (PTR_AT(self, 32)[1352] && !(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 20)))
                eligible = 2;
            if (eligible == 1) {
                if (scratch.distance < (int16_t)normalDistance) {
                    nearest = index;
                    normalDistance = scratch.distance;
                }
                goto next;
            }
        }
        if (PTR_AT(self, 32)[1352]) {
            register int32_t limit __asm__("$2") = (int32_t)((uint32_t)fallbackDistance << 16);
            if (eligible) {
                BIND(limit);
                if (scratch.distance < (limit >> 16)) {
                    fallback = index;
                    fallbackDistance = scratch.distance;
                }
            }
        }
next:
        start = -1;
scan_next:
        index = npcGetActive(start, 5);
        arrayOffset = index * 4;
    } while (index >= 0);
select_result:
    if (fallback != -1 && nearest == -1)
        nearest = fallback;
    return nearest;
#undef BIND
#undef PTR_AT
#undef WORD_AT
#undef SHORT_AT
}
