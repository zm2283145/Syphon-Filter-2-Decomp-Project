#include "sf/recovered.h"

/* Update awareness, shooting eligibility and the NPC action cooldown. */
void NPCIQ(uint8_t *actor)
{
    extern int32_t sf_func_8007B74C(uint8_t *);
    extern void NPCSetAwarenessLevel(uint8_t *, int32_t, int32_t);
    extern void NPCRecordPlayerSighting(uint8_t *);
    extern uint32_t ObjectNightVisionGetState(void);
    extern int32_t npcGetThreatFromPC(int16_t *);
    extern int32_t npcRequestKneelRelease(int16_t *);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern void doShootingLogic(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern uint8_t npcPCInvisibleFlag, npcGrenadeLandedCheck;
    extern int16_t bossSafeThreshold;
    extern uint8_t *gPlayerInfo;
    register uint8_t *npc __asm__("$17") = actor;
    register uint8_t *state __asm__("$16"), *weapon __asm__("$18");
    register int32_t alert __asm__("$19");
    struct {
        volatile uint32_t first, second;
    } snapshot;
    uint32_t mode;
    register int32_t courage __asm__("$4");

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
/* Later decisions use the entry flags, not the live words changed by helpers. */
#define SNAP(field) ({ uint32_t bits; __asm__ volatile ("lw %0,%1" : "=r"(bits) : "m"(snapshot.field)); bits; })
#define SNAP_WAIT(field) ({ uint32_t bits; __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(bits) : "m"(snapshot.field)); bits; })
#define SNAP_MASK(field, mask, reg) ({ \
    register uint32_t maskValue __asm__(reg) = (mask); \
    uint32_t bits; \
    KEEP(maskValue); \
    bits = SNAP_WAIT(field); \
    bits & maskValue; \
})
/* An unaligned flag pointer encodes its byte displacement in the low bits. */
#define TEST_FLAG(test, n) do { \
    register uintptr_t word __asm__("$5") = (uintptr_t)PTR(npc, 16); \
    register int32_t remainder __asm__("$2") = word & 3; \
    register int32_t bit __asm__("$4"); \
    register uint32_t one __asm__("$3"); \
    __asm__ volatile (".set\tnoreorder\n\t" \
                      "beqz %1,1f\n\taddiu %0,$0,%5\n\t" \
                      "sll %1,%1,3\n\taddiu %0,%1,%5\n\t" \
                      "addiu %1,$0,-4\n\tand %2,%2,%1\n" \
                      "1:\n\t.set\treorder" \
                      : "=r"(bit), "=r"(remainder), "=r"(word) \
                      : "1"(remainder), "2"(word), "i"(n)); \
    remainder = bit >> 5; \
    bit &= 31; \
    __asm__("" : "=r"(remainder), "=r"(bit) : "0"(remainder), "1"(bit)); \
    one = 1; \
    KEEP(one); \
    remainder = (uint32_t)remainder << 2; \
    __asm__ volatile (".set\tnoreorder\n\taddu %0,%0,%5\n\tlw %0,0(%0)\n\t" \
                      "sllv %1,%1,%4\n\t.set\treorder" \
                      : "=r"(remainder), "=r"(one) \
                      : "0"(remainder), "1"(one), "r"(bit), "r"(word)); \
    test = remainder & one; \
} while (0)
    KEEP(npc);
    state = PTR(npc, 28);
    weapon = PTR(state, 8);
    KEEP(weapon);
    {
        register uint32_t first __asm__("$2") = U32(state, 0);
        register uint32_t second __asm__("$3") = U32(state, 4);
        __asm__("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
        snapshot.first = first;
        snapshot.second = second;
    }
    if (U32(weapon, 48) == 46 && !weapon[54]) {
        uint32_t flag;
        TEST_FLAG(flag, 10);
        if (!flag)
            U32(weapon, 48) = 0;
    }
    if (!(SNAP(first) & 0x100))
        sf_func_8007B74C(npc);
    {
        register uint32_t initial __asm__("$2") = SNAP_WAIT(first);
        register uint32_t invisible __asm__("$2");
        __asm__ volatile ("srl %0,%1,6" : "=r"(alert) : "r"(initial));
        invisible = npcPCInvisibleFlag;
        KEEP(invisible);
        alert &= 1;
        if (invisible)
            U32(state, 4) &= ~0x00200000U;
    }
    {
        register uint32_t requestMask __asm__("$3") = 0x08000000;
        KEEP(requestMask);
        mode = U32(state, 4);
        requestMask |= 0x400;
        KEEP(requestMask);
        if ((mode & requestMask) == requestMask) {
            if (!U32(PTR(npc, 12), 388))
                CASRequestAction(S16(npc, 2), 114);
            else
                U32(state, 4) = mode & ~0x08000000U;
        }
    }
    if (U32(state, 4) & 0x00200000) {
        register uint32_t awareness __asm__("$2") = U32(state, 12);
        register uint32_t alertMode __asm__("$3");
        KEEP(awareness);
        alertMode = awareness & 0x30;
        KEEP(alertMode);
        if (!alertMode) {
            __asm__ volatile ("" : : : "$3");
            NPCSetAwarenessLevel(npc, 2, 0);
            if ((U32(state, 12) & 0x30) && state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (alertMode == 16) {
            NPCSetAwarenessLevel(npc, 2, 0);
        } else {
            NPCRecordPlayerSighting(npc);
        }
        if (!(SNAP(second) & 0x1000) && (U32(state, 12) & 0x30)) {
            register uint32_t kind __asm__("$2") = U32(weapon, 36);
            register uint32_t temp __asm__("$3");
            KEEP(kind);
            temp = kind & 0xf0;
            KEEP(temp);
            if (temp == 96 || temp == 64) {
                SysPostMessage(1, 2, 0xffff, 0xffff, U16(npc, 2) | 0xe0000, 0, 0, 0);
                U32(state, 4) |= 0x1000U;
            }
        }
        U32(state, 4) &= ~0x00200000U;
        if ((int8_t)weapon[57] < 0)
            U32(weapon, 36) &= ~0xf0U;
    }
    if (!(U32(state, 12) & 0x30) && alert) {
        NPCSetAwarenessLevel(npc, 2, 1);
        if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
            U32(state, 0) |= 0x80000U;
    }
    if ((U32(state, 12) & 0x30) == 16) {
        if (alert) {
            NPCSetAwarenessLevel(npc, 2, 1);
            if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (--U16(weapon, 42) == 0 && !(SNAP(first) & 0x100) &&
                   !ObjectNightVisionGetState() && !SNAP_MASK(second, 0x1000000, "$3")) {
            NPCRecordPlayerSighting(npc);
        }
    }
    mode = U32(state, 12);
    if ((mode & 0x30) == 32) {
        register uint32_t mask __asm__("$2") = 0x02000000;
        register uint32_t flags __asm__("$3");
        register uint32_t forced __asm__("$2");
        KEEP(mask);
        flags = SNAP_WAIT(first);
        KEEP(flags);
        __asm__ volatile ("and %0,%1,%2" : "=r"(forced) : "r"(flags), "r"(mask));
        if (forced) {
            register uint32_t kneelMask __asm__("$2") = 0x20000;
            register uint32_t kneel __asm__("$2");
            KEEP(kneelMask);
            __asm__ volatile ("and %0,%1,%2" : "=r"(kneel) : "r"(flags), "r"(kneelMask));
            if (kneel && npcGetThreatFromPC((int16_t *)npc) > bossSafeThreshold) {
                U32(state, 0) &= ~0x20000U;
                U32(weapon, 36) &= ~0x1f0000U;
                npcRequestKneelRelease((int16_t *)npc);
                weapon[56] = 0;
                U32(weapon, 36) |= 0x1f0000U;
            }
        } else if ((U32(PTR(npc, 20), 0) & 0x80000) &&
                   (mode & 15) != 3 && !SNAP_MASK(second, 0x10000, "$3")) {
            if (--U16(weapon, 42) == 0 && !(SNAP(first) & 0x100))
                NPCSetAwarenessLevel(npc, 1, 4);
        } else if (alert && (PTR(npc, 8)[8] & 0x40)) {
            NPCSetLOSFirstSeen(npc, 1);
        }
        if (!(SNAP(first) & 0x2000))
            doShootingLogic(npc, S16(PTR(npc, 20), 62));
    }
    if (state[23] || SNAP_MASK(first, 0x800000, "$3"))
        return;
    U32(state, 0) &= ~0x10000U;
    if (SNAP(first) & 0x04000000) {
        if (S16(state, 14) < 512) {
            U32(state, 0) |= 0x10000U;
            state[23] = 40;
        }
        U32(state, 0) &= ~0x04000000U;
    }
    if ((U32(state, 0) & 0x10340) != 64)
        return;
    {
        register uint32_t finalMode __asm__("$5") = U32(state, 12);
        KEEP(finalMode);
        if (!(finalMode & 0x30) || npcGrenadeLandedCheck)
            return;
        if (!(U16(gameObjectsInfo + S16(npc, 2) * 76, 36) & 63))
            return;
        courage = state[19];
        KEEP(courage);
        if ((uint32_t)courage <= 50)
            return;
        {
            register uint32_t tactic __asm__("$3") = finalMode & 15;
            KEEP(tactic);
            if (tactic == 1)
                return;
        }
        if (weapon[54])
            return;
    }
    if (S16(PTR(npc, 20), 62) < 80 && (SNAP(first) & 0x800) &&
        S16(state, 14) >= (100 - courage) * 32)
        return;
    if (S16(PTR(gPlayerInfo, 24), 8) <= 0)
        return;
    if (!SNAP_MASK(first, 0x10000, "$3")) {
        uint32_t flag;
        TEST_FLAG(flag, 3);
        if (flag && !U32(weapon, 48)) {
            CASRequestAction(S16(npc, 2), 76);
            U32(weapon, 48) = 76;
        }
    }
    state[23] = 40;
    U32(state, 0) |= 0x10000U;
#undef TEST_FLAG
#undef SNAP_MASK
#undef SNAP_WAIT
#undef SNAP
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}
