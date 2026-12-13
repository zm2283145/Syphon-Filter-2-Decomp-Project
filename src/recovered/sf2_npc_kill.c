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
