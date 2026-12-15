#include "sf/recovered.h"

void OBJ_ELEV_0000(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define FRAME(obj) (*(int32_t **)(ANIM(obj) + 12))
#define MOTION(obj) (*(uint8_t **)((obj) + 12))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
    extern void OBJ_ELEV_05C8(uint8_t *, int32_t, int32_t, int32_t);
    extern void OBJ_ELEV_07F8(uint8_t *, int32_t, int32_t, int32_t);
    extern void OBJ_ELEV_086C(uint8_t *, int32_t, int32_t, int32_t);
    extern void ELEVATORObjInit(uint8_t *, int32_t);
    extern int32_t PathObjectIsAtClosestPoint(uint8_t *, uint8_t *, int16_t, int16_t, uint8_t);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    register uint8_t *msg __asm__("$17") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t id __asm__("$18");
    register int32_t kind __asm__("$19");
    register int32_t slot __asm__("$20");
    register uint32_t message __asm__("$4");
    register SfAddress *objects __asm__("$5");
    register SfAddress *objectSlot __asm__("$4");
    register uint8_t *record __asm__("$2");
    register int32_t startMessage __asm__("$3");
    register uint8_t *activeObject __asm__("$4");
    register int32_t activeKind __asm__("$5");
    volatile int32_t point[4];
    volatile int32_t otherPoint[4];

    __asm__ ("" : "=r"(msg) : "0"(msg));
    id = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(id), "=r"(objects) : "0"(id), "1"(objects));
    {
        register uint8_t *info __asm__("$3") = gameObjectsInfo;
        register int32_t objectOffset __asm__("$2");
        __asm__ ("" : "=r"(info) : "0"(info), "r"(id));
        objectOffset = id * 4;
        objectSlot = (SfAddress *)((uintptr_t)objectOffset + (uintptr_t)objects);
        __asm__ ("" : "=r"(objectOffset), "=r"(objectSlot) : "0"(objectOffset), "1"(objectSlot));
        objectOffset = ((objectOffset + id) * 4 - id) * 4;
        record = (uint8_t *)((uintptr_t)objectOffset + (uintptr_t)info);
    }
    __asm__ ("" : "=r"(record) : "0"(record));
    startMessage = 9;
    __asm__ ("" : "=r"(startMessage) : "0"(startMessage));
    obj = (uint8_t *)(uintptr_t)*objectSlot;
    kind = record[0x2a];
    message = *(volatile uint16_t *)msg;
    slot = *(int16_t *)(record + 0x4a);
    __asm__ ("" : "=r"(obj), "=r"(kind), "=r"(message), "=r"(slot)
                : "0"(obj), "1"(kind), "2"(message), "3"(slot));

    if (message == startMessage) {
        int32_t sender;
        if (!MOTION(obj) || !(obj[0] & 8))
            return;
        sender = *(int32_t *)(msg + 4);
        if (HEALTH((uint8_t *)(uintptr_t)objects[sender]) > 0)
            OBJ_ELEV_05C8(obj, kind, slot, sender);
    } else if (message == 5) {
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
    } else if (message == 4) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message == 24) {
        register uint32_t flags __asm__("$3");
        register uint32_t nextTick __asm__("$2") = gExeTick;
        register uint32_t running __asm__("$2");
        uint8_t *actor;
        int32_t *frame;
        int32_t y, actorY;
        register int32_t depth __asm__("$2");
        register uint32_t busy __asm__("$3");
        flags = obj[0];
        __asm__ ("" : "=r"(nextTick), "=r"(flags) : "0"(nextTick), "1"(flags));
        nextTick++;
        __asm__ ("" : "=r"(nextTick) : "0"(nextTick));
        *(uint32_t *)(obj + 4) = nextTick;
        running = flags & 8;
        __asm__ ("" : "=r"(running) : "0"(running) : "memory");
        if (!running)
            return;
        busy = flags & 0x80;
        actor = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)];
        __asm__ ("" : "=r"(actor) : "0"(actor));
        if (busy)
            return;
        frame = FRAME(obj);
        point[0] = frame[5];
        y = frame[6];
        point[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        y = -y;
        point[1] = y;
        point[2] = depth;
        frame = FRAME(actor);
        otherPoint[0] = frame[5];
        actorY = frame[6];
        otherPoint[1] = actorY;
        {
            register int32_t actorDepth __asm__("$3") = frame[7];
            __asm__ ("" : "=r"(actorDepth) : "0"(actorDepth));
            actorY = -actorY;
            otherPoint[1] = actorY;
            *(int32_t *)&otherPoint[2] = actorDepth;
        }
        if (actorY < y) {
            uint8_t *motion = MOTION(obj);
            *(uint32_t *)(obj + 4) = 0;
            obj[0] |= 0x80;
            if (!*(uint32_t *)(motion + 0x12c)) {
                *(uint32_t *)(motion + 0x124) = 0;
                *(uint32_t *)(motion + 0x12c) = 1;
            } else {
                *(uint32_t *)(motion + 0x124) = 1;
                *(uint32_t *)(motion + 0x12c) = 0;
            }
        }
    } else if (message == 16) {
        obj[0] &= ~0x20;
        if ((uint8_t)PathObjectIsAtClosestPoint(obj, (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 12)],
                                              0, 1, 1)) {
            UseAddUseString(*(int32_t *)(msg + 12), obj, 33);
            SysPostMessage(33, 3, id, *(uint32_t *)(msg + 12), 0, 0, 0, 0);
        }
    } else if (message == 17) {
        if (!(obj[0] & 0x20)) {
            SysPostMessage(23, 4, id, *(uint32_t *)(msg + 12), 0, 0, 0, 0);
            UseRemoveUseString(*(int32_t *)(msg + 12), id);
        }
    } else if (message == 33) {
        uint32_t flags = obj[0];
        if (!(flags & 0x10)) {
            register uint32_t reached __asm__("$2");
            if (flags & 8)
                return;
            obj[0] = flags | 0x20;
            UseObject(*(int32_t *)(msg + 4), obj);
            reached = *(uint32_t *)(obj + 4) >= gExeTick;
            __asm__ ("" : "=r"(reached) : "0"(reached));
            if (reached) {
                OBJ_ELEV_07F8(obj, kind, slot, *(int32_t *)(msg + 4));
            } else {
                activeObject = obj;
                __asm__ ("" : "=r"(activeObject) : "0"(activeObject));
                activeKind = kind;
                goto activate;
            }
        } else {
            UseLockedStringMsg(*(int32_t *)(msg + 4), id, kind);
        }
    } else if (message == 18) {
        if (!(obj[0] & 8) &&
            !(uint8_t)PathObjectIsAtClosestPoint(obj, (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)],
                                               0, 1, 0)) {
            register uint32_t flags __asm__("$2");
            activeObject = obj;
            __asm__ ("" : "=r"(activeObject) : "0"(activeObject));
            flags = activeObject[0];
            __asm__ ("" : "=r"(flags) : "0"(flags));
            activeKind = kind;
            __asm__ ("" : "=r"(activeKind) : "0"(activeKind));
            activeObject[0] = flags | 0x20;
activate:
            OBJ_ELEV_086C(activeObject, activeKind, slot, *(int32_t *)(msg + 4));
        }
    } else if (message == 23) {
        obj[0] &= ~8;
    } else if (message == 47) {
        uint32_t flags = obj[0];
        if (!(flags & 0x10))
            obj[0] = flags | 0x10;
    } else if (message == 25) {
        uint32_t flags = obj[0];
        if (flags & 0x10)
            obj[0] = flags & ~0x10;
    } else if (message == 39) {
        register int32_t *frame __asm__("$4") = FRAME(obj);
        register int32_t y __asm__("$3");
        register int32_t depth __asm__("$2");
        __asm__ ("" : "=r"(frame) : "0"(frame));
        point[0] = frame[5];
        y = frame[6];
        __asm__ ("" : "=r"(y) : "0"(y));
        point[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        y = -y;
        point[1] = y;
        point[2] = depth;
        **(int32_t **)(msg + 12) = y;
        **(uint16_t **)(msg + 16) = obj[0] | (*(uint32_t *)(MOTION(obj) + 0x124) << 8);
    } else if (message == 40) {
        int32_t *frame = FRAME(obj);
        int32_t y;
        register int32_t depth __asm__("$3");
        otherPoint[0] = frame[5];
        y = frame[6];
        otherPoint[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        otherPoint[1] = -y;
        otherPoint[2] = depth;
        otherPoint[1] = **(int32_t **)(msg + 12);
        EGSFrameSetPosition(*(SfFrame **)(ANIM(obj) + 12), 0, (uint32_t *)otherPoint);
        obj[0] = **(uint8_t **)(msg + 16);
        *(uint32_t *)(MOTION(obj) + 0x124) = (*(uint8_t **)(msg + 16))[1];
        *(uint32_t *)(MOTION(obj) + 0x12c) = *(uint32_t *)(MOTION(obj) + 0x124) != 0;
        if (obj[0] & 8)
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    } else if (message == 2) {
        ELEVATORObjInit(obj, kind);
    }
#undef HEALTH
#undef MOTION
#undef FRAME
#undef ANIM
}

/* AUTHORED name: OBJ_ELEV.BNR +0x05C8 (no SYPHON.MAP symbol). Elevator path step: message 9 while moving, arrival/departure via +0x748/+0x7A0, stop handling and message 1 at the end via +0x990; bal callers +0xC4, +0x8E4. */
void OBJ_ELEV_05C8(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern uint32_t gExeTick;
    extern uint8_t gPathData_80114010[];
    extern void PathHandleEx(uint8_t *gobj, void *path, int32_t a, int32_t b, int32_t c, int32_t d, uint8_t *done);
    extern void OBJ_ELEV_0748(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_0990(uint8_t *gobj, int32_t a, int32_t b);
    uint8_t done;
    int32_t waiting;
    if (gobj[0] & 8) {
        PathHandleEx(gobj, gPathData_80114010, 1, 0, -1, -1, &done);
        if (!done) {
            SysPostMessage(9, 4, to, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            waiting = *(uint32_t *)(gobj + 4) >= gExeTick;
            if (!waiting) {
                if (gobj[0] & 2)
                    OBJ_ELEV_0748(gobj, to);
            } else if (!(*(uint32_t *)gobj & 0x82)) {
                OBJ_ELEV_07A0(gobj, to);
            }
        } else {
            OBJ_ELEV_0748(gobj, to);
            (*(uint8_t **)(gobj + 8))[0xA] &= ~0x40;
            gobj[0] &= ~0x88;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0x150000, 0, 0, 0);
            OBJ_ELEV_0990(gobj, a, b);
        }
    }
}

/* OBJ_ELEV.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_elev_* section symbols. */

/* AUTHORED name: OBJ_ELEV.BNR +0x0748 (no SYPHON.MAP symbol). Posts message 36 and clears flag 2; bal callers +0x690, +0x6C4. */
void OBJ_ELEV_0748(uint8_t *gobj, int32_t to)
{
    SysPostMessage(36, 5, *(int16_t *)(gobj + 2), to, 0, 0, 0, 0);
    gobj[0] &= ~2;
}

/* AUTHORED name: OBJ_ELEV.BNR +0x07A0 (no SYPHON.MAP symbol). Posts message 35 and sets flag 2; bal callers +0x6B4, +0x820. */
void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to)
{
    SysPostMessage(35, 5, *(int16_t *)(gobj + 2), to, 0, 0, 0, 0);
    gobj[0] |= 2;
}

/* AUTHORED name: OBJ_ELEV.BNR +0x07F8 (no SYPHON.MAP symbol). Calls +0x7A0, sets anim flag 0x40, calls +0x86C; bal caller +0x344. */
void OBJ_ELEV_07F8(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern void OBJ_ELEV_07A0(uint8_t *gobj, int32_t to);
    extern void OBJ_ELEV_086C(uint8_t *gobj, int32_t a, int32_t b, int32_t to);
    OBJ_ELEV_07A0(gobj, to);
    (*(uint8_t **)(gobj + 8))[10] |= 0x40;
    OBJ_ELEV_086C(gobj, a, b, to);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x086C (no SYPHON.MAP symbol). Elevator helper */
void OBJ_ELEV_086C(uint8_t *gobj, int32_t a, int32_t b, int32_t to)
{
    extern void OBJ_ELEV_090C(uint8_t *gobj, int32_t a, int32_t b);
    extern void OBJ_ELEV_05C8(uint8_t *gobj, int32_t a, int32_t b, int32_t to);
    int32_t v[3];
    int32_t *p = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14);
    v[0] = p[0];
    v[1] = p[1];
    v[2] = p[2];
    v[1] = -v[1];
    OBJ_ELEV_090C(gobj, a, b);
    gobj[0] |= 8;
    OBJ_ELEV_05C8(gobj, a, b, to);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x090C (no SYPHON.MAP symbol). Same body as OBJ_ELEF_0594; bal caller +0x8C4. */
void OBJ_ELEV_090C(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectPlaySong(a, b, 0, 0, -1, gobj, 0);
    ObjectPlaySong(a, b, 1, 0, 58, gobj, 0);
}

/* AUTHORED name: OBJ_ELEV.BNR +0x0990 (no SYPHON.MAP symbol). Same body as OBJ_ELEF_0618; bal caller +0x720. */
void OBJ_ELEV_0990(uint8_t *gobj, int32_t a, int32_t b)
{
    extern void ObjectStopSong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song);
    extern void ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d, int32_t song,
                               uint8_t *gobj, int32_t e);
    ObjectStopSong(a, b, 1, 0, 58);
    ObjectPlaySong(a, b, 2, 0, 59, gobj, 0);
}
