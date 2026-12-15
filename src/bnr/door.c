#include "sf/recovered.h"

void OBJ_DOOR_0000(uint8_t *packet)
{
#define RECORD(id) (gameObjectsInfo + (id) * 76)
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    typedef struct { int32_t x, y, z, pad; } DoorAngles;
    extern int32_t gLevelGameObjCount;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void OBJ_DOOR_0758(int32_t, uint8_t *, int32_t, int32_t);
    extern void OBJ_DOOR_0950(uint8_t *, int32_t);
    extern void OBJ_DOOR_0A58(uint8_t *, int32_t, int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern int32_t UseItemAlreadyInList(int32_t, int32_t);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    register uint8_t *msg __asm__("$21") = packet;
    register uint8_t *door __asm__("$18");
    register int32_t kind __asm__("$22");
    int32_t sound;
    register uint32_t message __asm__("$4");
    register SfAddress *objects __asm__("$5");
    register int32_t index __asm__("$2");
    register int32_t id __asm__("$6");
    register int32_t tickMessage __asm__("$3");
    register int32_t hideMessage __asm__("$3");
    register int32_t actor __asm__("$4");
    register uint32_t postKind __asm__("$4");
    register int32_t postId __asm__("$6");
    extern void postPrompt(uint32_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
        __asm__("SysPostMessage");

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    door = (uint8_t *)(uintptr_t)objects[index];
    {
        register int32_t offset __asm__("$2");
        register uint8_t *base __asm__("$3");
        register uint8_t *record __asm__("$2");
        __asm__ ("" : "=r"(door) : "0"(door));
        base = gameObjectsInfo;
        id = OBJECT_ID(door);
        __asm__ ("" : "=r"(id), "=r"(base) : "0"(id), "1"(base) : "memory");
        message = *(volatile uint16_t *)msg;
        __asm__ ("" : "=r"(id), "=r"(base), "=r"(message) : "0"(id), "1"(base), "2"(message));
        offset = id * 76;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
        __asm__ ("" : "=r"(record) : "0"(record));
        tickMessage = 9;
        __asm__ ("" : "=r"(tickMessage) : "0"(tickMessage));
        kind = record[42];
        sound = *(int16_t *)(record + 74);
        __asm__ ("" : "=r"(kind), "=r"(sound) : "0"(kind), "1"(sound));
    }

    if (message == tickMessage) {
        if (door[0] & 0x10)
            return;
        actor = *(int32_t *)(msg + 4);
        goto processDoor;
    } else if (message == 5) {
        if (!(door[0] & 2))
            CobjAddBulletCollisionBoxGobj(door, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)door, 1, 0, 1, 1);
    } else {
        hideMessage = 4;
        __asm__ ("" : "=r"(hideMessage) : "0"(hideMessage));
        if (message == hideMessage) {
            if (!(door[0] & 2))
                CobjRemoveBulletCollisionBoxGobj(door);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)door);
        } else if (message == 24) {
            if ((door[1] & 7) != hideMessage)
                SysPostMessage(24, 4, id, *(uint32_t *)(msg + 4), 0, 0, 0, 0);
        } else if (message == 16) {
            uint32_t flags = door[0];
            if (flags & 4)
                return;
            flags |= 4;
            door[0] = flags;
            if (flags & 0x10)
                goto addUse;
            if (!(flags & 0x20)) {
                postKind = 22;
                postId = OBJECT_ID(door);
                __asm__ ("" : "=r"(postId) : "0"(postId));
                goto prompt;
            }
            return;
addUse:
            UseAddUseString(*(int32_t *)(msg + 12), door, 34);
        } else if (message == 17) {
            uint32_t flags = door[0];
            if (!(flags & 4))
                return;
            door[0] = flags & 0xfb;
            if (flags & 0x10)
                goto removeUse;
            if (!(flags & 0x20)) {
                postKind = 23;
                postId = OBJECT_ID(door);
                __asm__ ("" : "=r"(postId) : "0"(postId));
prompt:
                postPrompt(postKind, 3, postId, *(uint32_t *)(msg + 12), 0, 0, 0, 0);
            }
            return;
removeUse:
            UseRemoveUseString(*(int32_t *)(msg + 12), OBJECT_ID(door));
        } else if (message == 22) {
            register int32_t source __asm__("$4");
            register int32_t user __asm__("$20");
            register int32_t link __asm__("$17");
            register int32_t offset __asm__("$19");
            if (*(uint32_t *)door & 0x18)
                return;
            source = *(int32_t *)(msg + 4);
            if ((uint32_t)source < (uint32_t)gLevelGameObjCount &&
                (uint32_t)(((uint8_t *)(uintptr_t)objects[source])[38] - 1) < 2)
                user = source;
            else
                user = OBJECT_ID(gPlayerInfo);
            __asm__ ("" : "=r"(user) : "0"(user));
            OBJ_DOOR_0A58(door, kind, sound);
            door[0] |= 8;
            if (!(door[0] & 2))
                ObjectRemoveAndIgnoreBulletHoles(door);
            if (kind == 101) {
                register int32_t i __asm__("$5");
                register int32_t recordOffset __asm__("$6");
                register int32_t glassType __asm__("$7");
                register int32_t count __asm__("$2") = gLevelGameObjCount;
                __asm__ ("" : "=r"(count) : "0"(count));
                i = 0;
                if (count > 0) {
                    glassType = 117;
                    __asm__ ("" : "=r"(glassType) : "0"(glassType));
                    recordOffset = 0;
                    do {
                        if (gameObjectsInfo[recordOffset + 42] == glassType) {
                            register int32_t slot __asm__("$3") = i * 4;
                            register SfAddress *objects __asm__("$2");
                            uint8_t *glass;
                            uint32_t visual;
                            uint32_t flags;
                            __asm__ ("" : "=r"(slot) : "0"(slot) : "memory");
                            objects = gGobjArray;
                            glass = *(uint8_t **)(slot + (uintptr_t)objects);
                            visual = glass[39];
                            flags = glass[0];
                            glass[39] = visual & 0xfd;
                            glass[0] = flags | 2;
                        }
                        count = gLevelGameObjCount;
                        __asm__ ("" : "=r"(count) : "0"(count));
                        ++i;
                        recordOffset += 76;
                    } while (i < count);
                }
            }
            door[0] |= 0x20;
            OBJ_DOOR_0950(door, user);
            {
                register int32_t recordOffset __asm__("$2");
                register uint8_t *records __asm__("$3");
                link = OBJECT_ID(door);
                __asm__ ("" : "=r"(link) : "0"(link) : "memory");
                records = gameObjectsInfo;
                __asm__ ("" : "=r"(records) : "0"(records));
                recordOffset = link * 19;
                goto loadLink;
                do {
                    register uint8_t *linked __asm__("$16");
                    register uint8_t **slot __asm__("$2") =
                        (uint8_t **)(offset + (uintptr_t)gGobjArray);
                    __asm__ ("" : "=r"(slot) : "0"(slot));
                    linked = *slot;
                    {
                        register int32_t shiftInput __asm__("$17") = link;
                        __asm__ ("" : "=r"(shiftInput) : "0"(shiftInput));
                        recordOffset = shiftInput * 4;
                    }
                    if (!linked)
                        goto scaledLink;
                    {
                        register uint32_t type __asm__("$3") = linked[38];
                        register uint32_t doorType __asm__("$2");
                        register int32_t shiftInput __asm__("$17") = link;
                        __asm__ volatile ("" : "=r"(type) : "0"(type));
                        __asm__ ("" : "=r"(shiftInput) : "0"(shiftInput));
                        doorType = 8;
                        if (type != doorType) {
                            recordOffset = shiftInput * 4;
                            goto scaledLink;
                        }
                    }
                    {
                        register int32_t linkedActor __asm__("$4");
                        register uint8_t *record __asm__("$2");
                        register int32_t scaledOffset __asm__("$2");
                        register uint8_t *recordBase __asm__("$3");
                        linked[0] |= 0x28;
                        OBJ_DOOR_0950(linked, user);
                        linkedActor = user;
                        if (!(linked[0] & 2)) {
                            __asm__ ("" : : "r"(linkedActor));
                            ObjectRemoveAndIgnoreBulletHoles(linked);
                            linkedActor = user;
                        }
                        __asm__ ("" : "=r"(linkedActor) : "0"(linkedActor) : "memory");
                        scaledOffset = 4 * (offset + link) - link;
                        __asm__ ("" : "=r"(scaledOffset) : "0"(scaledOffset) : "memory");
                        recordBase = gameObjectsInfo;
                        __asm__ ("" : "=r"(scaledOffset), "=r"(recordBase) : "0"(scaledOffset), "1"(recordBase));
                        record = (uint8_t *)(4 * scaledOffset + (uintptr_t)recordBase);
                        __asm__ ("" : "=r"(record) : "0"(record));
                        OBJ_DOOR_0758(linkedActor, linked, record[42], *(int16_t *)(record + 74));
                    }
                    {
                        register int32_t shiftInput __asm__("$17") = link;
                        __asm__ ("" : "=r"(shiftInput) : "0"(shiftInput));
                        recordOffset = shiftInput * 4;
                    }
scaledLink:
                    recordOffset = 4 * (recordOffset + link) - link;
                    __asm__ ("" : "=r"(recordOffset) : "0"(recordOffset) : "memory");
                    records = gameObjectsInfo;
loadLink:
                    link = *(int32_t *)(4 * recordOffset + (uintptr_t)records + 48);
                    offset = link * 4;
                } while (link != -1);
            }
            source = *(int32_t *)(msg + 4);
            if (source == OBJECT_ID(gPlayerInfo) ||
                (gMultiPlayerFlag && source == OBJECT_ID(sf_gPlayer2Info))) {
                if ((uint8_t)UseItemAlreadyInList(source, OBJECT_ID(door)))
                    SysPostMessage(23, 3, OBJECT_ID(door), user, 0, 0, 0, 0);
            }
            actor = user;
            goto processDoor;
        } else if (message - 18 < 2) {
            register int32_t source __asm__("$4");
            register int32_t user __asm__("$16");
            if (door[0] & 8)
                return;
            source = *(int32_t *)(msg + 4);
            if ((uint32_t)source < (uint32_t)gLevelGameObjCount &&
                (uint32_t)(((uint8_t *)(uintptr_t)objects[source])[38] - 1) < 2)
                user = source;
            else
                user = OBJECT_ID(gPlayerInfo);
            __asm__ ("" : "=r"(user) : "0"(user));
            door[0] |= 8;
            if (!(door[0] & 2))
                ObjectRemoveAndIgnoreBulletHoles(door);
            OBJ_DOOR_0A58(door, kind, sound);
            actor = user;
processDoor:
            OBJ_DOOR_0758(actor, door, kind, sound);
        } else if (message == 47) {
            uint32_t flags = door[0];
            if (!(flags & 0x10))
                door[0] = flags | 0x10;
        } else if (message == 25) {
            uint32_t flags = door[0];
            if (flags & 0x10)
                door[0] = flags & 0xef;
        } else if (message == 39) {
            uint32_t flags = door[0];
            if (flags & 1)
                door[0] = flags ^ 0x40;
            **(uint16_t **)(msg + 16) = door[0] | (door[1] << 8);
            flags = door[0];
            if (flags & 1)
                door[0] = flags ^ 0x40;
        } else if (message == 40) {
            DoorAngles angles;
            struct { DoorAngles previous; int32_t scratch[2]; } state;
            register uint32_t readByte __asm__("$2") = **(uint8_t **)(msg + 16);
            register uint32_t flags __asm__("$3");
            register uint8_t *source __asm__("$2");
            __asm__ ("" : "=r"(readByte) : "0"(readByte));
            door[0] = readByte;
            __asm__ ("" : : : "memory");
            source = *(uint8_t **)(msg + 16);
            flags = door[0];
            __asm__ ("" : "=r"(flags), "=r"(source) : "0"(flags), "1"(source));
            readByte = source[1];
            __asm__ ("" : "=r"(flags), "=r"(readByte) : "0"(flags), "1"(readByte));
            door[1] = readByte;
            if (flags & 8) {
                readByte = flags & 0xf7;
                __asm__ ("" : "=r"(readByte) : "0"(readByte));
                door[0] = readByte ^ 1;
            }
            if (!(door[0] & 1))
                return;
            memset(&state.previous, 0, sizeof(state.previous));
            state.previous.x = 0;
            {
                register int32_t angle __asm__("$3") = 1024;
                if (!(door[0] & 0x40)) {
                    angle = -1024;
                    __asm__ ("" : "=r"(angle) : "0"(angle));
                }
                state.previous.y = angle;
            }
            state.previous.z = 0;
            angles = state.previous;
            EGSFrameRotateLocalYXZ(*(SfFrame **)(*(uint8_t **)(door + 8) + 12), &angles);
            __asm__ ("" : : "m"(state));
            door[0] ^= 0x40;
        } else if (message == 2) {
            DOORObjInit(door, kind);
        }
    }
#undef OBJECT_ID
#undef RECORD
}

/* AUTHORED name: OBJ_DOOR.BNR +0x0758 (no SYPHON.MAP symbol); bal callers +0x428, +0x59C. */
void OBJ_DOOR_0758(int32_t sender, uint8_t *gobj, int32_t a, int32_t b)
{
    extern void OBJ_DOOR_0B04(uint8_t *gobj, int32_t a, int32_t b);
    extern void ElevatorDoorStopCheck(int32_t sender, int32_t door);
    extern uint8_t *gPlayerInfo, *D_8012AAD0;
    struct Rotation { int32_t x, y, z, pad; } rotation, initial;
    uint8_t wide;
    register uint32_t count __asm__("$2");
    register uint32_t countdown __asm__("$3");
    register int32_t pause __asm__("$4");

    memset(&initial, 0, sizeof(initial));
    initial.x = 0;
    initial.y = !(gobj[0] & 0x40) ? -170 : 170;
    initial.z = 0;
    rotation = initial;
    wide = IsWideDoor(gobj);
    if (wide)
        rotation.y = !(gobj[0] & 0x40) ? -68 : 68;
    EGSFrameRotateLocalYXZ(*(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), &rotation);
    count = gobj[1];
    countdown = (count & 0x7f) - 1;
    count = (count & 0x80) | (countdown & 0x7f);
    gobj[1] = count;
    if (count & 0x7f)
        SysPostMessage(9, 4, sender, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    else {
        gobj[0] = (gobj[0] ^ 0x41) & ~8;
        pause = !wide ? 6 : 15;
        count = pause | (gobj[1] & 0x80);
        gobj[1] = count;
        if (!(gobj[0] & 2))
            gobj[36] |= 0x80;
        OBJ_DOOR_0B04(gobj, a, b);
        if (sender == *(int16_t *)(gPlayerInfo + 2) ||
            (gMultiPlayerFlag && sender == *(int16_t *)(D_8012AAD0 + 2)))
            ElevatorDoorStopCheck(sender, *(int16_t *)(gobj + 2));
    }
}

/* AUTHORED name: OBJ_DOOR.BNR +0x0950 (no SYPHON.MAP symbol). Door side test: sign of the object's offset along the door frame's z axis sets or clears flag 0x40; bal callers +0x374, +0x3DC. */
void OBJ_DOOR_0950(uint8_t *door, int32_t id)
{
    struct V4 { int32_t x, y, z, pad; };
    struct DoorFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; };
    struct DoorFrame *frame;
    int32_t axis[3];
    int32_t origin[3];
    struct V4 pos;
    frame = *(struct DoorFrame **)(*(uint8_t **)(door + 8) + 0xC);
    axis[0] = frame->m[0][2];
    axis[1] = frame->m[1][2];
    axis[2] = frame->m[2][2];
    axis[1] = -axis[1];
    origin[0] = frame->t[0];
    origin[1] = frame->t[1];
    origin[2] = frame->t[2];
    origin[1] = -origin[1];
    pos = **(struct V4 **)((uint8_t *)(uintptr_t)gGobjArray[id] + 0xC);
    if ((pos.x - origin[0]) * axis[0] + (pos.z - origin[2]) * axis[2] > 0)
        door[0] &= ~0x40;
    else
        door[0] |= 0x40;
}

/* OBJ_DOOR.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_door_* section symbols. */

/* AUTHORED name: OBJ_DOOR.BNR +0x0A58 (no SYPHON.MAP symbol). Door songs by state flag 2; bal callers +0x2A8, +0x588. */
void OBJ_DOOR_0A58(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    if (!(gobj[0] & 2))
        ObjectPlaySong(a, b, 0, 0, 4, gobj, 0);
    else
        ObjectPlaySong(a, b, 0, -1, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, -1, -1, gobj, 0);
}

/* AUTHORED name: OBJ_DOOR.BNR +0x0B04 (no SYPHON.MAP symbol). Posts message 1 and swaps the door songs; bal caller +0x8CC. */
void OBJ_DOOR_0B04(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    ObjectStopSong(a, b, 1, -1, -1);
    ObjectPlaySong(a, b, 2, -1, -1, gobj, 0);
}
