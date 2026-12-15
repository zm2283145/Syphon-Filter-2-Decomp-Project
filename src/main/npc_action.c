#include "sf/recovered.h"

int32_t NPCKill(int32_t actorId, int32_t otherId, int32_t trajectory)
{
    typedef struct {
        int16_t x, y, z;
        uint16_t flags;
        int8_t links[3], pad;
    } PathPoint;
    typedef struct {
        uint32_t flags, unused, damage;
        uint8_t pad[24];
    } WeaponInfo;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, PathPoint **);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern int32_t npcFindPathPointLink(PathPoint *, int32_t, uint32_t, uint32_t);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int32_t, int32_t, int32_t);
    extern void PhysicsCalculateInitialVelocityForTrajectory(uint8_t *, Vec *, int32_t, int32_t, int32_t);
    extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void NPCShortScream(int32_t, int32_t);
    extern PathPoint *pathInfo;
    extern WeaponInfo gWeaponInfo[];
    extern int16_t gTaserGobjID, aimID;
    register int32_t actor __asm__("$23") = actorId;
    register int32_t other __asm__("$16") = otherId;
    int32_t input = trajectory;
    register uint8_t *npc __asm__("$18");
    register uint8_t *ai __asm__("$21");
    register int32_t result __asm__("$22");
    struct {
        int32_t pathMode, pad;
        Vec first, self, difference, test;
        int32_t distance[2];
        Vec selected;
    } frame;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define S16(base, off) (*(int16_t *)((base) + (off)))
#define READ_S16(base, off) ({ int32_t value; __asm__ volatile ("lh %0,%1" : "=r"(value) : "m"(S16(base, off))); value; })
#define U16(base, off) (*(uint16_t *)((base) + (off)))
#define U32(base, off) (*(uint32_t *)((base) + (off)))
#define NPC(index) ((uint8_t *)gGobjArray[(index)])
#define MOTION(npc) PTR(npc, 12)
#define WEAPON(npc) PTR(PTR(npc, 28), 8)
#define OBJECT(npc) (gameObjectsInfo + 76 * S16(npc, 2))
#define READ_POINT(dest, link, earlyActor) do { \
    register uint32_t offset __asm__("$2") = (uint32_t)(link) * 3; \
    register PathPoint *base __asm__("$3") = pathInfo; \
    register PathPoint *point __asm__("$2"); \
    register int32_t coordinate __asm__("$3"); \
    register int32_t z __asm__("$2"); \
    __asm__("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base)); \
    offset <<= 2; \
    __asm__ volatile ("addu %0,%1,%2" : "=r"(point) : "r"(offset), "r"(base)); \
    coordinate = point->x; \
    KEEP(coordinate); \
    (dest).x = coordinate; \
    coordinate = point->y; \
    KEEP(coordinate); \
    if (earlyActor) { \
        callActor = npc; \
        KEEP(callActor); \
    } \
    (dest).y = coordinate; \
    z = point->z; \
    KEEP(z); \
    if (earlyActor) { \
        callLink = (link); \
        KEEP(callLink); \
    } else { \
        callActor = npc; \
        KEEP(callActor); \
    } \
    (dest).z = z; \
} while (0)
#define PREP_TARGET() do { \
    register int32_t ownIndex __asm__("$3") = READ_S16(npc, 2); \
    register uintptr_t offset __asm__("$2"); \
    base = gameObjectsInfo; \
    __asm__("" : "=r"(ownIndex), "=r"(base) : "0"(ownIndex), "1"(base)); \
    offset = 76 * ownIndex; \
    KEEP(offset); \
    __asm__ volatile ("addu %0,%1,%2" : "=r"(object) : "r"(offset), "r"(base)); \
    target = U32(object, 48); \
    KEEP(target); \
} while (0)
#define VALID_TARGET() ({ \
    register int32_t index __asm__("$3") = READ_S16(targetNpc, 2); \
    register uintptr_t offset __asm__("$2"); \
    register uint8_t *info __asm__("$2"); \
    register int32_t kind __asm__("$3"); \
    register int32_t expected __asm__("$2"); \
    __asm__("" : "=r"(index), "=r"(base) : "0"(index), "1"(base)); \
    offset = 76 * index; \
    KEEP(offset); \
    __asm__ volatile ("addu %0,%1,%2" : "=r"(info) : "r"(offset), "r"(base)); \
    kind = info[42]; \
    KEEP(kind); \
    expected = 43; \
    __asm__("" : "=r"(kind), "=r"(expected) : "0"(kind), "1"(expected)); \
    kind == expected; \
})
#define DAMAGE_TARGET(updateResult) do { \
    register uint32_t weaponIndex __asm__("$3") = U16(object, 36) & 63; \
    register uint32_t word __asm__("$2"); \
    register int32_t field __asm__("$7"); \
    register int32_t packed __asm__("$2"); \
    register int32_t sentinel __asm__("$2"); \
    register int32_t id __asm__("$4"), hit __asm__("$6"); \
    KEEP(weaponIndex); \
    word = gWeaponInfo[weaponIndex].damage; \
    KEEP(word); \
    word >>= 6; \
    KEEP(word); \
    field = word & 1023; \
    KEEP(field); \
    sentinel = 1022; \
    __asm__("" : "=r"(field), "=r"(sentinel) : "0"(field), "1"(sentinel)); \
    if (field != sentinel) \
        packed = field; \
    else \
        packed = -2; \
    KEEP(packed); \
    field = (uint32_t)packed << 16; \
    __asm__ volatile ("sra %0,%0,16" : "=r"(field) : "0"(field)); \
    if (updateResult) \
        result = 18; \
    id = READ_S16(npc, 2); \
    KEEP(id); \
    hit = READ_S16(targetNpc, 2); \
    __asm__("" : "=r"(id), "=r"(hit) : "0"(id), "1"(hit)); \
    DamageGOBJ(id, id, hit, field, 2194); \
} while (0)
/* The retail copy includes the fourth stack word, outside the XYZ payload. */
#define COPY_POSITION(offset) do { \
    register int32_t x __asm__("$2") = frame.self.x; \
    register int32_t y __asm__("$3") = frame.self.y; \
    register int32_t z __asm__("$5") = frame.self.z; \
    register int32_t pad __asm__("$6"); \
    __asm__ volatile ("lw %0,%1" : "=r"(pad) : "m"(frame.self.pad), "r"(x), "r"(y), "r"(z)); \
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad) : "0"(x), "1"(y), "2"(z), "3"(pad)); \
    U32(movement, (offset) + 0) = x; \
    U32(movement, (offset) + 4) = y; \
    U32(movement, (offset) + 8) = z; \
    U32(movement, (offset) + 12) = pad; \
} while (0)
    KEEP(actor);
    KEEP(other);
    KEEP(input);
    npc = NPC(actor);
    ai = PTR(npc, 28);
    KEEP(ai);
    LevelGetPathInfo(S16(npc, 2), &frame.pathMode, &pathInfo);
    NPCSoundGobj(3, actor, 0, 640);
    NPCSetLOSFirstSeen(npc, 0);
    npc[39] &= ~1;
    CASRequestAction(S16(npc, 2), 45);
    result = 0;
    if (U32(WEAPON(npc), 36) & 0x001f0000U) {
        if ((gWeaponInfo[U16(OBJECT(npc), 36) & 63].flags & 7) &&
            S16(PTR(npc, 24), 14) != 89 && S16(PTR(npc, 24), 14) != 18) {
            register int32_t invalid __asm__("$2") = -1;
            register uint8_t *aim __asm__("$3");
            KEEP(invalid);
            aim = PTR(npc, 20);
            KEEP(aim);
            S16(aim, 0) = invalid;
            {
                register uint8_t *state __asm__("$2") = PTR(npc, 28);
                register uint8_t *weapon __asm__("$4");
                register uint32_t mask __asm__("$2");
                register uint32_t flags __asm__("$3");
                KEEP(state);
                weapon = PTR(state, 8);
                KEEP(weapon);
                mask = 0xffe70000U;
                KEEP(mask);
                flags = U32(weapon, 36);
                KEEP(flags);
                mask |= 0xffff;
                U32(weapon, 36) = mask & flags;
            }
            U32(ai, 0) |= 0x01000000U;
        } else {
            U32(WEAPON(npc), 36) &= ~0x001f0000U;
        }
    }
    if (!(U32(MOTION(npc), 340) & 0x00040000U))
        goto cleanup;

    {
        register uint32_t pathType __asm__("$2") = (pathInfo[ai[18]].flags & 0xf00) >> 8;
        KEEP(pathType);
        if (pathType != 7)
            goto find_away;
    }
    {
        register int32_t callLink __asm__("$6") = npcFindPathPointLink(pathInfo, ai[18], 128, 128);
        register uint8_t *callActor __asm__("$4");
        register int32_t target __asm__("$2");
        register uint8_t *targetNpc __asm__("$5");
        register uint8_t *object __asm__("$6");
        register uint8_t *base __asm__("$4");
        KEEP(callLink);
        if (callLink < 0)
            goto cleanup;
        READ_POINT(frame.first, callLink, 0);
        npcMovementGobjSetPathEndPoints(callActor, ai[18], callLink, 0);
        frame.first.y += 64;
        PhysicsCalculateInitialVelocityForTrajectory(MOTION(npc), (Vec *)&frame.first, 1351, 170, input);
        frame.first.y -= 64;
        S16(MOTION(npc), 262) = frame.first.y;
        PREP_TARGET();
        result = 16;
        if (target >= 0) {
            targetNpc = NPC(target);
            KEEP(targetNpc);
            if (targetNpc && VALID_TARGET()) {
                DAMAGE_TARGET(1);
            }
        }
        if (result == 16 && S16(npc, 2) != gTaserGobjID &&
            pathInfo[ai[18]].y - frame.first.y > 320)
            NPCShortScream(S16(npc, 2), 2);
        U32(WEAPON(npc), 36) |= 0x400000;
        goto moving;
    }
find_away:
    {
        register int32_t selected __asm__("$19");
        register int32_t bestDistance __asm__("$20");
        register int32_t index __asm__("$17");
        register uint8_t *model __asm__("$2");
        register uintptr_t otherOffset __asm__("$3");
        register uint8_t **npcs __asm__("$2");
        register uint8_t **slot __asm__("$3");
        register int32_t otherX __asm__("$7"), otherY __asm__("$3"), otherZ __asm__("$8");
        register uint32_t *difference __asm__("$4"), *normal __asm__("$5");
        if (other < 0)
            goto cleanup;
        otherOffset = (uint32_t)other << 2;
        npcs = (uint8_t **)gGobjArray;
        __asm__ volatile ("addu %0,%1,%2" : "=r"(slot) : "r"(otherOffset), "r"(npcs));
        KEEP(slot);
        model = PTR(*slot, 8);
        if (!model)
            goto cleanup;
        selected = -1;
        KEEP(selected);
        {
            register uint8_t *joint __asm__("$2") = PTR(model, 12);
            KEEP(joint);
            otherX = U32(joint, 20);
            KEEP(otherX);
            frame.first.x = otherX;
            otherY = U32(joint, 24);
            KEEP(otherY);
            *(volatile int32_t *)&frame.first.y = otherY;
            otherZ = U32(joint, 28);
            KEEP(otherZ);
            otherY = -otherY;
            frame.first.y = otherY;
            frame.first.z = otherZ;
        }
        {
            register uint8_t *npcModel __asm__("$2") = PTR(npc, 8);
            register uint8_t *joint __asm__("$6");
            register int32_t ownX __asm__("$9"), ownY __asm__("$2"), ownZ __asm__("$6");
            KEEP(npcModel);
            bestDistance = 0;
            KEEP(bestDistance);
            joint = PTR(npcModel, 12);
            KEEP(joint);
            difference = (uint32_t *)&frame.difference;
            KEEP(difference);
            ownX = U32(joint, 20);
            KEEP(ownX);
            normal = difference;
            KEEP(normal);
            frame.self.x = ownX;
            ownY = U32(joint, 24);
            KEEP(ownY);
            otherX -= ownX;
            KEEP(otherX);
            *(volatile int32_t *)&frame.self.y = ownY;
            ownY = -ownY;
            KEEP(ownY);
            ownZ = U32(joint, 28);
            KEEP(ownZ);
            otherY -= ownY;
            KEEP(otherY);
            frame.self.y = ownY;
            frame.difference.x = otherX;
            *(volatile int32_t *)&frame.difference.y = otherY;
            frame.difference.y = 0;
            __asm__ volatile ("" : : : "memory");
            otherZ -= ownZ;
            KEEP(otherZ);
            frame.self.z = ownZ;
            frame.difference.z = otherZ;
        }
        GTEMath_VectorNormal(difference, normal);
        index = 0;
        frame.first.x += frame.difference.x;
        frame.first.y += frame.difference.y;
        frame.first.z += frame.difference.z;
        do {
            register int32_t nodeIndex __asm__("$3") = ai[18];
            register PathPoint *points __asm__("$3");
            register PathPoint *node __asm__("$2");
            register uintptr_t offset __asm__("$2");
            register PathPoint *point __asm__("$6");
            register uint8_t *linkAddress __asm__("$2");
            uint32_t type;
            KEEP(nodeIndex);
            offset = 3 * nodeIndex;
            KEEP(offset);
            __asm__ volatile ("lw %0,%1" : "=r"(points) : "m"(pathInfo), "r"(offset));
            offset <<= 2;
            __asm__ volatile ("addu %0,%1,%2" : "=r"(node) : "r"(offset), "r"(points));
            __asm__ volatile ("addu %0,%1,%2" : "=r"(linkAddress) : "r"(index), "r"(node));
            other = (int8_t)linkAddress[8];
            KEEP(other);
            if (other == index || other < 0)
                continue;
            offset = 12 * other;
            KEEP(offset);
            __asm__ volatile ("addu %0,%1,%2" : "=r"(point) : "r"(offset), "r"(points));
            type = (point->flags & 0xf00) >> 8;
            KEEP(type);
            if (type != 1 || (point->flags & 15) != 1)
                continue;
            {
                register int32_t *from __asm__("$4") = &frame.first.x;
                register int32_t *to __asm__("$5");
                register int32_t *distance __asm__("$6");
                register int32_t coordinate __asm__("$2"), z __asm__("$3");
                KEEP(from);
                coordinate = point->x;
                KEEP(coordinate);
                frame.test.x = coordinate;
                coordinate = point->y;
                KEEP(coordinate);
                to = &frame.test.x;
                KEEP(to);
                *(volatile int32_t *)&frame.test.y = coordinate;
                __asm__ volatile ("lh %0,%1" : "=r"(z) : "m"(point->z) : "memory");
                __asm__ volatile ("lw %0,%1" : "=r"(coordinate) : "m"(frame.first.y), "r"(z));
                distance = frame.distance;
                KEEP(distance);
                frame.test.y = coordinate;
                frame.test.z = z;
                EGSGeometry_GetFuzzyDistancePoint2Point(from, to, distance);
            }
            if (bestDistance < frame.distance[0]) {
                selected = other;
                bestDistance = frame.distance[0];
            }
        } while (++index < 3);

        if (selected >= 0) {
            register uint8_t *targetNpc __asm__("$5");
            register uint8_t *object __asm__("$6");
            register uint8_t *base __asm__("$4");
            register int32_t target __asm__("$2");
            register uint8_t *callActor __asm__("$4");
            register int32_t callLink __asm__("$6");
            READ_POINT(frame.selected, selected, 1);
            npcMovementGobjSetPathEndPoints(callActor, ai[18], callLink, 0);
            frame.selected.y += 64;
            PhysicsCalculateInitialVelocityForTrajectory(MOTION(npc), &frame.selected, 1351, 170, input);
            frame.selected.y -= 64;
            PREP_TARGET();
            result = 18;
            if (target < 0)
                goto moving;
            targetNpc = NPC(target);
            KEEP(targetNpc);
            if (!targetNpc || !VALID_TARGET())
                goto moving;
            DAMAGE_TARGET(0);
        } else {
            uint8_t *movement;
            if (MOTION(npc)[258] == 3)
                goto cleanup;
            frame.self.y = pathInfo[ai[18]].y;
            movement = PTR(MOTION(npc), 344);
            U32(movement, 64) = (U32(movement, 64) | 64) & ~128U;
            COPY_POSITION(68);
            COPY_POSITION(84);
        }
    }
moving:
    MOTION(npc)[258] = 3;
cleanup:
    if (U32(ai, 0) & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)npc);
        U32(ai, 0) &= ~0x8000U;
    }
    if (actor == aimID)
        aimID = -1;
    return result;
#undef COPY_POSITION
#undef DAMAGE_TARGET
#undef VALID_TARGET
#undef PREP_TARGET
#undef READ_POINT
#undef OBJECT
#undef WEAPON
#undef MOTION
#undef NPC
#undef U32
#undef U16
#undef READ_S16
#undef S16
#undef PTR
#undef KEEP
}

void NPCDoDamage(uint8_t *npc)
{
    extern int16_t msggameDamageSenderID;
    extern int32_t gLevelGameObjCount;
    extern int32_t npcPos[4];
    extern uint8_t gPlayerInfo[];
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void NPCDamaged(int32_t npc, int32_t sender);
    extern void NPCRecordPlayerSighting(uint8_t *npc);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t reason);
    extern void CASRequestAction(int16_t index, int32_t action);
    extern void SysPlaySong(int32_t bank, int32_t sound, uint8_t *gobj, int32_t *position);
    uint8_t *ai;
    uint8_t *pos;
    int16_t hits;
    int32_t maxHits;

    maxHits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 6);
    ai = *(uint8_t **)(npc + 0x1c);
    if (maxHits < 100) {
        maxHits = 100;
    }
    NPCSoundGobj(3, msggameDamageSenderID, 0,
                 *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8) * 64000 / maxHits + 0x280);
    hits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8);
    if (hits > 0 && hits != -2) {
        if (msggameDamageSenderID >= 0 && msggameDamageSenderID < gLevelGameObjCount) {
            NPCDamaged(*(int16_t *)(npc + 2), msggameDamageSenderID);
        }
        pos = *(uint8_t **)(*(uint8_t **)(npc + 8) + 0xc);
        npcPos[0] = *(int32_t *)(pos + 0x14);
        npcPos[1] = *(int32_t *)(pos + 0x18);
        npcPos[2] = *(int32_t *)(pos + 0x1c);
        npcPos[1] = -npcPos[1];
        NPCRecordPlayerSighting(npc);
        NPCSetAwarenessLevel(npc, 2, 3);
        if (*(int16_t *)(*(uint8_t **)(npc + 0x18) + 0xc) != 0 && !(*(uint32_t *)ai & 1)
            && !(*(uint32_t *)(ai + 4) & 0x400)) {
            if (ai[0x13] > 0x28) {
                ai[0x13] -= 0x14;
            }
            *(uint32_t *)ai |= 0x10000;
            ai[0x17] = 0x28;
            if (ai[0x16] == 0 && (*(uint32_t *)(gPlayerInfo + 0x20c) & 0x14d2)) {
                if (!(*(uint32_t *)ai & 0x4000)) {
                    CASRequestAction(*(int16_t *)(npc + 2), 0xb);
                    *(uint32_t *)ai |= 0x4000;
                }
                ai[0x16] = 0xff;
                ai[0x17] = 0xff;
            }
        }
        SysPlaySong(2, rand() % 5 + 0x25, npc, 0);
    } else if (!(**(uint32_t **)(npc + 0x1c) & 4)) {
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(npc + 2) | 0x70000, 0, 0, 0);
    }
}

/* NPCDoAction: per-frame NPC action update. Retail places it directly after the matched NPCDoDamage (0x80081EBC, 696 bytes), as in the January SYPHON.MAP. The two scratchpad calls use SF_SCRATCHPAD_ASM_CALL1. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    typedef struct { uint8_t r, g, b; } C3;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern uint8_t tbl[] __asm__("D_801150A0");
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCProcessShortScream(int32_t);
    extern void func_8007ED60(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void sf_shadow_set_color(uint8_t *, C3 *, int32_t);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCProcessShortScream(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_ASM_CALL1(func_8007ED60, gobj);
            SF_SCRATCHPAD_ASM_CALL1(NPCAim, gobj);
        } else if (*(uint32_t *)(npc + 0xc) & 0x2000) {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (!(*(uint32_t *)(ai + 0x24) & 0x400000) && (*(int16_t **)(gobj + 0x18))[7] != 0x59
                && !(*(uint32_t *)npc & 4)) {
                if (*(uint16_t *)(gobj + 2) & 4) {
                    *(int16_t *)(ai + 0x2e) = -1;
                }
                if (*(int16_t *)(ai + 0x2e) >= 0) {
                    int32_t flag = 0;
                    int32_t a = (rcos(*(int16_t *)(ai + 0x2e)) + 0x1000) >> 5;
                    C3 col;
                    if (a >= 0xff) a = 0xff;
                    if (*(int16_t *)(ai + 0x2e) < 0xfc0) {
                        if (*(int16_t *)(ai + 0x2e) < 0x801) {
                            col.r = a;
                            flag = 1;
                            *(int16_t *)(ai + 0x2e) += 0x80;
                        } else {
                            col.r = 0;
                            *(int16_t *)(ai + 0x2e) += 0x40;
                            a = a * tbl[*(uint16_t *)(gobj + 2) & 3] >> 8;
                        }
                        col.g = col.b = a;
                        sf_shadow_set_color(gobj, &col, flag);
                    }
                }
            }
        }
        if (*(uint32_t *)npc & 2) {
            NPCPutFireOnNPCMove(*(int16_t *)(gobj + 2));
        }
        {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (ai[0x37] < 0xff) ai[0x37]++;
        }
    }
}

void NPCObjDispatch(uint8_t *message)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t x, y, z;
        uint8_t pad[6];
    } PathPoint;
    extern void NPCDoAction(uint8_t *);
    extern void NPCDoDamage(uint8_t *);
    extern void NPCDispatchInit(uint8_t *);
    extern void NPCSetHearSound(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysStopGobjXA(int32_t);
    extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, PathPoint **);
    extern void npcFramePosition(uint8_t *, int32_t, Vec *) __asm__("EGSFrameSetPosition");
    extern void npcFrameUpdate(uint8_t *) __asm__("EGSFrameUpdateHierarchy");
    extern void (*sf_npc_hook_first)(uint8_t *), (*sf_npc_hook_third)(uint8_t *);
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *generatorInfo;
    extern uint8_t gMultiPlayerFlag, npcDeathfallScreamFlag, NPCNumActive;
    extern int16_t msggameDamageSenderID, generatorSlotID;
    extern uint32_t genData[];
    extern PathPoint *pathInfo;
    register uint8_t *msg __asm__("$18") = message;
    register uint8_t *npc __asm__("$17");
    register uint8_t *ai __asm__("$16");
    register int32_t id __asm__("$19"), argument __asm__("$20");
    register uint32_t flags __asm__("$2"), mask __asm__("$3");
    register uint32_t topic __asm__("$4"), validTopic __asm__("$2");
    static void *const handlers[39] = {
        &&init, &&done, &&deactivate, &&activate, &&done, &&done, &&done, &&action,
        &&done, &&done, &&damage, &&done, &&done, &&done, &&done, &&done, &&done, &&done,
        &&done, &&done, &&done, &&done, &&sound, &&done, &&done, &&done, &&done, &&done,
        &&stopXa, &&done, &&done, &&done, &&done, &&done, &&done, &&done, &&done, &&saveState, &&restoreState
    };
    struct {
        int32_t tempMode;
        PathPoint *tempPath;
        Vec first, second;
        int32_t pathMode;
        int32_t reserved[3];
    } frame;

#define KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define S16(base, off) (*(int16_t *)((base) + (off)))
#define U16(base, off) (*(uint16_t *)((base) + (off)))
#define U32(base, off) (*(uint32_t *)((base) + (off)))
#define MOTION PTR(npc, 12)
#define WEAPON PTR(PTR(npc, 28), 8)
#define COPY_VEC(dst, src) do { \
    register int32_t x __asm__("$2") = (src).x; \
    register int32_t y __asm__("$3") = (src).y; \
    register int32_t z __asm__("$5") = (src).z; \
    register int32_t pad __asm__("$6") = (src).pad; \
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad) : "0"(x), "1"(y), "2"(z), "3"(pad)); \
    (dst).x = x; \
    (dst).y = y; \
    (dst).z = z; \
    (dst).pad = pad; \
} while (0)
#define FALL_POSITION(vec) do { \
    register Vec *source __asm__("$2") = (Vec *)MOTION; \
    register int32_t y __asm__("$4"), x __asm__("$3"); \
    register int32_t z __asm__("$5"), pad __asm__("$6"); \
    register int32_t height __asm__("$2"); \
    register uint8_t *work __asm__("$4"); \
    KEEP(source); \
    x = source->x; \
    y = source->y; \
    z = source->z; \
    pad = source->pad; \
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad) : "0"(x), "1"(y), "2"(z), "3"(pad)); \
    (vec).x = x; \
    (vec).y = y; \
    (vec).z = z; \
    (vec).pad = pad; \
    __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(height) : "m"((vec).y)); \
    (vec).y = height - 16; \
    work = PTR(MOTION, 344); \
    KEEP(work); \
    U32(work, 64) = (U32(work, 64) | 64) & ~128U; \
    COPY_VEC(*(Vec *)(work + 68), vec); \
    COPY_VEC(*(Vec *)(work + 84), vec); \
} while (0)
/* The activation callbacks temporarily run on the PS1 scratchpad stack. */
#define ACTIVATE_ON_SCRATCHPAD(name) \
    __asm__ volatile (".set\tnoreorder\n\t.set\tnoat\n\t" \
                      "lui $1,0x1f80\n\tsw $29,1020($1)\n\t" \
                      "lui $29,0x1f80\n\tori $29,$29,0x3dc\n\t" \
                      "move $4,%0\n\tjal " name "\n\tnop\n\t" \
                      "lui $29,0x1f80\n\tlw $29,1020($29)\n\t" \
                      ".set\tat\n\t.set\treorder" \
                      : : "r"(id) \
                      : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", \
                        "$12", "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory")
    KEEP(msg);
    {
        register uint32_t index __asm__("$2") = U32(msg, 8);
        register SfAddress *objects __asm__("$3") = gGobjArray;
        register SfAddress *entry __asm__("$2");
        __asm__("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
        topic = U16(msg, 0);
        KEEP(topic);
        index <<= 2;
        __asm__ volatile ("addu %0,%1,%2" : "=r"(entry) : "r"(index), "r"(objects));
        topic -= 2;
        KEEP(topic);
        npc = (uint8_t *)*entry;
        KEEP(npc);
    }
    validTopic = topic < 39;
    KEEP(validTopic);
    ai = PTR(npc, 28);
    id = S16(npc, 2);
    KEEP(ai);
    KEEP(id);

    if (!validTopic)
        goto done;
    {
        register uint32_t displacement __asm__("$2") = topic * sizeof(handlers[0]);
        register void *handler __asm__("$2");
        __asm__ volatile ("lw %0,%2(%1)" : "=r"(handler) : "r"(displacement), "i"(&handlers[0]));
        goto *handler;
    }
    do {
action:
        if (!(npc[39] & 2)) {
            if ((U32(ai, 4) & 0x40000) && sf_npc_hook_first)
                sf_npc_hook_first(npc);
            NPCDoAction(npc);
        }
        flags = U32(ai, 0);
        mask = ~0x4000U;
        goto clear_flag;
damage:
        {
            register uint32_t sender __asm__("$2");
            __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(sender) : "m"(U32(msg, 4)));
            msggameDamageSenderID = sender;
        }
        if ((U32(ai, 4) & 0x40000) && sf_npc_hook_third)
            sf_npc_hook_third(npc);
        NPCDoDamage(npc);
        break;
sound:
        {
            register uint32_t original __asm__("$3") = U32(ai, 0);
            register uint8_t *player __asm__("$2");
            register int32_t sender __asm__("$4");
            register int32_t playerId __asm__("$2");
            KEEP(original);
            if (!(original & 0x80))
                break;
            player = gPlayerInfo;
            KEEP(player);
            sender = U32(msg, 4);
            KEEP(sender);
            playerId = S16(player, 2);
            KEEP(playerId);
            argument = U32(msg, 12);
            KEEP(argument);
            if (sender == playerId ||
                (gMultiPlayerFlag && sender == S16(gPlayer2Info, 2))) {
                register uint32_t updated __asm__("$2");
                if (original & 1)
                    break;
                if (argument == 1) {
                    updated = original | 0x04000000;
                    KEEP(updated);
                    U32(ai, 0) = updated;
                }
                if (U32(ai, 4) & 0x00200000) {
                    register int32_t state __asm__("$2") = (U32(WEAPON, 36) >> 4) & 15;
                    KEEP(state);
                    if (state >= 4)
                        break;
                }
                NPCSetHearSound(npc, 5);
                break;
            }
            if ((int32_t)U32(msg, 4) == id && (U32(ai, 4) & 0x400)) {
                if (argument != 666) {
                    LevelGetPathInfo(id, &frame.tempMode, &frame.tempPath);
                    ai[18] = argument;
                    U32(PTR(npc, 28), 0) |= 0x20800000;
                    U32(PTR(npc, 28), 0) &= 0xe7fcffff;
                    npcCrouchRelease(npc);
                    PTR(npc, 28)[21] = 255;
                    U32(ai, 4) &= ~0x400U;
                    CASRequestAction(id, 115);
                } else {
                    MOTION[258] = 3;
                    FALL_POSITION(frame.first);
                }
                if (PTR(npc, 16)[12] == 6 || argument == 666)
                    CASRequestAction(id, 89);
            } else if (argument == 666 && MOTION[258] == 5) {
                MOTION[258] = 3;
                FALL_POSITION(frame.second);
                if (!(U32(WEAPON, 36) & 0x400000))
                    SysPlaySong(0, 8, npc, 0);
            }
        }
        break;
deactivate:
        ACTIVATE_ON_SCRATCHPAD("NPCDeactivate");
        break;
activate:
        ACTIVATE_ON_SCRATCHPAD("NPCActivate");
        break;
stopXa:
        if ((U32(ai, 0) & 0x80) && (int32_t)U32(ai, 4) < 0 && (U32(ai, 0) & 2)) {
            register uint32_t nextMask __asm__("$3"), next __asm__("$2");
            SysStopGobjXA(S16(npc, 2));
            nextMask = 0x7fff0000;
            KEEP(nextMask);
            next = U32(ai, 4);
            KEEP(next);
            nextMask |= 0xffff;
            KEEP(nextMask);
            __asm__ volatile ("" : : "r"(nextMask) : "memory");
            npcDeathfallScreamFlag = 0;
            __asm__ volatile ("and %0,%0,%1" : "=r"(next) : "r"(nextMask), "0"(next) : "memory");
            U32(ai, 4) = next;
        }
        U32(ai, 12) |= 0x2000;
        break;
saveState:
        {
            int32_t health = S16(PTR(npc, 24), 8);
            register uint32_t state __asm__("$4");
            if (health <= 0 && health != -2)
                break;
            if (ai[18] == 255) {
                if (!(U32(ai, 0) & ~0x200U) && !(U32(ai, 4) & 0xfffe7fff))
                    break;
                ai[18] = 0;
            }
            U32(ai, 0) &= ~16U;
            if (S16(PTR(npc, 24), 8) == -2)
                U32(ai, 4) |= 0x40000000;
            flags = U32(ai, 0);
            KEEP(flags);
            state = flags | 8;
            KEEP(state);
            U32(ai, 0) = state;
            if (state & 4) {
                if (state & 0x80) {
                    register int32_t slot __asm__("$3") = generatorSlotID;
                    register uint8_t *save __asm__("$2");
                    register uint8_t *out __asm__("$4");
                    KEEP(slot);
                    save = PTR(msg, 12);
                    KEEP(save);
                    slot = id - slot;
                    KEEP(slot);
                    U32(save, 0) = state;
                    out = PTR(msg, 12);
                    KEEP(out);
                    U32(out, 4) = U32(ai, 4);
                    out = PTR(msg, 12);
                    KEEP(out);
                    U32(out, 8) = genData[slot];
                    U32(PTR(msg, 12), 12) = ((U32(ai, 12) >> 4) & 3) | ((uint32_t)ai[18] << 8);
                } else {
                    S16(PTR(npc, 24), 8) = -1;
                }
            } else {
                register uint8_t *save __asm__("$4");
                register uint32_t packed __asm__("$3");
                register uint32_t base0 __asm__("$2"), base1 __asm__("$3");
                register uint32_t newState __asm__("$3") = state & ~32U;
                register uint32_t lowMask __asm__("$5") = ~0x000f0000U;
                register uint32_t highMask __asm__("$6") = ~0x00300000U;
                register uint32_t pathMode __asm__("$2"), prior __asm__("$3");
                KEEP(newState);
                __asm__("" : "=r"(lowMask), "=r"(highMask) : "0"(lowMask), "1"(highMask));
                flags = npc[39];
                KEEP(flags);
                save = PTR(msg, 12);
                KEEP(save);
                newState |= (flags & 1) << 5;
                U32(ai, 0) = newState;
                __asm__ volatile ("" : : : "memory");
                base0 = U32(ai, 0);
                base1 = U32(ai, 4);
                __asm__("" : "=r"(base0), "=r"(base1) : "0"(base0), "1"(base1));
                __asm__ volatile ("sw %2,%0\n\tsw %3,%1"
                                  : "=m"(U32(save, 0)), "=m"(U32(save, 4))
                                  : "r"(base0), "r"(base1));
                prior = U32(save, 8);
                pathMode = U32(ai, 12);
                __asm__("" : "=r"(prior), "=r"(pathMode) : "0"(prior), "1"(pathMode));
                packed = (prior & lowMask) | ((pathMode & 15) << 16);
                U32(save, 8) = packed;
                pathMode = (U32(ai, 12) >> 4) & 3;
                KEEP(pathMode);
                U32(save, 8) = (packed & highMask) | (pathMode << 20);
                U16(save, 8) = U16(ai, 16);
                save[11] = ai[18];
                save[12] = ai[20];
                save[13] = ai[21];
                save[14] = ai[22];
                save[15] = ai[23];
            }
            flags = U32(ai, 0);
            mask = ~8U;
            goto clear_flag;
        }
restoreState:
        {
            uint32_t state = U32(PTR(msg, 12), 0);
            register uint8_t *saved __asm__("$4");
            if (!state)
                goto restore_missing;
            if (!(state & 8))
                break;
            if (state & 16)
                npc[0] |= 32;
            else
                npc[0] &= ~32;
            if ((state & 4) && id >= 0) {
                register uint8_t *args __asm__("$3") = PTR(msg, 12);
                register uint32_t gen __asm__("$4"), genLimit __asm__("$2") = 255;
                register uint32_t clearMode __asm__("$4"), mode __asm__("$3");
                register uint32_t savedMode __asm__("$2"), savedFlags __asm__("$4");
                KEEP(genLimit);
                KEEP(args);
                gen = args[8];
                KEEP(gen);
                argument = U32(args, 12);
                if (gen == genLimit || !NPCCreateGenerator(generatorInfo + 16 * gen, id, args[9], args[10]))
                    goto update_path;
                clearMode = ~0x30U;
                KEEP(clearMode);
                savedMode = (uintptr_t)PTR(msg, 12);
                mode = U32(ai, 12);
                __asm__("" : "=r"(savedMode), "=r"(mode) : "0"(savedMode), "1"(mode));
                savedMode = U32((uint8_t *)savedMode, 0);
                KEEP(savedMode);
                mode &= clearMode;
                KEEP(mode);
                U32(ai, 0) = savedMode;
                savedMode = argument & 3;
                KEEP(savedMode);
                saved = PTR(msg, 12);
                KEEP(saved);
                savedMode <<= 4;
                KEEP(savedMode);
                savedFlags = U32(saved, 4);
                KEEP(savedFlags);
                {
                    register uint32_t startPoint __asm__("$2");
                    register uint32_t liveFlags __asm__("$3");
                    mode |= savedMode;
                    __asm__ volatile ("sw %4,%2\n\tsw %5,%3\n\tlw %1,%3\n\tsrl %0,%6,8"
                                      : "=r"(startPoint), "=r"(liveFlags),
                                        "=m"(U32(ai, 12)), "=m"(U32(ai, 4))
                                      : "r"(mode), "r"(savedFlags), "r"(argument));
                    ai[18] = startPoint;
                    if (liveFlags & 0x400) {
                        register uint32_t forced __asm__("$2") = 0x08000000;
                        __asm__ ("or %0,%1,%0" : "=r"(forced) : "r"(liveFlags), "0"(forced));
                        U32(ai, 4) = forced;
                    }
                }
                NPCNumActive++;
            } else {
                register uint32_t first __asm__("$2"), second __asm__("$3"), part __asm__("$3");
                register uint32_t clearState __asm__("$5"), clearMode __asm__("$5");
                saved = PTR(msg, 12);
                KEEP(saved);
                first = U32(saved, 0);
                second = U32(saved, 4);
                __asm__("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
                __asm__ volatile ("sw %2,%0\n\tsw %3,%1"
                                  : "=m"(U32(ai, 0)), "=m"(U32(ai, 4))
                                  : "r"(first), "r"(second));
                clearState = ~15U;
                KEEP(clearState);
                first = U32(ai, 12);
                part = U16(saved, 10);
                __asm__("" : "=r"(first), "=r"(part) : "0"(first), "1"(part));
                __asm__ volatile ("and %0,%0,%4\n\tandi %1,%1,15\n\tor %0,%0,%1"
                                  : "=r"(first), "=r"(part)
                                  : "0"(first), "1"(part), "r"(clearState));
                clearMode = ~0x30U;
                KEEP(clearMode);
                U32(ai, 12) = first;
                part = U16(saved, 10);
                KEEP(part);
                __asm__ volatile ("and %0,%0,%4\n\tandi %1,%1,48\n\tor %0,%0,%1"
                                  : "=r"(first), "=r"(part)
                                  : "0"(first), "1"(part), "r"(clearMode));
                U32(ai, 12) = first;
                U16(ai, 16) = U16(saved, 8);
                ai[18] = saved[11];
                ai[20] = saved[12];
                ai[21] = saved[13];
                ai[22] = saved[14];
                ai[23] = saved[15];
                if (U32(ai, 0) & 32)
                    npc[39] |= 1;
                U32(ai, 0) &= ~8U;
            }
update_path:
            LevelGetPathInfo(id, &frame.pathMode, &pathInfo);
            {
                register uint32_t nodeIndex __asm__("$3") = ai[18];
                KEEP(nodeIndex);
                if (nodeIndex) {
                    register PathPoint *paths __asm__("$4");
                    register uint32_t offset __asm__("$2"), coordinate __asm__("$2");
                    register int32_t x __asm__("$5"), tail __asm__("$3");
                    register PathPoint *point __asm__("$2");
                    register uint8_t *objects __asm__("$3");
                    register uint8_t *info __asm__("$2");
                    register uint32_t indexY __asm__("$3"), indexZ __asm__("$3");
                    register uint8_t *render __asm__("$2");
                    register Vec *position __asm__("$6");
                    offset = nodeIndex * 3;
                    KEEP(offset);
                    __asm__ volatile ("lw %0,%1" : "=r"(paths) : "m"(pathInfo), "r"(offset));
                    offset <<= 2;
                    __asm__ volatile ("addu %0,%1,%2" : "=r"(point) : "r"(offset), "r"(paths));
                    x = point->x;
                    KEEP(x);
                    frame.first.x = x;
                    __asm__ volatile ("lbu %0,%1\n\tnop" : "=r"(indexY) : "m"(ai[18]));
                    coordinate = paths[indexY].y;
                    KEEP(coordinate);
                    frame.first.y = coordinate;
                    __asm__ volatile ("lbu %0,%1\n\tnop" : "=r"(indexZ) : "m"(ai[18]));
                    coordinate = paths[indexZ].z;
                    __asm__ volatile ("lw %0,%1" : "=r"(objects) : "m"(gameObjectsInfo), "r"(coordinate));
                    frame.first.z = coordinate;
                    offset = 76 * id;
                    KEEP(offset);
                    __asm__ volatile ("addu %0,%1,%2" : "=r"(info) : "r"(offset), "r"(objects));
                    U32(info, 24) = x;
                    tail = frame.first.y;
                    KEEP(tail);
                    U32(info, 28) = tail;
                    tail = frame.first.z;
                    KEEP(tail);
                    U32(info, 32) = tail;
                    __asm__ volatile ("lw %0,%2\n\tla %1,%3"
                                      : "=r"(render), "=r"(position)
                                      : "m"(PTR(npc, 8)), "m"(frame.first));
                    npcFramePosition(PTR(render, 12), 0, position);
                    npcFrameUpdate(PTR(PTR(npc, 8), 12));
                }
            }
            if (U32(ai, 12) & 0x30)
                U32(ai, 12) = (U32(ai, 12) & ~0x30U) | 0x20;
            if (U32(ai, 4) & 0x40000000) {
                S16(PTR(npc, 24), 8) = -2;
                U32(ai, 4) &= ~0x40000000U;
            }
            flags = U32(ai, 0);
            mask = ~0x80U;
clear_flag:
            U32(ai, 0) = flags & mask;
            break;
restore_missing:
            if (S16(PTR(npc, 24), 8) <= 0) {
                S16(PTR(npc, 24), 8) = -1;
                npc[39] |= 2;
            }
            break;
        }
init:
        NPCDispatchInit(npc);
        break;
    } while (0);
done:
    return;
#undef ACTIVATE_ON_SCRATCHPAD
#undef FALL_POSITION
#undef COPY_VEC
#undef WEAPON
#undef MOTION
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}

void NPCPickAimer(int id, int distance)
{
    struct winfo { int pad[3]; unsigned int pad2 : 27; unsigned int kind : 3; int pad3[5]; };
    struct oinfo { char pad[36]; unsigned short weapon : 6; char pad2[38]; };
    struct npcflags { char pad[38]; unsigned short count : 5; };
    extern short aimID;
    extern uint8_t **gobjFar[] __asm__("gGobjArray+0");
    extern struct oinfo *infoFar[] __asm__("gameObjectsInfo+0");
    extern struct winfo gWeaponInfo[];
    uint8_t **gobjs = gobjFar[0];
    uint8_t *g = gobjs[id];
    uint8_t *ai = *(uint8_t **)(g + 28);
    int range = 1024;

    if (aimID >= 0) {
        uint8_t *other = gobjs[aimID];
        if ((*(uint32_t *)(ai + 4) & 0x10000000)
            && !(*(uint32_t *)(*(uint8_t **)(other + 28) + 4) & 0x10000000)) {
            aimID = id;
        }
    }
    if (aimID < 0) {
        if (((struct npcflags *)*(uint8_t **)(*(uint8_t **)(g + 28) + 8))->count > 0) {
            aimID = id;
        }
    }
    if (id == aimID) {
        range = 8192;
    }
    if (gWeaponInfo[infoFar[0][*(short *)(g + 2)].weapon].kind == 2) {
        range = 819;
    }
    if (range >= distance) {
        *(uint32_t *)ai |= 0x800;
    } else {
        *(uint32_t *)ai &= ~0x800;
    }
}

/* NPCAim: SYPHON.MAP name. Points an NPC's aim animation: in scripted-aim mode (+4 bit 19) at its path point or aim
 * object, otherwise (when gobj bit 8 is set) at its target - the player position, the LOS override point
 * (mLosOverride) or the target's model/bone position - via AnimateGobjRequestAim. */
void NPCAim(uint8_t *gobj)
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
    extern uint8_t *pathInfo;
    extern int16_t aimID;
    extern int32_t mLosOverride[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern void LevelGetPathInfo(int16_t id, int32_t *count, uint8_t **points);
    extern void AnimateGobjRequestAim(uint8_t *gobj, int32_t *pos, int a, int b, int c, int d, int type);
    uint8_t *ai = *(uint8_t **)(gobj + 28);
    int target = **(int16_t **)(gobj + 20);
    int32_t pos[3];
    int32_t count[2];
    int32_t tpos[3];

    if ((*(uint32_t *)(ai + 4) & 0x80000) && !(*(uint32_t *)(ai + 12) & 0x30)) {
        if (*(int16_t *)(ai + 16) < 0) {
            if ((*(uint32_t *)ai & 0x100) && ai[20] != 255) {
                LevelGetPathInfo(*(int16_t *)(gobj + 2), count, &pathInfo);
                pos[0] = *(int16_t *)(pathInfo + ai[20] * 12 + 0);
                pos[1] = *(int16_t *)(pathInfo + ai[20] * 12 + 2);
                pos[2] = *(int16_t *)(pathInfo + ai[20] * 12 + 4);
            } else {
                *(uint32_t *)(ai + 4) &= ~0x80000;
                return;
            }
        } else {
            uint8_t *other = (uint8_t *)gGobjArray[*(int16_t *)(ai + 16)];
            uint8_t *model = *(uint8_t **)(other + 8);

            if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && !(model[8] & 0x10) && *(int32_t *)(other + 12)) {
                int32_t *m = **(int32_t ***)(model + 24);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1] - 8;
            } else {
                int32_t *m = *(int32_t **)(*(uint8_t **)(other + 8) + 12);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1];
            }
        }
        AnimateGobjRequestAim(gobj, pos, 0, 0, 1, 0, 3);
        return;
    }
    if (target < 0)
        return;
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 8)) {
        int type = 7;
        int none = 0;
        int32_t *aim;
        int weapon;
        uint8_t *tg = (uint8_t *)gGobjArray[target];

        if ((**(uint32_t **)(gobj + 20) & 0x20000)
            || !(target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))) {
            if ((target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))
                && mLosOverride[3] >= 0
                && (*(uint8_t **)(gobj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 12) & 0x30) || mLosOverride[3] > 0)) {
                tpos[0] = mLosOverride[0];
                tpos[1] = mLosOverride[1];
                tpos[2] = mLosOverride[2];
            } else {
                uint8_t *model = *(uint8_t **)(tg + 8);

                if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && !(model[8] & 0x10) && *(int32_t *)(tg + 12)) {
                    int32_t *m = **(int32_t ***)(model + 24);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1] - 8;
                } else {
                    int32_t *m = *(int32_t **)(*(uint8_t **)(tg + 8) + 12);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1];
                }
            }
            aim = tpos;
        } else {
            if (!(*(uint32_t *)(ai + 4) & 0x1000))
                none = 1;
            aim = *(int32_t **)(*(uint8_t **)(gobj + 28) + 8);
        }
        if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
        if (weapon == 0)
            type = 3;
        if (!none)
            AnimateGobjRequestAim(gobj, aim, 0, 0, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
        else
            AnimateGobjRequestAim(gobj, 0, 0, 1, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
    }
#undef BIT_ARRAY_TEST
}

void LOSOverride(int *position, int value)
{
    extern int mLosOverride[];
    if (position) {
        mLosOverride[0] = position[0];
        mLosOverride[1] = position[1];
        mLosOverride[2] = position[2];
    }
    mLosOverride[3] = value;
}

/* LOSOverrideGetValue: AUTHORED name (retail-only getter, no SYPHON.MAP symbol; renamed from the generic
 * MainFunction_8008357C). Returns the value LOSOverride stores in mLosOverride[3]; iPlayerHandleWeapons calls it. */
uint32_t LOSOverrideGetValue(void)
{
    extern uint32_t mLosOverride[];
    return mLosOverride[3];
}

/* NPCDropPickupStuff: SYPHON.MAP name by position (follows LOSOverride as in the prototype; ported from the SF3 main-a
 * match). Makes gobj 'index' drop what it carries: an object without a pickup kind (low 6 bits of its object-info
 * word +36) only drops when it is one of the two players, or it is not class 65 and has flag 0x4000. A grenade carrier
 * (SF2 kind 22/23) first frees its grenade and gets its pickup kind back from its weapon (+28 -> +24); then WeaponDrop runs
 * and the weapon anim's bits 16-20 (+36 of the anim at weapon +8) are cleared. Field names are guesses. */
void NPCDropPickupStuff(int32_t index)
{
    typedef struct {
        uint8_t pad[36];
        uint16_t pickup : 6;
        uint16_t bits6 : 8;
        uint16_t canDrop : 1;
        uint16_t bit15 : 1;
        uint8_t pad2[4];
        uint8_t cls;
        uint8_t pad3[33];
    } SfGameObjectInfo;
    extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
    extern void npcFreeGrenade(uint8_t *npc);
    extern void WeaponReplace(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t flag);
#define GOBJ_INFO(g) ((SfGameObjectInfo *)(*(int16_t *)((g) + 2) * 76 + (uintptr_t)gameObjectsInfo))
    auto inline int32_t iNPCMayDropStuff(uint8_t *gobj, SfGameObjectInfo *info);
    inline int32_t iNPCMayDropStuff(uint8_t *gobj, SfGameObjectInfo *info)
    {
        int16_t drop = 0;

        if (gobj == gPlayer1Gobj || gobj == gPlayer2Gobj)
            drop = 1;
        else if (info->cls != 65 && info->canDrop)
            drop = 1;
        return drop;
    }
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[index];
    SfGameObjectInfo *info = GOBJ_INFO(gobj);
    int32_t kind = info->pickup;

    if (kind == 0 && !iNPCMayDropStuff(gobj, info))
        return;
    if ((uint32_t)(kind - 22) < 2) {
        npcFreeGrenade(gobj);
        GOBJ_INFO(gobj)->pickup = *(uint8_t *)(*(uint8_t **)(gobj + 28) + 24);
        WeaponReplace(gobj);
    }
    WeaponDrop(gobj, 1);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
#undef GOBJ_INFO
}

/* sf_func_800836D8: NPC per-frame awareness update: copies the player and NPC positions, and for player-controlled objects refreshes the visibility distance. For live NPCs it gets path info and distance, acquires a target, tests target and player visibility (honouring invisibility flags), posts the first-sighting message, and boosts the threat timer for valid enemy targets. For dead NPCs it contacts the living, measures distance to the player, drops pickups and clears death-fall scream and XA state; then it bumps the target threat counter and ticks the level countdown. */
void sf_func_800836D8(int32_t id) {
    typedef struct { int32_t v[4]; } V4;
    typedef struct { uint8_t pad[0x24]; uint32_t flags; } Ai;
    typedef struct { uint32_t f0; uint32_t f4; Ai *ai; uint32_t fC; } Info;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern uint8_t *gPlayerInfoFar[] __asm__("gPlayerInfo+0");
    extern uint8_t *gPlayer2InfoFar[] __asm__("sf_gPlayer2Info+0");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo+0");
    extern uint16_t gSysInfoFar[] __asm__("gSysInfo+0");
    extern uint8_t *gLevData2Far[] __asm__("gLevData2+0");
    extern int32_t D_8011F634Far[] __asm__("D_8011F634+0");
    extern int32_t pcPos[];
    extern int32_t npcPos[];
    extern int32_t pathInfo;
    extern int32_t npcVisibilityDistance;
    extern uint8_t npcPCInvisibleFlag;
    extern uint8_t npcDeathfallScreamFlag;
    extern int8_t D_8011F880;
    extern uint8_t D_8011F89C;
    extern void func_80080AFC(void);
    extern void LevelGetPathInfo(int32_t id, int32_t *out, int32_t *path);
    extern void TargetAcquire(uint8_t *gobj, int32_t mode);
    extern int32_t func_8007B218(uint8_t *gobj, int32_t target);
    extern void func_8007E420(uint8_t *gobj);
    extern void NPCDeadContactTheLiving(uint8_t *gobj);
    extern void NPCDropPickupStuff(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void func_8004B9FC(int32_t id);
    extern void TargetSetThreatLevel(int32_t id);
    uint8_t *gobj;
    /* Register hints: retail keeps vis in s2 and info in s3; they emit no instructions. */
    register int32_t vis __asm__("$18");
    register Info *info __asm__("$19");
    Ai *ai;
    uint8_t *m;
    uint8_t *p;
    int32_t tgt;
    int32_t done;
    int32_t n;
    uint32_t flags;

    gobj = (uint8_t *)gGobjArrayFar[0][id];
    *(V4 *)pcPos = **(V4 **)(gPlayerInfoFar[0] + 0xC);
    done = 0;
    if (id == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
        (gMultiPlayerFlagFar[0] != 0 && id == *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
        npcVisibilityDistance = D_8011F634Far[0];
        func_80080AFC();
    } else {
        info = *(Info **)(gobj + 0x1C);
        *(V4 *)npcPos = **(V4 **)(gobj + 0xC);
        vis = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
            int32_t pathOut;
            int32_t dist;

            LevelGetPathInfo(*(int16_t *)(gobj + 2), &pathOut, &pathInfo);
            EGSGeometry_GetFuzzyDistancePoint2Point(npcPos, pcPos, &dist);
            *(int16_t *)((uint8_t *)info + 0xE) = dist;
            TargetAcquire(gobj, 0);
            tgt = **(int16_t **)(gobj + 0x14);
            if (tgt >= 0 && (**(uint32_t **)(gobj + 0x14) & 0x20000) &&
                (uint32_t)(*((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) - 1) < 2) {
                vis = func_8007B218(gobj, tgt);
            }
            if ((npcPCInvisibleFlag != 0 || (info->f4 & 0x1000000)) &&
                (tgt == *(int16_t *)(gPlayerInfoFar[0] + 2) ||
                 (gMultiPlayerFlagFar[0] != 0 && tgt == *(int16_t *)(gPlayer2InfoFar[0] + 2)))) {
                vis = 0;
            }
            flags = info->f4;
            info->f0 = (info->f0 & ~0x40) | ((vis & 1) << 6);
            if (!(flags & 0x1000)) {
                if (tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                    (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2))) {
                    if ((flags & 0x10000) || !(**(uint32_t **)(gobj + 0x14) & 0x100000) ||
                        (vis = func_8007B218(gobj, *(int16_t *)(gPlayerInfoFar[0] + 2)), npcPCInvisibleFlag != 0) ||
                        (info->f4 & 0x1000000)) {
                        vis = 0;
                    }
                }
                if (vis != 0) {
                    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xE0000, 0, 0, 0);
                    info->f4 |= 0x1000;
                }
            }
            func_8007E420(gobj);
            p = *(uint8_t **)(gobj + 0x14);
            if ((*(uint32_t *)p & 0x20000) && tgt >= 0 && tgt != *(int16_t *)(gPlayerInfoFar[0] + 2) &&
                (gMultiPlayerFlagFar[0] == 0 || tgt != *(int16_t *)(gPlayer2InfoFar[0] + 2)) &&
                gameObjectsInfoFar[0][tgt * 0x4C + 0x2A] != 0x18 &&
                *((uint8_t *)gGobjArrayFar[0][tgt] + 0x26) != 2) {
                *(uint16_t *)(p + 0x3E) = 200;
                done = 1;
            }
        } else {
            int32_t a[4];
            int32_t b[4];
            int32_t dist2;

            ai = (*(Info **)(gobj + 0x1C))->ai;
            NPCDeadContactTheLiving(gobj);
            m = *(uint8_t **)(gPlayerInfoFar[0] + 0xC);
            b[0] = *(int16_t *)(m + 0x108);
            b[1] = *(int16_t *)(m + 0x10A);
            b[2] = *(int16_t *)(m + 0x10C);
            m = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            a[0] = *(int32_t *)(m + 0x14);
            a[1] = *(int32_t *)(m + 0x18);
            a[2] = *(int32_t *)(m + 0x1C);
            a[1] = -a[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &dist2);
            *(int16_t *)((uint8_t *)info + 0xE) = dist2;
            if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x40080) == 0x40000) {
                if (dist2 < 0xA0) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if (((info->fC & 0x2000) || !(ai->flags & 0x1F0000)) &&
                    !(ai->flags & 0x400000)) {
                    NPCDropPickupStuff(*(int16_t *)(gobj + 2));
                }
                if (gSysInfoFar[0] != 5 && gSysInfoFar[0] != 6) {
                    if ((int32_t)info->f4 < 0 &&
                        (!(info->f0 & 2) || (ai->flags & 0x400000))) {
                        SysStopGobjXA(*(int16_t *)(gobj + 2));
                        npcDeathfallScreamFlag = 0;
                        info->f4 &= 0x7FFFFFFF;
                    }
                    if (ai->flags & 0x400000) {
                        D_8011F880 = 1;
                        ai->flags &= 0xFFE0FFFF;
                    }
                }
                if (ai->flags & 0x400000) {
                    ai->flags &= 0xFFBFFFFF;
                }
            }
        }
    }
    if (done == 0) {
        tgt = **(int16_t **)(gobj + 0x14);
        func_8004B9FC(id);
        if (tgt >= 0 && *(uint8_t **)(gobj + 0x1C) != 0) {
            n = (*(uint32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) >> 6) & 3;
            if (n > 0) {
                uint8_t *q = *(uint8_t **)(gobj + 0x14);

                if (*(uint32_t *)q & 0x20000) {
                    auto inline int32_t base(uint8_t *r) { return *(uint16_t *)(r + 0x3E) + 0x38; }
                    *(uint16_t *)(q + 0x3E) = base(q) + ((n - 1) << 5);
                }
            }
        }
    }
    TargetSetThreatLevel(id);
    if (gLevData2Far[0][0x2C] != 0 && D_8011F89C != 0) {
        D_8011F89C -= 1;
    }
}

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

/* Ends at NPCProcessLos, as NPCDoShootingSchedule does in the January 17
 * prototype map. Steps through the five-entry shooting schedule and asks the
 * first eligible NPC to take a shot through func_80083DA8. */
void NPCDoShootingSchedule(void) {
    typedef struct { uint16_t lo : 5; uint16_t hi : 11; } Cnt5_;
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    typedef struct { int32_t a; int32_t b; } Pair_;
    extern uint8_t D_8011F844;
    extern int16_t aimID;
    extern int32_t D_801348DC[];
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint32_t tick_a[] __asm__("gExeTick");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern void func_80083DA8(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t i;
    int32_t id;
    uint8_t *g;
    uint8_t *c;
    uint8_t *p;
    int32_t k;
    int16_t h;
    uint8_t *q;
    int32_t n;
    Pair_ s;

    for (i = 4; i != -1; i--) {
        if (++D_8011F844 >= 5) {
            D_8011F844 = 0;
        }
        id = D_801348DC[D_8011F844];
        if (id < 0) {
            continue;
        }
        g = gobjs_a[0][id];
        c = *(uint8_t **)(g + 0x1C);
        if ((**(int16_t **)(g + 0x14) >= 0 || (*(int32_t *)c & 0x01000000) || *(int16_t *)(g + 2) == taser_a[0])
            && !(*(int32_t *)(c + 0xC) & 0x2000)
            && (*(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F)
            && (*(int32_t *)(c + 0xC) & 0xF) != 1) {
            s = *(Pair_ *)c;
            if ((*(int32_t *)c & 0x800)
                && (*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 0x40000)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x30) == 0
                && *(uint8_t *)(*(uint8_t **)(g + 0x10) + 0xC) != 0xC
                && (p = *(uint8_t **)(g + 0x14), *(int16_t *)(p + 0x3E) > 0 || *(int16_t *)(p + 0x42) >= 0
                    || (k = *(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 3 || (k == 2 && (*(int32_t *)p & 0x20000))
                    || (**(int32_t **)(g + 0x1C) & 0x01000000) || tick_a[0] - *(uint32_t *)(p + 0xDC) < 0x28)) {
                if (((Cnt5_ *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26))->lo > 0
                    && (!(s.a & 0x400) || id == aimID)) {
                    q = *(uint8_t **)(g + 0x14);
                    h = *(int16_t *)q;
                    if (h < 0 || h == *(int16_t *)(q + 0x40)) {
                        if ((d6cc_a[0] == 0 && radio_a[0] == 0)
                            || (h != *(int16_t *)(p1_a[0] + 2) && (multi_a[0] == 0 || h != *(int16_t *)(p2_a[0] + 2)))
                            || (*(int32_t *)(c + 0xC) & 0xF) == 3) {
                            func_80083DA8(g, *(int16_t *)(c + 0xE));
                        }
                    }
                }
            } else if (OBJ_FLAG(g, 8) && !(*(int32_t *)(c + 4) & 2)) {
                CASRequestAction(*(int16_t *)(g + 2), 0x2D);
            }
            return;
        }
        if (OBJ_FLAG(g, 8)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x2D);
        }
    }
#undef OBJ_FLAG
}

int NPCProcessLos(int self, int target, int stopOnOther)
{
    typedef struct {
        uint8_t pad0[8];
        int32_t type;
        uint8_t pad1[60];
        uint8_t *object;
    } LOSHit;
    extern uint32_t losSortedCount;
    extern LOSHit *losHitsSorted[];
    uint32_t i;
    int result = 0;

    for (i = 0; i < losSortedCount; i++) {
        LOSHit *hit = losHitsSorted[i];
        int id = (hit != 0 && (uint32_t)(hit->type - 1) < 2) ? (*(uint16_t *)(hit->object + 20) & 0x3FF) : -1;

        if (id == target) {
            result = 1;
            break;
        }
        if (hit->type != 2 && id != self) {
            if (stopOnOther) {
                break;
            }
            if (id < 0) {
                return result;
            }
        }
    }
    return result;
}

/* GetSortOrder: SYPHON.MAP name (port of SF3's match). Returns 0 during the first ticks of a level, otherwise the LOS
 * sort order as a short. */
int GetSortOrder(void)
{
    extern uint32_t gExeTick_a[] __asm__("gExeTick");
    extern int LOSGetSortOrder(void);

    if (gExeTick_a[0] < 5)
        return 0;
    return (int16_t)LOSGetSortOrder();
}

/* NPCLosCheck (SF2 US 0x80084868, 8152 bytes; SYPHON.MAP name; SF1 NPCLosCheck in npc.c is the skeleton): the per-frame NPC
 * line-of-sight round robin - pick the next active NPC (npcGetActive), cull NPCs outside the active sector, then by phase: camera
 * occlusion of the NPC (phase < 0), the targeted object's visibility from the camera (phase > 0), or the NPC's own look ray
 * (phase 0: forced player check, camera check, kneel-target check, aim ray against the sorted LOS hits); then
 * NPCLosUpdateOtherStuff on the scratchpad stack (SF_SCRATCHPAD_ASM_CALL1), the scream song and NPCDoShootingSchedule.
 * Fresh C from the US retail code. Field and type names Lc* are guesses. Stack layout follows gcc 2.7.2's temp-slot rules: the
 * double braces around the camera, phase>0, forced and kneel-target blocks are what free their slots for the next section.
 * FORCED MATCH (constructs marked FORCED and listed in forced_match): register hints for self ($18) and target ($20), one
 * constant local holding -1, self reused as the other player's pointer, single-use temporaries in the bit-test helper, and
 * __asm__ alias names for two externs recovered.h types differently. */

/* NPCLosCheck: per-frame NPC line-of-sight round robin */
typedef struct { int32_t x, y, z, pad; } LcV3; typedef struct { int32_t x, y, z; } LcT3; typedef struct { int32_t x, y, z, w; } LcV4; typedef struct { int16_t m[3][3]; int16_t pad; LcT3 t; } LcMatrix; typedef struct { uint8_t pad00[8]; uint8_t b8; uint8_t pad09[2]; uint8_t b11; LcMatrix *frame; uint8_t pad10[6]; uint8_t sort; uint8_t pad17; LcMatrix **frames; } LcModel; typedef struct { uint8_t pad00[264]; int16_t x, y, z; } LcMove; typedef struct { union { uint32_t w; struct { int16_t id; uint32_t pad16 : 1, b17 : 1, pad18 : 2, b20 : 1, b21 : 1, b22 : 1, pad23 : 9; } b; } w0; uint8_t pad04[60]; int16_t h40, h42, h44, h46, h48, pad4a; LcV4 aim, v5c, v6c, v7c; } LcTarget; typedef struct { uint8_t pad00[8]; int16_t hp; } LcHealth; typedef struct { uint8_t pad00[36]; uint32_t w24; uint8_t pad28[4]; int16_t h2c; uint8_t pad2e[9]; uint8_t b37; } LcAi; typedef union { uint32_t w; struct { uint32_t pad0 : 21, b21 : 1, pad22 : 10; } b; } LcNpcWord; typedef struct { LcNpcWord f0; LcNpcWord f4; LcAi *ai; uint32_t w0c; } LcNpc; typedef struct { LcMatrix *frame; uint8_t pad04[152]; LcModel *model; uint8_t pad0a0[256]; int16_t h1a0, h1a2; } LcCamera; typedef struct { LcCamera *camera; uint8_t pad04[304]; int32_t w134; } LcCtl; typedef struct { uint8_t pad000[224]; LcCtl *ctl; uint8_t pad0e4[288]; int32_t w204; uint8_t pad208[832]; uint8_t b548; } LcInfo; typedef struct LcObj { int16_t pad00, id; uint32_t pad04; LcModel *model; LcMove *move; uint8_t *bits; LcTarget *target; LcHealth *health; LcNpc *npc; LcInfo *info; uint16_t pad24; uint8_t state; } LcObj; typedef struct { LcObj *obj; uint8_t pad004[220]; LcCtl *ctl; uint8_t pad0e4[1144]; } LcPlayer; typedef struct { uint8_t pad00[20]; uint16_t id; } LcOwner; typedef struct { uint32_t pad00; uint32_t dist; int32_t type; uint32_t pad0c; LcV4 normal; LcV4 point; uint8_t pad30[24]; LcOwner *owner; int32_t *mat; } LcHit; typedef struct { LcV3 *from; LcV3 *to; int32_t unk08; int32_t gobj; int32_t pad10, pad14, pad18; uint8_t *hit; int32_t unk20, unk24, unk28, unk2C, unk30; } LcP2P; typedef struct { int16_t *p; uint8_t type; uint8_t pad05[15]; } LcWin; typedef struct { LcV3 *from; int32_t pad04; LcObj *unk08; int32_t unk0C; LcV3 *dir; int32_t pad14; int32_t length; uint8_t *hit; LcV4 *point; LcV4 *normal; int32_t unk28; uint8_t *hitWindow; LcWin *window; } LcRay; typedef struct { uint8_t pad00[42]; uint8_t b2a; uint8_t pad2b[33]; } LcGameObjInfo; typedef struct { uint8_t pad00[44]; uint8_t b2c; } LcLevData; typedef struct { int32_t x, y, z, flag; } LcLosOverride; extern LcPlayer gPlayerInfo[]; /* FORCED: alias names - recovered.h declares gGobjArray and gameObjectsInfo with other types */ extern LcObj **lc_gGobjArray __asm__("gGobjArray"); extern LcGameObjInfo *lc_gameObjectsInfo __asm__("gameObjectsInfo"); extern LcHit *losHitsSorted[]; extern uint32_t losSortedCount; extern int32_t gLevelGameObjCount; extern LcLevData *gLevData2; extern LcLosOverride mLosOverride; extern int16_t D_8011F860, D_8011F8B4; extern uint8_t D_8011F8D4, D_8011F845, D_8011F880, D_8011F1C8; extern int32_t D_8011F188, npcVisibilityDistance; extern int32_t npcGetActive(int32_t, int32_t); extern uint8_t EGSDisplayHMDInActiveSector(LcCamera *, LcModel *); extern void NPCDeactivateGenerated(LcObj *); extern void _LOSPoint2Point(LcP2P *); extern void _LOSPointAlongDirection(LcRay *); extern int32_t NPCProcessLos(int32_t, int32_t, int32_t); extern int32_t GetSortOrder(void); extern void NPCSetLOSFirstSeen(LcObj *, int32_t); extern int32_t HMDLOSLoop(LcModel *); extern void npcRequestKneel(LcObj *); extern void npcRequestKneelRelease(LcObj *); extern void func_800836D8(int32_t); extern void SysPlaySong(int32_t, int32_t, LcObj *, int32_t); extern void func_80084354(void); static inline int32_t lcHitId(LcHit *h) { return (h != 0 && (h->type == 1 || h->type == 2)) ? h->owner->id & 0x3FF : -1; } static inline int32_t lcTestBit(uint8_t *p, int32_t n) { uint32_t *b; if ((uint32_t)p & 3) { n += ((uint32_t)p & 3) * 8; p = (uint8_t *)((uint32_t)p & ~3); } b = (uint32_t *)p; { /* FORCED: single-use temporaries w/s/m (sra, andi, li 1 order); the plain 'return b[n >> 5] & (1 << (n & 31));' schedules 10 lines differently */ int32_t w = n >> 5; int32_t s = n & 31; int32_t m = 1 << s; return b[w] & m; } } static inline void lcPos(LcV3 *v, LcMatrix *f) { v->x = f->t.x; v->y = f->t.y; v->z = f->t.z; } static inline void lcDir(LcV3 *v, LcMatrix *f) { v->x = f->m[0][2]; v->y = f->m[1][2]; v->z = f->m[2][2]; } static inline void lcSPos(LcV3 *v, LcMove *m) { v->x = m->x; v->y = m->y; v->z = m->z; } static inline int32_t lcIsPlayerId(int32_t id) { if (id == gPlayerInfo[0].obj->id) return 1; if (gMultiPlayerFlag) return id == gPlayerInfo[1].obj->id; return 0; } void NPCLosCheck(void)
{
    /* FORCED: see the FORCED comments (self/target register hints, none, self reuse, lcTestBit w/s/m, extern aliases) */
    LcV3 dir;
    LcV3 from;
    LcV3 a;
    LcV3 b;
    int32_t done;
    int32_t tries;
    int32_t saveA;
    int32_t saveB;
    int32_t pid;
    int32_t id;
    int32_t isPlayer;
    int32_t hid;
    LcObj *player;
    LcObj *obj;
    /* FORCED: register hints - retail allocates self above the loop giv (&losHitsSorted[n]) and target above last; plain locals
     * give self s3 / target s5 / last s4 (priorities .671 vs .674 and .452 vs .492) */
    register LcObj *self asm("$18");
    register LcTarget *target asm("$20");
    LcHit *last;
    LcHit *wlast;
    uint32_t n;
    uint8_t hit136;
    int32_t none;

    done = 0;
    tries = 2;
    saveA = 0;
    saveB = 0;
    pid = gPlayerInfo[0].obj->id;
    if (gExeTick < 5)
        return;
    D_8011F1C8 = 1;
    if (D_8011F8D4) {
        saveA = D_8011F860;
        D_8011F860 = -1;
        saveB = D_8011F8B4;
        D_8011F8B4 = 99;
    }
    /* FORCED: one constant local for the -1 at D_8011F860 = -1, hp == -1 and h2c != -1 (retail reloads it through s3 at each
     * use; literal -1s stay local constants: 23 lines differ) */
    none = -1;
    do {
        npcGetActive(D_8011F8B4, -1);
        id = npcGetActive(-1, 5);
        if (id < 0) {
            if (--tries == 0) {
                D_8011F8B4 = npcGetActive(-1, -1);
                break;
            }
            if (++D_8011F860 >= 2) {
                D_8011F860 = none;
                if (gMultiPlayerFlag)
                    D_8011F188 = !D_8011F188;
            }
            if (gMultiPlayerFlag) {
                if (!D_8011F188)
                    pid = gPlayerInfo[1].obj->id;
            } else
                D_8011F188 = 0;
            if ((id != gPlayerInfo[0].obj->id && !(gMultiPlayerFlag && id == gPlayerInfo[1].obj->id)) || D_8011F860 == 0) {
                id = gPlayerInfo[D_8011F188].obj->id;
                if (D_8011F860 <= 0)
                    npcGetActive(0, -1);
            } else {
                npcGetActive(0, -1);
                id = npcGetActive(-1, 5);
                if (id < 0) {
                    npcGetActive(0, -1);
                    break;
                }
            }
        }
        D_8011F8B4 = npcGetActive(-1, -1);
        player = lc_gGobjArray[pid];
        if (player->info->b548 && player->target->w0.b.id >= 0 && player->target->w0.b.id != player->target->h40) {
            id = pid;
            D_8011F860 = 0;
        }
        isPlayer = lcIsPlayerId(id);
        if (!gMultiPlayerFlag && isPlayer && player->info->w204)
            continue;
        obj = lc_gGobjArray[id];
        if (!gMultiPlayerFlag && !EGSDisplayHMDInActiveSector(gPlayerInfo[0].ctl->camera, obj->model) && obj->npc
            && !(obj->npc->f4.w & 0x400)) {
            obj->target->w0.b.b17 = 0;
            obj->target->w0.b.b20 = 0;
            obj->target->w0.b.b21 = 0;
            obj->target->h48 = 25;
            obj->npc->f4.b.b21 = 0;
            if (!(obj->npc->f0.w & 4))
                continue;
            if (obj->npc->ai->b37 > 80) {
                NPCDeactivateGenerated(obj);
                continue;
            }
            if (D_8011F860 == 0)
                break;
            continue;
        }
        if (done)
            break;
        if (D_8011F860 < 0) {
            {
            LcP2P p2p;

            obj = lc_gGobjArray[id];
            if (gMultiPlayerFlag) {
                pid = gPlayerInfo[(D_8011F845 & 3) >> 1].obj->id;
                D_8011F845++;
                player = lc_gGobjArray[pid];
            }
            lcSPos(&b, obj->move);
            b.y += 32;
            lcPos(&a, player->info->ctl->camera->frame);
            a.y = -a.y;
            if (!(obj->model->b11 & 0x20) && obj != player)
                a.y -= 134;
            p2p.from = &a;
            p2p.to = &b;
            p2p.unk08 = 666;
            p2p.gobj = player->info->ctl->camera->h1a0;
            p2p.hit = &hit136;
            p2p.unk20 = 0;
            p2p.unk24 = 0;
            p2p.unk28 = 0;
            p2p.unk2C = 0;
            p2p.unk30 = 0;
            _LOSPoint2Point(&p2p);
            hit136 = NPCProcessLos(666, obj->id, 0);
            obj->target->w0.b.b21 = hit136;
            done = 1;
            if (obj->model == player->info->ctl->camera->model)
                player->info->ctl->camera->h1a2 = GetSortOrder();
            else
                obj->model->sort = GetSortOrder();
            if (hit136 == 0 && losHitsSorted[0]->dist < 128) {
                if (obj->health->hp == none)
                    obj->model->b11 &= ~0x20;
            } else {
                if (!(obj->target->w0.w & 0x80000) && hit136 && !isPlayer && (obj->model->b8 & 0x40)
                    && obj->health->hp > 0 && player->info->ctl->w134 != 17 && NPCProcessLos(666, obj->id, 1))
                    NPCSetLOSFirstSeen(obj, 1);
                if (obj->health->hp <= 0)
                    obj->model->b11 |= 0x20;
            }
        }
        }
        if (D_8011F860 > 0) {
            {
            LcV3 c;
            LcV3 d;
            LcP2P p2p;
            uint8_t hit200;
            int32_t tid;
            int32_t cnt;
            uint32_t i;

            obj = lc_gGobjArray[id];
            tid = obj->target->w0.b.id;
            if (tid < 0 && !gMultiPlayerFlag)
                continue;
            if (!gMultiPlayerFlag)
                obj = lc_gGobjArray[tid];
            if (obj->state != 1 && obj->state != 2)
                continue;
            lcPos(&d, obj->model->frames[0]);
            d.y = -d.y - 8;
            if (gMultiPlayerFlag) {
                /* FORCED: self reused as the other player's pointer (retail s2; a separate local gets v0: 6 lines) */
                self = gPlayerInfo[0].obj;
                if (obj == self)
                    self = gPlayerInfo[1].obj;
                lcPos(&c, self->info->ctl->camera->frame);
                c.y = -c.y;
            } else {
                lcPos(&c, player->info->ctl->camera->frame);
                c.y = -c.y;
            }
            p2p.from = &c;
            p2p.to = &d;
            p2p.unk08 = 0;
            p2p.gobj = 0;
            p2p.hit = &hit200;
            p2p.unk20 = 0;
            p2p.unk24 = 0;
            p2p.unk28 = 0;
            p2p.unk2C = 0;
            p2p.unk30 = 0;
            _LOSPoint2Point(&p2p);
            done = 1;
            if (!hit200) {
                cnt = 0;
                for (i = 0; i < losSortedCount; i++) {
                    LcHit *h = losHitsSorted[i];

                    if (h->type != 2) {
                        hid = lcHitId(h);
                        if (hid < 0)
                            break;
                        if ((lc_gGobjArray[hid]->state == 1 || lc_gGobjArray[hid]->state == 2) && hid == obj->id) {
                            hit200 = 1;
                            break;
                        }
                        obj->target->h46 = hid;
                        cnt++;
                    }
                }
                if (cnt != 1)
                    obj->target->h46 = -1;
            }
            obj->target->w0.b.b22 = hit200;
            if (!(obj->target->w0.w & 0x80000) && hit200 && (obj->model->b8 & 0x40) && obj->health->hp > 0
                && !(obj->id == gPlayerInfo[0].obj->id || (gMultiPlayerFlag && obj->id == gPlayerInfo[1].obj->id))
                && player->info->ctl->w134 != 17)
                NPCSetLOSFirstSeen(obj, 1);
            }
        } else if (D_8011F860 == 0) {
            uint8_t hit201;
            uint8_t hitWindow;
            int32_t forced;
            LcWin win;

            self = lc_gGobjArray[id];
            last = 0;
            forced = 0;
            hitWindow = 0;
            hit201 = 0;
            if (self->health->hp <= 0 && self->npc && !(self->npc->ai->w24 & 0x1F0000))
                continue;
            target = self->target;
            if (!isPlayer) {
                self->npc->f0.b.b21 ^= 1;
                if (self->target->w0.b.id != gPlayerInfo[0].obj->id
                    && !(gMultiPlayerFlag && self->target->w0.b.id == gPlayerInfo[1].obj->id)
                    && id != player->target->w0.b.id && (self->npc->f0.w & 0x200000))
                    forced = 1;
            }
            if (forced) {
                {
                LcRay ray;

                lcPos(&from, self->model->frames[0]);
                from.y = -from.y - 8;
                lcPos(&dir, player->model->frames[0]);
                dir.y = -dir.y - 8;
                dir.x -= from.x;
                dir.y -= from.y;
                dir.z -= from.z;
                ray.from = &from;
                ray.dir = &dir;
                ray.length = 6400;
                ray.unk08 = 0;
                ray.unk0C = 0;
                ray.hit = &hit201;
                ray.point = 0;
                ray.normal = 0;
                ray.unk28 = 0;
                ray.hitWindow = 0;
                ray.window = 0;
                _LOSPointAlongDirection(&ray);
                if (!hit201)
                    hit201 = NPCProcessLos(id, pid, 1);
                if (!(target->w0.w & 0x80000) && hit201 && !isPlayer && (self->model->b8 & 0x40) && self->health->hp > 0)
                    NPCSetLOSFirstSeen(self, 1);
                target->w0.b.b20 = hit201;
                done = 1;
                }
            } else if (!isPlayer && !(self->target->w0.w & 0x80000) && (self->npc->f0.w & 0x200000) && self->health->hp > 0) {
                LcV3 c;
                LcV3 e;

                lcPos(&e, self->model->frames[0]);
                e.y = -e.y - 8;
                lcPos(&c, player->info->ctl->camera->frame);
                c.y = -c.y;
                {
                LcP2P p2p;
                uint8_t hit264;

                p2p.from = &c;
                p2p.to = &e;
                p2p.unk08 = 0;
                p2p.gobj = (int32_t)self;
                p2p.hit = &hit264;
                p2p.unk20 = 0;
                p2p.unk24 = 0;
                p2p.unk28 = 0;
                p2p.unk2C = 0;
                p2p.unk30 = 0;
                _LOSPoint2Point(&p2p);
                done = 1;
                if (!(self->target->w0.w & 0x80000) && hit264 && (self->model->b8 & 0x40) && player->info->ctl->w134 != 17)
                    NPCSetLOSFirstSeen(self, 1);
                }
            } else if (!isPlayer && (self->npc->f4.w & 0x20) && self->npc->ai->h2c != none) {
                {
                LcRay ray;
                int32_t dist;

                obj = lc_gGobjArray[self->npc->ai->h2c & 0x7FFF];
                self->npc->f4.w &= ~0x20;
                if (obj->npc && !(obj->npc->f0.w & 0x80))
                    continue;
                lcPos(&from, self->model->frames[0]);
                from.y = -from.y - 8;
                if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                    lcPos(&dir, obj->model->frames[0]);
                    dir.y = -dir.y - 8;
                } else {
                    lcPos(&dir, obj->model->frame);
                    dir.y = -dir.y;
                }
                EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&dir, &dist);
                dir.x -= from.x;
                dir.y -= from.y;
                dir.z -= from.z;
                ray.from = &from;
                ray.dir = &dir;
                ray.length = 6400;
                ray.hit = &hit201;
                ray.unk08 = 0;
                ray.unk0C = 0;
                ray.point = 0;
                ray.normal = 0;
                ray.unk28 = 0;
                ray.hitWindow = 0;
                ray.window = 0;
                _LOSPointAlongDirection(&ray);
                if ((hit201 || (hit201 = NPCProcessLos(id, obj->id, 1)) != 0) && dist < npcVisibilityDistance - 160) {
                    if (!(obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) || gLevData2->b2c || (self->npc->f4.w & 0x1000))
                        self->npc->ai->h2c |= 0x8000;
                }
                done = 1;
                }
            } else {
                int32_t tid = self->target->w0.b.id;

                if (tid >= 0 && (obj = lc_gGobjArray[tid]) != 0 && self->model->frames
                    && (!gMultiPlayerFlag || (self->target->w0.w & 0x800000))) {
                    if ((obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) && mLosOverride.flag >= 0
                        && (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0)) {
                        dir.x = mLosOverride.x;
                        dir.y = mLosOverride.y;
                        dir.z = mLosOverride.z;
                    } else if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                        lcPos(&dir, obj->model->frames[0]);
                        dir.y = -dir.y - 8;
                    } else {
                        lcPos(&dir, obj->model->frame);
                        dir.y = -dir.y;
                    }
                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y;
                    if (self->npc)
                        self->npc->f4.w |= 0x20;
                    if (self->npc && !(self->npc->f4.w & 1))
                        from.y -= 8;
                    else
                        from.y += 8;
                    done = 1;
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                }
                if (!done) {
                    done = 1;
                    if (self->state == 1 || self->state == 2) {
                        lcPos(&from, self->model->frames[0]);
                        from.y = -from.y - 8;
                        if (isPlayer && lcTestBit(self->bits, 25)) {
                            lcDir(&dir, player->info->ctl->camera->frame);
                            dir.y = 0;
                        } else if (lcTestBit(self->bits, 8) && lcTestBit(self->bits, 5)
                                   && !(((uint32_t *)self->bits)[2] & 0x20) && !lcTestBit(self->bits, 24)) {
                            int16_t m[3][3];
                            LcMatrix *f = self->model->frames[8];

                            m[0][0] = f->m[0][0];
                            m[0][1] = -f->m[0][1];
                            m[0][2] = f->m[0][2];
                            m[1][0] = -f->m[1][0];
                            m[1][1] = f->m[1][1];
                            m[1][2] = -f->m[1][2];
                            m[2][0] = f->m[2][0];
                            m[2][1] = -f->m[2][1];
                            m[2][2] = f->m[2][2];
                            dir.x = m[0][1];
                            dir.y = m[1][1];
                            dir.z = m[2][1];
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                        } else {
                            lcDir(&dir, self->model->frame);
                            dir.y = -dir.y;
                        }
                    } else {
                        lcPos(&from, self->model->frame);
                        from.y = -from.y;
                        lcDir(&dir, self->model->frame);
                        dir.y = -dir.y;
                    }
                }                {
                    LcRay ray;

                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.hit = &hit201;
                    ray.point = &target->aim;
                    ray.normal = &target->v6c;
                    ray.hitWindow = &hitWindow;
                    ray.unk08 = self;
                    ray.unk0C = 0;
                    ray.unk28 = 0;
                    ray.window = &win;
                    _LOSPointAlongDirection(&ray);
                }
                wlast = 0;
                hit201 = 0;
                for (n = 0; n < losSortedCount; n++) {
                    LcHit *h = losHitsSorted[n];

                    hid = lcHitId(h);
                    if (obj != 0 && hid == obj->id) {
                        last = h;
                        target->aim = last->point;
                        target->v6c = last->normal;
                        hit201 = 1;
                        last = 0;
                        for (n++; n < losSortedCount; n++) {
                            int32_t k;

                            last = losHitsSorted[n];
                            k = lcHitId(last);
                            if (k < 0 || lc_gGobjArray[k]->state != 2)
                                break;
                            last = 0;
                        }
                        break;
                    }
                    if (h->type == 2) {
                        if (hid >= 0 && lc_gameObjectsInfo[hid].b2a == 41)
                            wlast = h;
                        continue;
                    }
                    if (hid == id)
                        continue;
                    last = h;
                    if (hid < 0 || lc_gGobjArray[hid]->state != 2 || HMDLOSLoop(lc_gGobjArray[hid]->model)) {
                        hit201 = 0;
                        break;
                    }
                }
                if (wlast)
                    last = wlast;
                if (last) {
                    target->v5c = last->point;
                    target->v7c = last->normal;
                    target->h48 = (*last->mat >> 16) & 0x1F;
                    hid = (last->type == 1 || last->type == 2) ? last->owner->id & 0x3FF : -1;
                    if (hid >= 0 && hid < gLevelGameObjCount)
                        target->h42 = hid;
                    else
                        target->h42 = -1;
                } else {
                    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
                    target->v7c.x = dir.x;
                    target->v7c.y = dir.y;
                    target->v7c.z = dir.z;
                    target->v5c.x = from.x + dir.x;
                    target->v5c.y = from.y + dir.y;
                    target->v5c.z = from.z + dir.z;
                    target->h42 = -1;
                    target->h48 = 25;
                }
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) && mLosOverride.flag >= 0
                    && (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0) && !hit201) {
                    if (!losSortedCount)
                        hit201 = 1;
                    else {
                        int32_t dist;

                        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&target->v5c, &dist);
                        if (!isPlayer && dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < last->dist * last->dist)
                            hit201 = 1;
                    }
                }
                target->w0.b.b17 = hit201;
                target->h40 = obj ? obj->id : -1;
                target->h44 = (hitWindow && win.type == 2) ? win.p[1] : -1;
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj)) {
                    if (!(self->target->w0.w & 0x80000) && hit201 && (self->model->b8 & 0x40) && self->health->hp > 0 && !isPlayer)
                        NPCSetLOSFirstSeen(self, 1);
                    if (!hit201)
                        hit201 = NPCProcessLos(id, pid, 1);
                    target->w0.b.b20 = hit201;
                } else if (isPlayer) {
                    if (hit201 && target->h42 >= 0) {
                        LcObj *seen = lc_gGobjArray[target->h42];

                        if (seen->state == 2) {
                            if (obj && (obj->npc->w0c & 0x30))
                                npcRequestKneel(obj);
                            if (seen->npc->w0c & 0x30)
                                npcRequestKneelRelease(seen);
                        }
                    }
                    if (obj) {
                        if (!hit201)
                            hit201 = NPCProcessLos(pid, id, 1);
                        obj->target->w0.b.b20 = hit201;
                    }
                }
            }
        }
    } while (!done);
    if (id < 0)
        id = pid;
    /* NPCLosUpdateOtherStuff (func_800836D8) runs on the scratchpad stack */
    SF_SCRATCHPAD_ASM_CALL1(func_800836D8, id);
    if (D_8011F880) {
        SysPlaySong(0, 9, lc_gGobjArray[id], 0);
        D_8011F880 = 0;
    }
    func_80084354();
    if (D_8011F8D4) {
        D_8011F860 = saveA;
        D_8011F8B4 = saveB;
        D_8011F8D4 = 0;
    }
    D_8011F1C8 = 0;
}
