#include "sf/recovered.h"

void OBJ_DORP_0000(uint8_t *packet)
{
    typedef struct { int32_t x, y, z, pad; } DoorPoint;
    typedef struct { volatile int32_t x, y; int32_t z, pad; } StoredPoint;
    typedef struct {
        uint8_t pad_00[292];
        int32_t point, pad_128, direction;
    } DoorPath;
    extern int32_t gLevelGameObjCount;
    extern uint8_t *gPlayerInfo;
    extern void OBJ_DORP_08A4(int32_t, uint8_t *, int32_t, int32_t);
    extern void OBJ_DORP_0BF4(uint8_t *, int32_t, int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void PathGetPoint(uint8_t *, int32_t, DoorPoint *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void postDoorUse(uint32_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
        __asm__("SysPostMessage");
    register uint8_t *msg __asm__("$17") = packet;
    register uint8_t *door __asm__("$18");
    register int32_t kind __asm__("$20");
    register uint32_t message __asm__("$4");
    register int32_t id __asm__("$6");
    register int32_t index __asm__("$2");
    register SfAddress *objects __asm__("$5");
    register int32_t tickMessage __asm__("$3");
    register uint32_t flags __asm__("$3");
    int32_t sound, actor;
    DoorPoint first, last;
    volatile DoorPoint doorPos;
    StoredPoint actorPos;
    DoorPath *path;
    uint8_t *animation, *frame;

#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
#define RECORD(id) (gameObjectsInfo + (id) * 76)
#define OBJECT(id) ((uint8_t *)(uintptr_t)gGobjArray[(id)])
#define PATH(obj) (*(DoorPath **)((obj) + 12))

    __asm__("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    door = (uint8_t *)(uintptr_t)objects[index];
    __asm__("" : "=r"(door) : "0"(door));
    {
        register int32_t offset __asm__("$2");
        register uint8_t *records __asm__("$3") = gameObjectsInfo;
        register uint8_t *record __asm__("$2");
        id = OBJECT_ID(door);
        __asm__("" : "=r"(id), "=r"(records) : "0"(id), "1"(records) : "memory");
        message = *(volatile uint16_t *)msg;
        __asm__("" : "=r"(id), "=r"(records), "=r"(message) : "0"(id), "1"(records), "2"(message));
        offset = id * 76;
        __asm__("" : "=r"(offset) : "0"(offset));
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)records);
        __asm__("" : "=r"(record) : "0"(record));
        tickMessage = 9;
        __asm__("" : "=r"(tickMessage) : "0"(tickMessage));
        kind = record[42];
        sound = *(int16_t *)(record + 74);
    }
    if (message == tickMessage) {
        if (!(door[0] & 0x10))
            OBJ_DORP_08A4(*(int32_t *)(msg + 4), door, kind, sound);
    } else if (message == 5) {
        if (!(door[0] & 2))
            CobjAddBulletCollisionBoxGobj(door, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)door, 1, 0, 1, 1);
    } else if (message == 4) {
        if (!(door[0] & 2))
            CobjRemoveBulletCollisionBoxGobj(door);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)door);
    } else if (message == 24) {
        register uint8_t *activator __asm__("$19");
        register DoorPath *doorPath __asm__("$16");
        register int32_t source __asm__("$2");
        register SfAddress *activationObjects __asm__("$4");
        register uint32_t activationFlags __asm__("$3");
        int32_t doorY, actorY, doorZ, actorZ;
        if ((door[1] & 7) != 4)
            SysPostMessage(24, 4, id, *(uint32_t *)(msg + 4), 0, 0, 0, 0);
        if ((*(uint32_t *)door & 0x0a) != 8)
            return;
        source = *(int32_t *)(msg + 4);
        activationObjects = gGobjArray;
        activationFlags = door[0];
        __asm__("" : "=r"(source), "=r"(activationObjects), "=r"(activationFlags)
                : "0"(source), "1"(activationObjects), "2"(activationFlags));
        activator = (uint8_t *)(uintptr_t)activationObjects[source];
        if (activationFlags & 0x80)
            return;
        doorPath = PATH(door);
        __asm__("" : "=r"(doorPath) : "0"(doorPath));
        PathGetPoint(door, 0, &first);
        PathGetPoint(door, 1, &last);
        if (!((first.y < last.y && doorPath->direction == 1) ||
              (last.y < first.y && doorPath->direction == 0)))
            return;
        frame = *(uint8_t **)(*(uint8_t **)(door + 8) + 12);
        doorPos.x = *(int32_t *)(frame + 20);
        doorY = *(int32_t *)(frame + 24);
        doorPos.y = doorY;
        doorZ = *(volatile int32_t *)(frame + 28);
        __asm__("" : "=r"(doorY), "=r"(doorZ) : "0"(doorY), "1"(doorZ));
        doorY = -doorY;
        doorPos.y = doorY;
        doorPos.z = doorZ;
        frame = *(uint8_t **)(*(uint8_t **)(activator + 8) + 12);
        actorPos.x = *(int32_t *)(frame + 20);
        actorY = *(int32_t *)(frame + 24);
        actorPos.y = actorY;
        actorZ = *(volatile int32_t *)(frame + 28);
        __asm__("" : "=r"(actorY), "=r"(actorZ) : "0"(actorY), "1"(actorZ));
        actorY = -actorY;
        actorPos.y = actorY;
        actorPos.z = actorZ;
        if (actorY >= doorY)
            return;
        __asm__("" : : "m"(actorPos.z));
        door[0] |= 0x80;
        if (doorPath->direction == 0) {
            doorPath->point = 0;
            doorPath->direction = 1;
        } else {
            doorPath->point = 1;
            doorPath->direction = 0;
        }
        postDoorUse(22, 5, *(int32_t *)(msg + 4), OBJECT_ID(door), 0, 0, 0, 0);
    } else if (message == 16) {
        register uint32_t newFlags __asm__("$2");
        flags = door[0];
        if (flags & 4)
            return;
        newFlags = flags | 4;
        __asm__("" : "=r"(newFlags) : "0"(newFlags));
        door[0] = newFlags;
        if (!(newFlags & 0x10))
            goto autoUse;
        UseAddUseString(*(int32_t *)(msg + 12), door, 34);
    } else if (message == 17) {
        register uint32_t cleared __asm__("$2");
        flags = door[0];
        if (!(flags & 4))
            return;
        cleared = flags & 0xfb;
        __asm__("" : "=r"(cleared) : "0"(cleared));
        door[0] = cleared;
        cleared = flags & 0x10;
        __asm__("" : "=r"(cleared) : "0"(cleared));
        if (cleared)
            goto removeUse;
autoUse:
        if (kind != 15)
            return;
        postDoorUse(22, 5, *(int32_t *)(msg + 12), OBJECT_ID(door), 0, 0, 0, 0);
        return;
removeUse:
        UseRemoveUseString(*(int32_t *)(msg + 12), OBJECT_ID(door));
    } else if (message == 22) {
        register int32_t source __asm__("$4");
        register uint8_t enabled __asm__("$22");
        register int32_t link __asm__("$17");
        register uint8_t *linked __asm__("$16");
        source = *(int32_t *)(msg + 4);
        if ((uint32_t)source < (uint32_t)gLevelGameObjCount &&
            (uint32_t)(((uint8_t *)(uintptr_t)objects[source])[38] - 1) < 2)
            actor = source;
        else
            actor = OBJECT_ID(gPlayerInfo);
        if (kind == 15) {
            register uint8_t ready __asm__("$6") = 0;
            register uint32_t state __asm__("$4");
            register uint32_t stateByte __asm__("$2");
            register uint32_t previous __asm__("$5");
            register uint32_t toggled __asm__("$7");
            register uint32_t blocked __asm__("$2");
            register uint32_t closed __asm__("$3");
            __asm__("" : "=r"(ready) : "0"(ready));
            stateByte = door[1];
            previous = door[0];
            __asm__("" : "=r"(stateByte), "=r"(previous) : "0"(stateByte), "1"(previous));
            state = stateByte & 0x7f;
            blocked = previous & 8;
            __asm__("" : "=r"(blocked), "=r"(state) : "0"(blocked), "1"(state));
            toggled = state == 0;
            if (blocked) {
                register uint32_t packed __asm__("$2") = *(volatile uint32_t *)door;
                __asm__("" : "=r"(packed) : "0"(packed));
                closed = 4;
                __asm__("" : "=r"(packed), "=r"(closed) : "0"(packed), "1"(closed));
                if ((packed & 0x7f04) == closed)
                    goto pathReady;
                if (state != 0) {
                    blocked = previous & 4;
                    __asm__("" : "=r"(blocked) : "0"(blocked));
                    if (blocked)
                        goto checkReady;
pathReady:
                    ready = 1;
                }
            }
            __asm__("" : "=r"(ready) : "0"(ready));
checkReady:
            {
                register uint32_t readyByte __asm__("$2") = ready;
                __asm__("" : "=r"(readyByte) : "0"(readyByte));
                if (!readyByte)
                    goto pathDone;
            }
            {
                register uint32_t mask __asm__("$5");
                register uint32_t part __asm__("$8");
                link = OBJECT_ID(door);
                __asm__("" : "=r"(link) : "0"(link));
                part = 8;
                __asm__("" : "=r"(part) : "0"(part));
                mask = toggled & 0x7f;
                __asm__("" : "=r"(mask), "=r"(part) : "0"(mask), "1"(part));
                do {
                    linked = OBJECT(link);
                    if (linked && linked[38] == part) {
                        register uint32_t nextState __asm__("$2") = linked[1] & 0x80;
                        path = PATH(linked);
                        __asm__("" : "=r"(nextState) : "0"(nextState));
                        linked[1] = nextState | mask;
                        if (path->direction == 0) {
                            path->point = 0;
                            path->direction = 1;
                        } else {
                            path->point = 1;
                            path->direction = 0;
                        }
                    }
                    link = *(int32_t *)(RECORD(link) + 48);
                } while (link != -1);
            }
pathDone:
            ;
        }
        if (*(uint32_t *)door & 0x18)
            return;
        {
            register uint32_t oldFlags __asm__("$2") = door[0];
            link = OBJECT_ID(door);
            __asm__("" : "=r"(oldFlags), "=r"(link) : "0"(oldFlags), "1"(link));
            enabled = (oldFlags ^ 1) & 1;
        }
        __asm__("" : "=r"(enabled) : "0"(enabled));
        do {
            linked = OBJECT(link);
            if (linked && linked[38] == 8) {
                flags = linked[0];
                linked[0] = flags | 0x28;
                if (enabled) {
                    register uint32_t updated __asm__("$2") = flags | 0x29;
                    __asm__("" : "=r"(updated) : "0"(updated));
                    linked[0] = updated;
                }
                if (!(linked[0] & 2))
                    ObjectRemoveAndIgnoreBulletHoles(linked);
                OBJ_DORP_0BF4(linked, kind, sound);
                if (link == OBJECT_ID(door) || kind != 15)
                    OBJ_DORP_08A4(actor, linked, RECORD(link)[42], *(int16_t *)(RECORD(link) + 74));
            }
            link = *(int32_t *)(RECORD(link) + 48);
        } while (link != -1);
    } else if (message - 18 < 2) {
        register int32_t source __asm__("$6");
        if (door[0] & 8)
            return;
        source = *(int32_t *)(msg + 4);
        if ((uint32_t)source >= (uint32_t)gLevelGameObjCount ||
            (uint32_t)(((uint8_t *)(uintptr_t)objects[source])[38] - 1) >= 2)
            source = OBJECT_ID(gPlayerInfo);
        SysPostMessage(22, 5, source, OBJECT_ID(door), 0, 0, 0, 0);
    } else if (message == 47) {
        register uint32_t updated __asm__("$2");
        flags = door[0];
        if (!(flags & 0x10)) {
            updated = flags | 0x10;
            __asm__("" : "=r"(updated) : "0"(updated));
            door[0] = updated;
        }
    } else if (message == 25) {
        register uint32_t updated __asm__("$2");
        flags = door[0];
        if (flags & 0x10) {
            updated = flags & 0xef;
            __asm__("" : "=r"(updated) : "0"(updated));
            door[0] = updated;
        }
    } else if (message == 39) {
        **(uint32_t **)(msg + 12) = (door[1] & 0x80) ? (uint32_t)PATH(door)->point << 16 : 0;
        **(uint16_t **)(msg + 16) = door[0] | (door[1] << 8);
    } else if (message == 40) {
        register uint32_t state __asm__("$3");
        register uint32_t masked __asm__("$2");
        register uint32_t readByte __asm__("$2") = **(uint8_t **)(msg + 16);
        register uint32_t saved __asm__("$4");
        register uint8_t *source __asm__("$2");
        __asm__("" : "=r"(readByte) : "0"(readByte));
        door[0] = readByte;
        __asm__("" : : : "memory");
        source = *(uint8_t **)(msg + 16);
        saved = door[0];
        __asm__("" : "=r"(saved), "=r"(source) : "0"(saved), "1"(source));
        readByte = source[1];
        __asm__("" : "=r"(saved), "=r"(readByte) : "0"(saved), "1"(readByte));
        ((volatile uint8_t *)door)[1] = readByte;
        masked = saved & 8;
        __asm__("" : "=r"(masked) : "0"(masked) : "memory");
        if (masked) {
            masked = saved & 0xf7;
            __asm__("" : "=r"(masked) : "0"(masked) : "memory");
            state = ((volatile uint8_t *)door)[1];
            door[0] = masked;
            if (state & 0x7f)
                goto resetOpen;
            /* Keep this path's mask in the jump delay slot. */
            __asm__("" : "=r"(state) : "0"(state));
            masked = state & 0x80;
            goto setClosed;
        }
        __asm__("" : : : "memory");
        masked = saved & 4;
        __asm__("" : "=r"(masked) : "0"(masked));
        if (masked) {
            masked = saved & 0xfb;
            __asm__("" : "=r"(masked) : "0"(masked) : "memory");
            state = ((volatile uint8_t *)door)[1];
            door[0] = masked;
            if (state & 0x7f) {
resetOpen:
                masked = state & 0x80;
                __asm__("" : "=r"(masked) : "0"(masked));
                door[1] = masked;
                goto restoreVisual;
            }
resetClosed:
            __asm__("" : "=r"(state) : "0"(state));
            masked = state & 0x80;
            __asm__("" : "=r"(masked) : "0"(masked) : "memory");
setClosed:
            flags = door[0];
            __asm__("" : "=r"(flags) : "0"(flags));
            masked |= 1;
            __asm__("" : "=r"(masked) : "0"(masked));
            door[1] = masked;
            __asm__("" : : "m"(door[1]));
            door[0] = flags & 0xfe;
        }
restoreVisual:
        if (door[0] & 1) {
            animation = *(uint8_t *volatile *)(door + 8);
            animation[10] |= 0x40;
        } else {
            animation = *(uint8_t *volatile *)(door + 8);
            animation[10] &= 0xbf;
        }
        PATH(door)->point = *(int16_t *)(*(uint8_t **)(msg + 12) + 2);
        path = PATH(door);
        path->direction = path->point != 0;
        PathSetPositionToPoint(door, PATH(door)->point);
    } else if (message == 2) {
        DOORObjInit(door, kind);
    }

#undef PATH
#undef OBJECT
#undef RECORD
#undef OBJECT_ID
}

void OBJ_DORP_08A4(int32_t actor, uint8_t *object, int32_t event, int32_t parameter)
{
    typedef struct {
        uint8_t before[48];
        int32_t linked;
        uint8_t after[24];
    } DoorRecord;
    extern DoorRecord *DoorObjectRecords;
    extern uint8_t *DoorPrimaryActor;
    extern uint8_t *DoorSecondActor;
    extern uint8_t gMultiPlayerFlag;
    extern void DoorReadPathState(uint8_t *object, int32_t a, int32_t b, int32_t c,
                                  int32_t d, int32_t e, uint8_t *state);
    extern void OBJ_DORP_0CA4(uint8_t *object, int32_t event, int32_t parameter);
    extern void DoorRefreshActorUse(int32_t actor, int16_t object);
    uint8_t state[2];
    uint8_t *linked;
    int32_t index;
    uint8_t opening = 0;

    state[1] = 0;
    DoorReadPathState(object, 0, 1, 0, -1, -1, &state[0]);
    if (event == 15) {
        index = DoorObjectRecords[*(int16_t *)(object + 2)].linked;
        if (index != -1) {
            linked = (uint8_t *)(uintptr_t)gGobjArray[index];
            DoorReadPathState(linked, 0, 1, 0, -1, -1, &state[1]);
            if (state[0] != state[1]) {
                uint32_t *data = *(uint32_t **)(object + 12);
                uint32_t *peer = *(uint32_t **)(linked + 12);
                if (state[0]) {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    peer[0x12c / 4] = data[0x12c / 4];
                    low = object[1];
                    high = linked[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    linked[1] = high;
                } else {
                    register uint32_t low __asm__("$3");
                    register uint32_t high __asm__("$2");
                    data[0x12c / 4] = peer[0x12c / 4];
                    low = linked[1];
                    high = object[1];
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    low &= 0x7f;
                    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
                    high = (high & 0x80) | low;
                    __asm__ ("" : "=r"(high) : "0"(high));
                    object[1] = high;
                }
                if (!data[0x124 / 4]) {
                    data[0x124 / 4] = 1;
                    peer[0x124 / 4] = 1;
                } else {
                    data[0x124 / 4] = 0;
                    peer[0x124 / 4] = 0;
                }
            }
        }
    }

    if (!state[0] && !state[1]) {
        SysPostMessage(9, 4, actor, *(int16_t *)(object + 2), 0, 0, 0, 0);
        return;
    }

    index = *(int16_t *)(object + 2);
    {
        register uint32_t flags __asm__("$3") = object[1];
        register uint32_t high __asm__("$2");
        if (flags & 0x7f) {
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
        } else {
            __asm__ ("" : "=r"(flags) : "0"(flags));
            high = flags & 0x80;
            __asm__ ("" : "=r"(high) : "0"(high));
            high |= 1;
            __asm__ ("" : "=r"(high) : "0"(high));
            object[1] = high;
            opening = 1;
        }
    }
    do {
        linked = (uint8_t *)(uintptr_t)gGobjArray[index];
        if (linked && linked[0x26] == 8) {
            register uint32_t low __asm__("$3");
            register uint32_t high __asm__("$2");
            linked[0] &= ~8;
            __asm__ ("" : : : "memory");
            low = object[1];
            high = linked[1];
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            low &= 0x7f;
            __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
            high = (high & 0x80) | low;
            __asm__ ("" : "=r"(high) : "0"(high));
            linked[1] = high;
            __asm__ ("" : : : "memory");
            if (opening)
                linked[0] &= ~1;
            if (!(linked[0] & 2)) {
                linked[0] &= 0x7f;
                linked[0x24] |= 0x80;
            }
            OBJ_DORP_0CA4(linked, event, parameter);
            if (actor == *(int16_t *)(DoorPrimaryActor + 2)
                    || (gMultiPlayerFlag && actor == *(int16_t *)(DoorSecondActor + 2))) {
                DoorRefreshActorUse(actor, *(int16_t *)(linked + 2));
            }
        }
        if (event != 15)
            break;
        index = DoorObjectRecords[index].linked;
    } while (index != -1);
}

/* OBJ_DORP.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_dorp_* section symbols. */

/* AUTHORED name: OBJ_DORP.BNR +0x0BF4 (no SYPHON.MAP symbol). Anim flag 0x40 when flag 1 is set, then plays songs 0 and 1; bal caller +0x588. */
void OBJ_DORP_0BF4(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    if (gobj[0] & 1)
        (*(uint8_t **)(gobj + 8))[10] |= 0x40;
    ObjectPlaySong(a, b, 0, 0, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, 0, -1, gobj, 0);
}

/* AUTHORED name: OBJ_DORP.BNR +0x0CA4 (no SYPHON.MAP symbol). Posts message 1, clears anim flag 0x40 unless flag 1, swaps songs; bal caller +0xB2C. */
void OBJ_DORP_0CA4(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    if (!(gobj[0] & 1))
        (*(uint8_t **)(gobj + 8))[10] &= ~0x40;
    ObjectStopSong(a, b, 1, 0, -1);
    ObjectPlaySong(a, b, 2, 0, -1, gobj, 0);
}
