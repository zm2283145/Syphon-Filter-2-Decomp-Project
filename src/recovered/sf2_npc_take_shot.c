#include "sf/recovered.h"

/* Consume a scheduled NPC shot and apply its outcome. */
void NPCTakeShot(uint8_t *actor, int32_t distance)
{
    typedef struct {
        uint8_t pad[36];
        uint16_t weapon;
        uint8_t pad2[4], kind, pad3[33];
    } ObjectInfo;
    typedef struct {
        uint8_t pad[2];
        int16_t damage;
        uint32_t packed;
        uint32_t pad2;
        uint32_t flash;
        uint8_t pad3[20];
    } WeaponInfo;
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *gLevData2;
    extern WeaponInfo npcWeaponInfo[];
    extern int16_t npcLevel;
    extern int32_t WeaponGetFireRate(int32_t);
    extern uint8_t npcShotReady(int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void NPCSetLOSFirstSeen(void *, int32_t);
    extern void WeaponSubRound(void *, int32_t);
    extern int32_t npcShotResult(void *, int32_t, int32_t);
    extern void npcPost(int32_t, int32_t, uint32_t, uint32_t, uint32_t)
        __asm__("SysPostMessage");
    extern void EGSAnimGunFlash2(void *, int32_t, uint32_t);
    extern void npcUpdateShot(void);
    extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
    register uint8_t *npc __asm__("$17") = actor;
    register uint8_t *aim __asm__("$16");
    register uint8_t *state __asm__("$20");
    register uint8_t *weapon __asm__("$18");
    register int32_t kind __asm__("$19");
    register int32_t incomingRange __asm__("$5") = distance;
    register int32_t range __asm__("$21");
    register int32_t scratch __asm__("$16");
    register uintptr_t flags __asm__("$6");
    register uintptr_t aligned __asm__("$5");
    register uintptr_t misalignment __asm__("$4");
    register int32_t bit __asm__("$3");
    register uint32_t maskBase __asm__("$7");
    register uint32_t flagMask __asm__("$3");
    register uint32_t stateWord __asm__("$2");
    register uintptr_t clearLow __asm__("$2");
    struct {
        volatile uint32_t messageTail[2];
        int32_t missDistance[2];
    } frame;
    int32_t damageKind;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
#define INFO() (((ObjectInfo *)gameObjectsInfo)[S16(npc, 2)])
#define KIND() ((npc == gPlayerInfo || npc == gPlayer2Info) \
    ? U32(PTR(npc, 32), 204) : INFO().weapon & 63)
    /* Save s5 early without moving the incoming range out of a1 yet. */
    __asm__("" : "=r"(npc) : "0"(npc) : "$21");
    aim = PTR(npc, 20);
    KEEP(aim);
    state = PTR(npc, 28);
    KEEP(state);
    {
        register uint8_t *player __asm__("$2") = gPlayerInfo;
        register int32_t weaponBits __asm__("$2");
        register int32_t shortWeapon __asm__("$2");
        register int32_t objectIndex __asm__("$3");
        KEEP(player);
        weapon = PTR(state, 8);
        KEEP(weapon);
        KEEP(incomingRange);
        range = incomingRange;
        if (npc == player || npc == gPlayer2Info) {
            kind = U32(PTR(npc, 32), 204);
            KEEP(kind);
        } else {
            objectIndex = S16(npc, 2);
            KEEP(objectIndex);
            weaponBits = ((ObjectInfo *)gameObjectsInfo)[objectIndex].weapon;
            KEEP(weaponBits);
            kind = weaponBits & 63;
            KEEP(kind);
        }
        shortWeapon = 21;
        KEEP(shortWeapon);
        if (kind != shortWeapon)
            goto ready;
    }
    if (!(U32(aim, 0) & 0x20000)) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)PTR(npc, 12), (int32_t *)(aim + 92), frame.missDistance);
        if (frame.missDistance[0] <= 640)
            return;
    }
ready:
    KEEP(range);
    if (weapon[56] || !npcShotReady(U32(PTR(PTR(npc, 28), 8), 28), WeaponGetFireRate(kind)))
        return;

    bit = 29;
    KEEP(bit);
    flags = (uintptr_t)PTR(npc, 16);
    KEEP(flags);
    misalignment = flags & 3;
    KEEP(misalignment);
    aligned = flags;
    if (misalignment) {
        stateWord = misalignment << 3;
        KEEP(stateWord);
        bit = stateWord + 29;
        clearLow = ~(uintptr_t)3;
        KEEP(clearLow);
        aligned = flags & clearLow;
    }
    KEEP(aligned);
    stateWord = (uint32_t)(bit >> 5);
    bit &= 31;
    __asm__("" : "=r"(stateWord), "=r"(bit) : "0"(stateWord), "1"(bit));
    maskBase = 1;
    KEEP(maskBase);
    stateWord = ((uint32_t *)aligned)[stateWord];
    flagMask = maskBase << bit;
    KEEP(flagMask);
    KEEP(stateWord);
    if (stateWord & flagMask) {
        stateWord = U32(state, 4);
        KEEP(stateWord);
        if (!(stateWord & 0x20000000))
            return;
    }
    __asm__ volatile ("# second flag" : : : "memory");
    aligned = flags;
    KEEP(aligned);
    bit = 8;
    if (misalignment) {
        stateWord = misalignment << 3;
        KEEP(stateWord);
        bit = stateWord + 8;
        clearLow = ~(uintptr_t)3;
        KEEP(clearLow);
        aligned = flags & clearLow;
    }
    KEEP(aligned);
    stateWord = (uint32_t)(bit >> 5);
    bit &= 31;
    __asm__("" : "=r"(stateWord), "=r"(bit) : "0"(stateWord), "1"(bit));
    stateWord = ((uint32_t *)aligned)[stateWord];
    flagMask = maskBase << bit;
    KEEP(flagMask);
    KEEP(stateWord);
    if (!(stateWord & flagMask) &&
        S16(PTR(npc, 24), 8) > 0 && flags) {
        CASRequestAction(S16(npc, 2), 43);
        weapon[56] = 10;
        return;
    }
    if (npcLevel == 4 && INFO().kind == 3)
        return;

    U32(PTR(PTR(npc, 28), 8), 28) = gExeTick;
    NPCSoundGobj(2, S16(npc, 2), 0, 32000);
    if (!(U32(aim, 0) & 0x80000) && S16(PTR(npc, 24), 8) > 0)
        NPCSetLOSFirstSeen(npc, 1);
    {
        register uint32_t oldWord __asm__("$2");
        register uint32_t updated __asm__("$3") = 0xffe00000U;
        KEEP(updated);
        oldWord = U32(weapon, 36);
        KEEP(oldWord);
        updated |= 0xffffU;
        updated = oldWord & updated;
        KEEP(updated);
        oldWord = (((oldWord >> 16) & 31) - 1) & 31;
        KEEP(oldWord);
        updated |= oldWord << 16;
        U32(weapon, 36) = updated;
        KEEP(updated);
        updated = (updated >> 16) & 31;
        KEEP(updated);
        if ((int32_t)updated > 0)
            goto fire;
    }
    {
        scratch = WeaponGetFireRate(KIND());
        weapon[56] = scratch + (((rand() & 31) + 20) >> gLevData2[20]);
        U32(state, 0) &= ~0x1000000U;
    }
fire:
    WeaponSubRound(npc, 0);
    {
        int32_t result = npcShotResult(npc, 0, 0);
        register int32_t first __asm__("$4") = 1, second __asm__("$5") = 2;
        register uint32_t third __asm__("$6") = 0xffff, fourth __asm__("$7") = 0xffff;
        register uint32_t messageBase __asm__("$3") = 0xf0000;
        register uint32_t messageObject __asm__("$8");
        __asm__("" : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                : "0"(first), "1"(second), "2"(third), "3"(fourth));
        messageObject = U16(npc, 2);
        KEEP(messageObject);
        scratch = result;
        KEEP(scratch);
        /* Stage the trailing message arguments in the original outgoing slots. */
        __asm__ volatile ("sw $0,20($29)" : : : "memory");
        frame.messageTail[0] = 0;
        frame.messageTail[1] = 0;
        __asm__ volatile ("" : "=r"(messageObject), "=r"(messageBase)
                         : "0"(messageObject), "1"(messageBase) : "memory");
        messageObject |= messageBase;
        npcPost(first, second, third, fourth, messageObject);
    }
    CASRequestAction(S16(npc, 2), 22);
    EGSAnimGunFlash2(PTR(npc, 8), 2, npcWeaponInfo[kind].flash);
    npcUpdateShot();
    if (scratch) {
        uint8_t *target = (uint8_t *)gGobjArray[S16(PTR(npc, 20), 0)];
        register int32_t value __asm__("$2");
        register int32_t field __asm__("$3");
        register int32_t sentinel __asm__("$2");
        register int32_t packedDamage __asm__("$7");
        register int32_t near __asm__("$2");
        int32_t id;
        if (range > 1920)
            range = 1920;
        {
            register int32_t damageKindReg __asm__("$3");
            if (npc == gPlayerInfo || npc == gPlayer2Info) {
                register uint8_t *playerData __asm__("$2") = PTR(npc, 32);
                register int32_t playerRange __asm__("$21") = range;
                KEEP(playerData);
                damageKindReg = U32(playerData, 204);
                __asm__("" : "=r"(damageKindReg), "=r"(playerRange)
                        : "0"(damageKindReg), "1"(playerRange));
                near = playerRange <= 960;
            } else {
                register int32_t objectIndex __asm__("$3") = S16(npc, 2);
                KEEP(objectIndex);
                value = ((ObjectInfo *)gameObjectsInfo)[objectIndex].weapon;
                KEEP(value);
                damageKindReg = value & 63;
                KEEP(damageKindReg);
                near = range <= 960;
            }
            damageKind = damageKindReg;
            KEEP(near);
        }
        if (near) {
            value = npcWeaponInfo[damageKind].packed >> 6;
            KEEP(value);
            field = value & 1023;
            sentinel = 1022;
            __asm__("" : "=r"(field), "=r"(sentinel) : "0"(field), "1"(sentinel));
            if (field == sentinel)
                goto universal;
            value = field;
            KEEP(value);
            packedDamage = value << 16;
            goto damage;
        } else {
            value = U16((uint8_t *)&npcWeaponInfo[damageKind], 6);
            KEEP(value);
            field = value & 1023;
            sentinel = 1022;
            __asm__("" : "=r"(field), "=r"(sentinel) : "0"(field), "1"(sentinel));
            if (field != sentinel) {
                value = field;
                goto pack;
            }
        }
universal:
        value = -2;
pack:
        packedDamage = (uint32_t)value << 16;
damage:
        __asm__ volatile ("sra %0,%0,16" : "=r"(packedDamage) : "0"(packedDamage) : "memory");
        id = S16(npc, 2);
        DamageGOBJ(id, id, S16(target, 2), packedDamage, npcWeaponInfo[((ObjectInfo *)gameObjectsInfo)[id].weapon & 63].damage);
    }
#undef KIND
#undef INFO
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}
