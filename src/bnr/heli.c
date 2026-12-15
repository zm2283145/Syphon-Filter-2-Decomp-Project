#include "sf/recovered.h"

void OBJ_HELI_0000(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define MOVE(obj) (*(uint8_t **)((obj) + 12))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern int32_t gRotationPitch_8011F710;
    extern uint8_t OBJ_HELI_127C(uint8_t *, int32_t, int32_t, uint32_t, uint32_t,
                                int32_t, int32_t, int32_t, int32_t, int32_t, int32_t,
                                int32_t, int32_t);
    extern void OBJ_HELI_1EC0(uint8_t *, int32_t, uint8_t *, uint32_t, int32_t);
    extern void OBJ_HELI_19D8(uint8_t *);
    extern void OBJ_HELI_1A40(uint8_t *);
    extern void OBJ_HELI_1C08(uint8_t *, uint8_t *);
    extern void OBJ_HELI_05E0(uint8_t *, int32_t);
    extern void OBJ_HELI_0984(uint8_t *, int32_t, uint8_t);
    extern void HELICOPTERObjInit(uint8_t *, int32_t);
    extern void MovementAddGobj(uint8_t *);
    extern void MovementRemoveGobj(uint8_t *);
    extern void MovementGobjAttachToParent(uint8_t *, uint8_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    extern void ObjectRadarAdd(int16_t);
    extern void ObjectRadarRemove(int16_t);
    extern void ObjectStopAmbientSoundCheck(int32_t, int32_t, int32_t);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int, uint32_t (*)(uint32_t, int32_t),
                                                 void (*)(uint8_t *, int));
    extern void ObjectForceAnimDisplayState(uint8_t *, int);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void GSDeleteAnim(uint8_t *);
    extern void postAgain(uint32_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
        __asm__("SysPostMessage");
    register uint8_t *msg __asm__("$16") = packet;
    register uint8_t *obj __asm__("$17");
    register uint32_t message __asm__("$6");
    register int32_t kind __asm__("$4");
    register int32_t sound __asm__("$5");
    register int32_t index __asm__("$2");
    register SfAddress *objects __asm__("$8");
    register int32_t id __asm__("$3");
    register int32_t firstMessage __asm__("$3");
    register uint32_t postKind __asm__("$4");
    register uint32_t laterMessage __asm__("$6");
    uint8_t done;

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    obj = (uint8_t *)(uintptr_t)objects[index];
    id = OBJECT_ID(obj);
    __asm__ ("" : "=r"(id) : "0"(id) : "memory");
    message = *(volatile uint16_t *)msg;
    __asm__ ("" : "=r"(id), "=r"(message) : "0"(id), "1"(message) : "memory");
    {
        register int32_t offset __asm__("$2") = id * 19;
        register uint8_t *base __asm__("$3");
        register uint8_t *record __asm__("$2");
        __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
        base = gameObjectsInfo;
        __asm__ ("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
        offset *= 4;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
        __asm__ ("" : "=r"(record) : "0"(record));
        firstMessage = 9;
        __asm__ ("" : "=r"(firstMessage) : "0"(firstMessage));
        kind = record[42];
        sound = *(int16_t *)(record + 74);
        __asm__ ("" : "=r"(kind), "=r"(sound) : "0"(kind), "1"(sound));
    }
    laterMessage = message;
    __asm__ ("" : "=r"(laterMessage) : "0"(laterMessage));

    if (message == firstMessage) {
        uint8_t *movement = MOVE(obj);
        if (!movement || !(obj[0] & 8))
            return;
        if (HEALTH(obj) > 0) {
            register int32_t updateMode __asm__("$5") = 2;
            register uint8_t *updateObject __asm__("$4") = obj;
            __asm__ ("" : "=r"(updateMode), "=r"(updateObject) : "0"(updateMode), "1"(updateObject));
            movement[258] = 0;
            if (!OBJ_HELI_127C(updateObject, updateMode, 0, 0xe660, 0xa000, 32, 614, 7, 7, 307, 0, 15, 0)) {
                if (gRotationPitch_8011F710 < 128)
                    ++gRotationPitch_8011F710;
                postKind = 9;
                goto again;
            }
            obj[0] &= ~8;
            MovementRemoveGobj(obj);
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)OBJECT_ID(obj) | 0x150000, 0, 0, 0);
            if (obj[39] & 0x20)
                ObjectRadarRemove(OBJECT_ID(obj));
        } else {
            done = 0;
            OBJ_HELI_1EC0(obj, sound, &done, 512, 8192);
            postKind = 9;
            if (done)
                return;
            __asm__ ("" : "=r"(postKind) : "0"(postKind));
            goto again;
        }
    } else if (message == 5) {
        uint32_t flags = obj[0] | 0x40;
        obj[0] = flags;
        if (!(flags & 0x80)) {
            if (obj[39] & 0x20)
                ObjectRadarAdd(OBJECT_ID(obj));
        } else if (!(flags & 8)) {
            OBJ_HELI_19D8(obj);
        }
        ObjectHierarchialPartsProcessing(obj, 1, ObjectHelicopterPartsCheck, ObjectForceAnimDisplayState);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
    } else if (message == 4) {
        uint32_t flags = obj[0];
        obj[0] = flags & 0xbf;
        if (!(flags & 0x80)) {
            if (obj[39] & 0x20)
                ObjectRadarRemove(OBJECT_ID(obj));
        } else if (!(flags & 8)) {
            OBJ_HELI_1A40(obj);
        }
        ObjectHierarchialPartsProcessing(obj, 0, ObjectHelicopterPartsCheck, ObjectForceAnimDisplayState);
        CobjRemoveBulletCollisionBoxGobj(obj);
    } else if (message == 24) {
        if (obj[0] & 8)
            OBJ_HELI_1C08(obj, (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)]);
    } else if (message == 12) {
        if (HEALTH(obj) > 0)
            return;
        if (obj[0] & 0x40)
            ObjectStopAmbientSoundCheck(kind, sound, 1);
        if (!(obj[0] & 0x80))
            OBJ_HELI_05E0(obj, *(int32_t *)(msg + 4));
        if (obj[39] & 0x20)
            ObjectRadarRemove(OBJECT_ID(obj));
        MOVE(obj)[258] = 2;
    } else {
        if (message != 18)
            goto notAttach;
        {
            register int32_t index __asm__("$4") = *(int32_t *)(msg + 4);
            register int32_t offset __asm__("$2");
            register uint32_t mask __asm__("$7");
            uint8_t *attached;
            uint32_t *state;
            uint8_t *movement;
            __asm__ ("" : "=r"(index) : "0"(index));
            if (index == -1)
                return;
            mask = ~0x800000u;
            __asm__ ("" : "=r"(mask), "=r"(index) : "0"(mask), "1"(index));
            offset = index * 4;
            __asm__ ("" : "=r"(offset) : "0"(offset));
            attached = *(uint8_t **)(offset + (uintptr_t)objects);
            state = *(uint32_t **)(attached + 28);
            *state = (*state | 0x20000) & mask;
            MovementGobjAttachToParent(attached, obj);
            EGSFrameUpdateHierarchy(*(SfFrame **)(ANIM(obj) + 12));
            movement = MOVE(attached);
            *(uint32_t *)(movement + 260) &= ~0x200u;
            *(int32_t *)(gameObjectsInfo + OBJECT_ID(attached) * 76 + 48) = OBJECT_ID(obj);
        }
        return;
notAttach:
        if (message == 27) {
            GSDeleteAnim(ANIM(obj));
            return;
        }
        goto finalMessages;
    }
    return;

finalMessages:
    if (message == 39 || laterMessage == 40)
        return;
    if (message == 16) {
        int32_t id;
        if (HEALTH(obj) <= 0 || (*(uint32_t *)obj & 0x8028) != 0x8000)
            return;
        obj[0] |= 0x28;
        MovementAddGobj(obj);
        postKind = 9;
again:
        id = OBJECT_ID(obj);
        postAgain(postKind, 4, id, id, 0, 0, 0, 0);
    } else if (message == 2) {
        uint32_t flags;
        HELICOPTERObjInit(obj, 45);
        gRotationPitch_8011F710 = 0;
        flags = obj[1];
        obj[0] &= ~0x10;
        *(uint32_t *)(obj + 4) &= 0xffff0fff;
        if (flags & 0x80)
            OBJ_HELI_0984(obj, 2, 0);
    }
#undef OBJECT_ID
#undef HEALTH
#undef MOVE
#undef ANIM
}

/* AUTHORED name: OBJ_HELI.BNR +0x0568 (no SYPHON.MAP symbol). Destroys the referenced object when it is alive and not the caller; bal callers +0x790, +0x7A4. */
void OBJ_HELI_0568(uint8_t *attacker, uint8_t *gobj, int32_t unused, int32_t ref)
{
    extern uint8_t *ObjectMatchToRefID(int32_t id, int16_t ref);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    uint8_t *target = ObjectMatchToRefID(*(int16_t *)(gobj + 2), ref);
    if (*(int16_t *)(target + 2) != *(int16_t *)(gobj + 2)
        && *(int16_t *)(*(uint8_t **)(target + 0x18) + 8) > 0)
        DamageGOBJDestroy(target, attacker, 16);
}

/* AUTHORED name: OBJ_HELI.BNR +0x05E0 (no SYPHON.MAP symbol). Computes an aim vector from the helicopter frame matrix and the selected target point. */
void OBJ_HELI_05E0(uint8_t *gobj, int32_t idx)
{
    typedef struct { int32_t x, y, z, pad; } HeliVec;
    extern uint8_t D_80114030[];
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void sf_func_80017F3C(uint8_t *obj);
    extern void sf_func_800171C0(uint8_t *gobj);
    extern void sf_func_800463C0(HeliVec *pos, int32_t a, int32_t idx);
    extern void sf_func_80070520(int32_t a, HeliVec *pos, uint8_t *tab, int32_t b, int32_t c);
    extern void OBJ_HELI_0568(uint8_t *other, uint8_t *gobj, int32_t a, int32_t b);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    HeliVec d;
    HeliVec a;
    HeliVec t;
    HeliVec r;
    uint8_t *p;
    uint8_t *o;

    p = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    a.x = *(int32_t *)(p + 0x14);
    a.y = *(int32_t *)(p + 0x18);
    a.z = *(int32_t *)(p + 0x1C);
    a.y = -a.y;
    gobj[0] |= 0x80;
    if ((*(uint8_t **)(gobj + 8))[0xA] & 8) {
        sf_func_80017F3C(*(uint8_t **)(gobj + 8));
        sf_func_800171C0(gobj);
    }
    sf_func_800463C0(&a, 0x1000, idx);
    p = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    r.x = *(int16_t *)(p + 4);
    r.y = *(int16_t *)(p + 0xA);
    r.z = *(int16_t *)(p + 0x10);
    r.y = -r.y;
    d.x = EGSMathFIXMul(r.x, 0x100);
    d.y = EGSMathFIXMul(r.y, 0x100);
    d.z = EGSMathFIXMul(r.z, 0x100);
    t.x = a.x + d.x;
    t.y = a.y + d.y;
    t.z = a.z + d.z;
    sf_func_80070520(-1, &t, D_80114030, 0x1000, 0);
    t.x = a.x - d.x;
    t.y = a.y - d.y;
    t.z = a.z - d.z;
    sf_func_80070520(-1, &t, D_80114030, 0x1000, 0);
    o = (uint8_t *)gGobjArray[idx];
    OBJ_HELI_0568(o, gobj, 0, 0x19);
    OBJ_HELI_0568(o, gobj, 0, 0x2E);
    OBJ_HELI_19D8(gobj);
}

/* AUTHORED name: OBJ_HELI.BNR +0x07D4 (no SYPHON.MAP symbol). Path point fetch by mode (pointer table or inline 12-byte entries); bal callers +0xBA0, +0xBB4, +0xD18. */
void OBJ_HELI_07D4(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
{
    switch (mode) {
    case 1:
        out[0] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8);
        out[1] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 2);
        out[2] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 4);
        break;
    case 2:
        out[0] = *(int16_t *)(path + index * 12);
        out[1] = *(int16_t *)(path + index * 12 + 2);
        out[2] = *(int16_t *)(path + index * 12 + 4);
        break;
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0870 (no SYPHON.MAP symbol). Path index step: next index (or -1 at the end) or the entry's signed byte; bal caller +0xB7C. */
int32_t OBJ_HELI_0870(uint8_t *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index == *(int32_t *)path - 1)
            return -1;
        return index + 1;
    case 2:
        return *(int8_t *)(path + index * 12 + 8);
    }
    return -1;
}

/* AUTHORED name: OBJ_HELI.BNR +0x08CC (no SYPHON.MAP symbol). Path node test by mode (LevelGetPathInfo); bal callers +0xE00, +0x1208. */
uint8_t OBJ_HELI_08CC(uint8_t *gobj, int32_t mode, int32_t value)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    int32_t count;
    uint8_t *points;
    uint8_t *data;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    data = *(uint8_t **)(gobj + 12);
    switch (mode) {
    case 1:
        return value == *(int32_t *)(data + 0x124);
    case 2:
        if (value == 0)
            return 0;
        return value == (*(uint16_t *)(points + *(int32_t *)(data + 0x124) * 12 + 6) & 0xF);
    }
    return 0;
}

void OBJ_HELI_0984(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t OBJ_HELI_0D8C(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void OBJ_HELI_0E54(uint8_t *gobj, SfOffset4 *out);
    SfOffset4 current, target, velocity;

    OBJ_HELI_0B20(gobj, mode, 1);
    if (updateVelocity) {
        OBJ_HELI_0D8C(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        OBJ_HELI_0E54(gobj, &target);
        velocity.word[0] = target.word[0] - current.word[0];
        velocity.word[1] = target.word[1] - current.word[1];
        velocity.word[2] = target.word[2] - current.word[2];
        GTEMath_VectorNormal(velocity.word, velocity.word);
        {
            int32_t x = EGSMathFIXMul(velocity.word[0],
                *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
            register int32_t id __asm__("$5") = *(int16_t *)(gobj + 2);
            register int32_t y __asm__("$4") = velocity.word[1];
            int32_t factor;
            /* The retail schedule stores the scaled X in the second call's delay slot. */
            __asm__("" : "=r"(id), "=r"(y) : "0"(id), "1"(y));
            factor = *(int16_t *)(gameObjectsInfo + id * 76 + 40);
            velocity.word[0] = x;
            velocity.word[1] = EGSMathFIXMul(y, factor);
        }
        velocity.word[2] = EGSMathFIXMul(velocity.word[2],
            *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
        *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 96) = velocity;
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0B20 (no SYPHON.MAP symbol). Path segment setup: next node via +0x870, endpoints via +0x7D4, delta and length into the object data; bal callers +0x9A4, +0xE18. Byte-identical twin OBJ_PARA_26C0. */
int32_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *length);
    extern int32_t OBJ_HELI_0870(uint8_t *path, int32_t mode, int32_t index);
    extern void OBJ_HELI_07D4(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 from;
    struct V4 to;
    struct V4 delta;
    int32_t count;
    uint8_t *points;
    int32_t length;
    int32_t index;
    int32_t next;
    int32_t done;
    uint8_t *data;
    done = 0;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    index = 0;
    data = *(uint8_t **)(gobj + 0xC);
    if (!restart)
        index = *(int32_t *)(data + 0x124);
    next = OBJ_HELI_0870(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    OBJ_HELI_07D4(points, mode, index, &from.x);
    OBJ_HELI_07D4(points, mode, next, &to.x);
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    EGSMath_VectorModulus(&delta, &length);
    *(int32_t *)(data + 0x124) = next;
    *(struct V4 *)(data + 0x130) = from;
    *(int32_t *)(data + 0x140) = length;
    *(struct V4 *)(data + 0x144) = delta;
    *(int32_t *)(data + 0x128) = 0;
    return done;
}

/* AUTHORED name: OBJ_HELI.BNR +0x0C70 (no SYPHON.MAP symbol). Aims the helicopter at its target object: reads the target position, scales the offset with FIX multiply/divide and hands it to OBJ_HELI_07D4. */
void OBJ_HELI_0C70(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } HeliVec;
    extern void sf_func_8002D3A8(int16_t id, int32_t *first, int32_t *second);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void OBJ_HELI_07D4(int32_t data, int32_t arg, int32_t c, HeliVec *out);
    HeliVec d;
    HeliVec r;
    HeliVec v;
    HeliVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    sf_func_8002D3A8(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(HeliVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    OBJ_HELI_07D4(t[1], arg, c, &r);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(HeliVec *)(gobj + 0x130) = d;
}

/* AUTHORED name: OBJ_HELI.BNR +0x0D8C (no SYPHON.MAP symbol). Advances the path position (clamped) and continues via +0xC70 or finishes via +0xB20; retail calls +0x8CC with only two arguments set. bal callers +0x9C4, +0xF0C. */
uint8_t OBJ_HELI_0D8C(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t OBJ_HELI_08CC(uint8_t *gobj, int32_t mode);
    extern uint8_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_HELI_0C70(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;
    (void)selector;
    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !OBJ_HELI_08CC(gobj, mode))
        result = OBJ_HELI_0B20(gobj, mode, 0);
    else
        OBJ_HELI_0C70(gobj, mode);
    return result;
}

/* OBJ_HELI.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_heli_* section symbols. */

/* AUTHORED name: OBJ_HELI.BNR +0x0E54 (no SYPHON.MAP symbol). Copies the 16-byte block at data+0x130 to out; bal callers +0x9F8, +0xF1C. */
void OBJ_HELI_0E54(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_HELI.BNR +0x0E84 (no SYPHON.MAP symbol). data+0x128 >= data+0x140; bal caller +0x122C. */
int32_t OBJ_HELI_0E84(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}

int32_t OBJ_HELI_0EA4(uint8_t *gobj, int32_t mode, int32_t selector, int32_t tolerance,
                       int32_t limit, int32_t gain, int32_t damping, int32_t *change)
{
    struct Scratch {
        SfOffset4 target;
        SfOffset4 current;
        volatile int32_t input[4];
        volatile int32_t drag[4];
        uint32_t normal[4];
        volatile int32_t velocity[4];
        volatile int32_t total[4];
        volatile int32_t dot;
        int32_t unused84;
        volatile uint8_t active;
        uint8_t unused89[7];
    } scratch;
    extern uint8_t OBJ_HELI_0D8C(uint8_t *, int32_t, int32_t);
    extern void OBJ_HELI_0E54(uint8_t *, SfOffset4 *);
    extern uint8_t OBJ_HELI_08CC(uint8_t *, int32_t, int32_t);
    extern int32_t OBJ_HELI_0E84(uint8_t *);
    register uint8_t *object __asm__("$19") = gobj;
    register int32_t pathMode __asm__("$22") = mode;
    register int32_t maxError __asm__("$20");
    register int32_t maxChange __asm__("$21");
    register int32_t scale __asm__("$16");
    register int32_t resist __asm__("$17");
    register int32_t *delta __asm__("$18") = change;
    register uint8_t *firstObject __asm__("$4") = gobj;
    register int32_t firstSelector __asm__("$6") = selector;
    int32_t pathSelector;
    register int32_t reached __asm__("$18");
    register int32_t totalX __asm__("$6");
    register int32_t totalY __asm__("$5");
    register int32_t totalZ __asm__("$4");
    register int32_t comparison __asm__("$2");
    int32_t dz;

#define OBJECT_DATA() (*(uint8_t *volatile *)(object + 12))
#define DATA_WORD(offset) (*(int32_t *)(OBJECT_DATA() + (offset)))
#define COPY_WORDS(output, pointer) (*(SfOffset4 *)(output) = *(const SfOffset4 *)(pointer))
    /* Keep the selector in a2 until the first call's delay slot; GCC saves s8 before binding the tolerance. */
    __asm__ ("" : : "r"(firstSelector) : "$30", "$20");
    __asm__ ("" : "=r"(object), "=r"(pathMode), "=r"(firstSelector)
                : "0"(object), "1"(pathMode), "2"(firstSelector));
    maxError = tolerance;
    __asm__ ("" : "=r"(maxError) : "0"(maxError));
    maxChange = limit;
    __asm__ ("" : "=r"(maxChange) : "0"(maxChange), "r"(maxError));
    scale = gain;
    resist = damping;
    __asm__ ("" : "=r"(scale), "=r"(resist)
                : "0"(scale), "1"(resist), "r"(maxError), "r"(maxChange));
    COPY_WORDS(&scratch.current, OBJECT_DATA());
    __asm__ ("" : "=r"(delta) : "0"(delta));
    __asm__ ("" : "=r"(firstObject), "=r"(firstSelector)
                : "0"(firstObject), "1"(firstSelector), "m"(scratch.current));
    pathSelector = firstSelector;
    *(uint8_t *)&scratch.active = OBJ_HELI_0D8C(firstObject, mode, firstSelector);
    OBJ_HELI_0E54(object, &scratch.target);
    {
        register int32_t x __asm__("$2") = scratch.target.word[0];
        register int32_t origin __asm__("$3") = scratch.current.word[0];
        register int32_t originY __asm__("$4");
        register int32_t originZ __asm__("$5");
        register int32_t early __asm__("$8");
        __asm__ ("" : "=r"(x), "=r"(origin) : "0"(x), "1"(origin));
        x -= origin;
        early = x * scale;
        originY = scratch.current.word[1];
        originZ = scratch.current.word[2];
        __asm__ ("" : "=r"(originY), "=r"(originZ) : "0"(originY), "1"(originZ), "m"(scratch.current));
        scratch.input[0] = x;
        scratch.input[1] = scratch.target.word[1] - originY;
        scratch.input[2] = scratch.target.word[2] - originZ;
        __asm__ ("" : "=r"(early) : "0"(early));
        delta[0] = early;
    }
    {
        register int32_t axis __asm__("$2") = scratch.input[1];
        register int32_t product __asm__("$8");
        __asm__ ("" : "=r"(axis) : "0"(axis));
        product = axis * scale;
        __asm__ ("" : "=r"(product) : "0"(product));
        delta[1] = product;
        axis = scratch.input[2];
        __asm__ ("" : "=r"(axis) : "0"(axis));
        product = axis * scale;
        __asm__ ("" : "=r"(product) : "0"(product));
        delta[2] = product;
    }
    COPY_WORDS(scratch.input, OBJECT_DATA() + 0x70);
    delta[0] -= scratch.input[0];
    delta[1] -= scratch.input[1];
    delta[2] -= scratch.input[2];
    {
        register uint8_t *dragSource __asm__("$2") = OBJECT_DATA();
        __asm__ ("" : "=r"(dragSource) : "0"(dragSource));
        __asm__ ("" : "=r"(resist) : "0"(resist), "r"(dragSource));
        resist = -resist;
        COPY_WORDS(scratch.input, dragSource + 0x20);
    }
    ((int32_t *)scratch.drag)[0] = EGSMathFIXMul(scratch.input[0], resist);
    ((int32_t *)scratch.drag)[1] = EGSMathFIXMul(scratch.input[1], resist);
    scratch.drag[2] = EGSMathFIXMul(scratch.input[2], resist);
    delta[0] += scratch.drag[0];
    delta[1] += scratch.drag[1];
    delta[2] += scratch.drag[2];
    if ((int32_t)EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)delta, scratch.normal) > maxChange) {
        delta[0] = EGSMathFIXMul(scratch.normal[0], maxChange);
        delta[1] = EGSMathFIXMul(scratch.normal[1], maxChange);
        delta[2] = EGSMathFIXMul(scratch.normal[2], maxChange);
    }
    DATA_WORD(0x70) += delta[0];
    DATA_WORD(0x74) += delta[1];
    DATA_WORD(0x78) += delta[2];
    COPY_WORDS(scratch.velocity, OBJECT_DATA() + 0x70);
    scale = EGSMathFIXMul(delta[0], scratch.velocity[0]);
    resist = EGSMathFIXMul(delta[1], scratch.velocity[1]);
    dz = EGSMathFIXMul(delta[2], scratch.velocity[2]);
    {
        register int32_t left __asm__("$4");
        register int32_t right __asm__("$3");
        register uint8_t *source __asm__("$3") = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        left = *(int32_t *)(source + 0x60);
        right = *(int32_t *)(source + 0x70);
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right));
        totalX = left + right;
        scratch.total[0] = totalX;
        source = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        left = *(int32_t *)(source + 0x64);
        right = *(int32_t *)(source + 0x74);
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right));
        reached = 0;
        totalY = left + right;
        scratch.total[1] = totalY;
        source = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        scale += resist;
        left = *(int32_t *)(source + 0x68);
        right = *(int32_t *)(source + 0x78);
        scale += dz;
        scratch.dot = scale;
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right), "m"(scratch.dot));
        totalZ = left + right;
    }
    ((int32_t *)scratch.total)[2] = totalZ;
    __asm__ ("" : "=r"(totalX), "=r"(totalY), "=r"(reached)
                : "0"(totalX), "1"(totalY), "2"(reached));
    if (scale <= 0) {
        register int32_t lower __asm__("$3") = -maxError;
        if (maxError < 0)
            goto within;
        comparison = totalX < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalX;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = totalY < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalY;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = totalZ < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalZ;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
within:
        reached = 1;
    }
check_path:
    {
        uint8_t active = OBJ_HELI_08CC(object, pathMode, pathSelector);
        __asm__ ("" : : "m"(((int32_t *)scratch.total)[2]));
        if (!active && !scratch.active)
            return 0;
    }
    if ((uint8_t)OBJ_HELI_0E84(object) != 0) {
        comparison = (uint8_t)reached;
        __asm__ ("" : : "r"(comparison));
        if (comparison != 0)
            return 1;
    }
    return 0;
#undef COPY_WORDS
#undef DATA_WORD
#undef OBJECT_DATA
}

/* The dispatcher supplies zero for both optional vector addresses.
 * The projection plane is the final 32 bytes of this module, reached via s7. */
uint8_t OBJ_HELI_127C(uint8_t *obj, int32_t mode, int32_t selector,
                      uint32_t tolerance, uint32_t limit, int32_t gain,
                      int32_t damping, int32_t tilt, int32_t turn,
                      int32_t rotationDrag, int32_t biasAddress, int32_t drag,
                      int32_t facingAddress)
{
    extern int32_t OBJ_HELI_0EA4(uint8_t *, int32_t, int32_t, int32_t,
                                 int32_t, int32_t, int32_t, int32_t *);
    extern void PhysicsGobjTriggerRotation(uint8_t *, int32_t *, int32_t *, int32_t);
    extern uint8_t EGSGeometryFIX_PointProjectOnPlaneAlongY(void *, void *, void *);
    extern SfSpPlane OBJ_HELI_D_2010;
#define bias ((int32_t *)(uintptr_t)biasAddress)
#define facing ((int32_t *)(uintptr_t)facingAddress)
    SfSpVec change;
    SfSpVec motion;
    SfSpVec correction;
    SfSpVec right;
    SfSpVec up;
    SfSpVec forward;
    SfSpVec direction;
    SfSpMatrix m;
    int16_t *src;
    uint8_t done;
    register int32_t x __asm__("$2");
    register int32_t z __asm__("$3");
    register int32_t sum __asm__("$4");
    int32_t diff, half, quarter;

    (*(uint8_t **)(obj + 12))[257] = 7;
    motion = *(SfSpVec *)(*(uint8_t **)(obj + 12) + 32);
    if (bias) {
        motion.x -= bias[0];
        motion.y -= bias[1];
        motion.z -= bias[2];
    }
    correction.x = EGSMathFIXMul(motion.x, -drag);
    correction.y = EGSMathFIXMul(motion.y, -drag);
    correction.z = EGSMathFIXMul(motion.z, -drag);
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += correction.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += correction.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += correction.z;

    done = OBJ_HELI_0EA4(obj, mode, selector, tolerance, limit, gain, damping, &change.x);

    /* Convert the frame basis to movement coordinates by reversing Y. */
    src = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
    m.m[0][0] = src[0];
    m.m[0][1] = -src[1];
    m.m[0][2] = src[2];
    m.m[1][0] = -src[3];
    m.m[1][1] = src[4];
    m.m[1][2] = -src[5];
    m.m[2][0] = src[6];
    m.m[2][1] = -src[7];
    m.m[2][2] = src[8];
    right.x = m.m[0][0];
    right.y = m.m[1][0];
    right.z = m.m[2][0];
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    forward.x = m.m[0][2];
    forward.y = m.m[1][2];
    forward.z = m.m[2][2];
    GTEMath_VectorNormal((uint32_t *)&change, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &up.x, &direction.x, tilt);

    /* With no explicit heading, turn only above the fuzzy XZ speed threshold. */
    if (!facing) {
        x = motion.x;
        z = motion.z;
        if (x < 0)
            x = -x;
        if (z < 0)
            z = -z;
        __asm__("" : "=r"(x), "=r"(z) : "0"(x), "1"(z));
        sum = x + z;
        diff = x - z;
        half = sum >> 1;
        quarter = sum >> 2;
        if (diff < 0)
            diff = z - x;
        if (diff < half)
            sum -= quarter;
        else if (half + quarter >= diff)
            sum -= sum >> 3;
        if (sum <= 0xccc0)
            goto dampen;
    }
    if (facing) {
        direction = *(SfSpVec *)facing;
    } else {
        SfSpPlane plane;
        int32_t y;
        __builtin_memcpy(&plane, &OBJ_HELI_D_2010, sizeof(plane));
        plane.normal = up;
        EGSGeometryFIX_PointProjectOnPlaneAlongY(&motion, &plane, &y);
        direction.x = motion.x;
        direction.y = y;
        direction.z = motion.z;
    }
    GTEMath_VectorNormal((uint32_t *)&direction, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &forward.x, &direction.x, turn);
dampen:
    PhysicsGobjDampenRotation(obj, rotationDrag);
    return done;
#undef bias
#undef facing
}

/* AUTHORED name: OBJ_HELI.BNR +0x1668 (no SYPHON.MAP symbol). State nibble of word +4 clamped to 1 unless forced; bal callers +0x1748, +0x1950. */
int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_HELI.BNR +0x16AC (no SYPHON.MAP symbol). ParticleFireMove or ParticleFireShow by the fifth argument; bal callers +0x182C, +0x18AC. */
void OBJ_HELI_16AC(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

void OBJ_HELI_16F0(uint8_t *gobj, int32_t modeArg, uint8_t moveArg)
{
    extern int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force);
    extern void OBJ_HELI_16AC(int32_t index, int32_t *position,
                              int32_t value, int32_t mode, int32_t move);
    int32_t local[4], world[4];
    struct {
        int32_t mode, pad0;
        uint8_t move, pad1[7];
        SfFrame *frame;
        int32_t pad2;
    } state;
    int32_t value = 4096;
    register uint8_t *info __asm__("$3");
    register SfFrame *frame __asm__("$3");
    register int32_t kind __asm__("$4");
    register int32_t count __asm__("$22");
    register int32_t link __asm__("$18");
    register int32_t i __asm__("$19");
    register int32_t slot __asm__("$17");
    register int32_t id __asm__("$16");
    register int32_t finished __asm__("$2");
    register uint8_t *point __asm__("$8");
    register int32_t *loopWorld __asm__("$21");

    __asm__("" : "=r"(value) : "0"(value));
    state.mode = modeArg;
    state.move = moveArg;
    __asm__("" : : "m"(state) : "memory");
    info = *(uint8_t **)(gobj + 8);
    kind = gobj[38];
    __asm__("" : "=r"(info), "=r"(kind) : "0"(info), "1"(kind));
    frame = *(SfFrame **)(info + 12);
    state.frame = frame;
    if (kind != 17)
        value = 1024;
    count = OBJ_HELI_1668(gobj, state.mode);
    if (count != 0) {
        link = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72);
        __asm__("" : "=r"(link) : "0"(link));
        if (count > 0) {
            i = 1;
            __asm__("" : "=r"(i) : "0"(i), "r"(link));
            loopWorld = world;
            __asm__("" : "=r"(loopWorld) : "0"(loopWorld), "r"(i));
            slot = link * 4;
            __asm__("" : "=r"(slot) : "0"(slot));
            do {
                register uint32_t *input __asm__("$4") = (uint32_t *)local;
                register int32_t zero __asm__("$6");
                register SfAddress *objects __asm__("$2");
                register int32_t joint __asm__("$3");
                register int32_t option __asm__("$2");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t *output __asm__("$7");
                register SfFrame *parent __asm__("$5");
                register int32_t particleId __asm__("$4");
                register int32_t *position __asm__("$5");
                register int32_t callMode __asm__("$7");
                register int32_t callMove __asm__("$2");
                __asm__("" : "=r"(slot), "=r"(input) : "0"(slot), "1"(input) : "memory");
                objects = gGobjArray;
                __asm__ volatile("" : : "r"(objects));
                zero = 0;
                __asm__ volatile("" : "=r"(zero) : "0"(zero), "r"(objects));
                point = *(uint8_t **)(slot + (uintptr_t)objects);
                parent = state.frame;
                __asm__("" : "=r"(point), "=r"(parent) : "0"(point), "1"(parent));
                joint = *(int16_t *)(point + 2);
                id = *(uint16_t *)(gobj + 2);
                __asm__("" : "=r"(joint), "=r"(id) : "0"(joint), "1"(id));
                option = *(int16_t *)(gameObjectsInfo + joint * 76 + 74);
                __asm__ volatile("" : "=r"(option) : "0"(option));
                output = loopWorld;
                __asm__ volatile("" : "=r"(option), "=r"(output) : "0"(option), "1"(output));
                local[0] = option;
                y = *(int16_t *)(point + 4);
                __asm__ volatile("" : "=r"(y) : "0"(y));
                id &= 0xfff;
                __asm__ volatile("" : "=r"(y), "=r"(id) : "0"(y), "1"(id));
                local[1] = y;
                option = i & 0xf;
                __asm__("" : "=r"(option) : "0"(option));
                ++i;
                __asm__("" : "=r"(i) : "0"(i));
                id |= option << 12;
                id = (uint32_t)id << 16;
                __asm__("" : "=r"(id) : "0"(id));
                z = *(int16_t *)(point + 6);
                __asm__("" : "=r"(z) : "0"(z));
                id >>= 16;
                __asm__("" : "=r"(id), "=r"(z) : "0"(id), "1"(z));
                local[2] = z;
                EGSFrameTransformPoint(input, parent, (void *)(uintptr_t)zero, (uint32_t *)output);
                particleId = id;
                position = loopWorld;
                __asm__("" : "=r"(particleId), "=r"(position) : "0"(particleId), "1"(position) : "memory");
                callMode = state.mode;
                callMove = state.move;
                __asm__("" : "=r"(callMode), "=r"(callMove) : "0"(callMode), "1"(callMove));
                OBJ_HELI_16AC(particleId, position, value, callMode, callMove);
                {
                    register int32_t offset __asm__("$17") = 4 * (slot + link) - link;
                    register uint8_t *globalRecords __asm__("$2");
                    register uint8_t *records __asm__("$17");
                    __asm__("" : "=r"(offset) : "0"(offset) : "memory");
                    globalRecords = gameObjectsInfo;
                    __asm__("" : "=r"(offset), "=r"(globalRecords) : "0"(offset), "1"(globalRecords));
                    records = (uint8_t *)((uint32_t)offset * 4 + (uintptr_t)globalRecords);
                    __asm__("" : "=r"(records) : "0"(records));
                    finished = count < i;
                    link = *(int16_t *)(records + 72);
                    __asm__("" : "=r"(link), "=r"(finished) : "0"(link), "1"(finished));
                }
                slot = link * 4;
            } while (!finished);
        }
    } else {
        uint8_t *base;
        register int32_t mode __asm__("$7");
        register int32_t *fallbackWorld __asm__("$5") = world;
        __asm__ volatile("" : "=r"(fallbackWorld) : "0"(fallbackWorld) : "memory");
        base = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        mode = state.mode;
        __asm__("" : "=r"(mode) : "0"(mode));
        world[0] = *(int32_t *)(base + 20);
        world[1] = *(int32_t *)(base + 24);
        world[2] = *(int32_t *)(base + 28);
        world[1] = -world[1];
        OBJ_HELI_16AC(*(int16_t *)(gobj + 2), fallbackWorld, value, mode, state.move);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x18E4 (no SYPHON.MAP symbol). Sets flag 0x10 once and calls +0x16F0; bal caller +0x19E8. */
uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_HELI_16F0(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x1924 (no SYPHON.MAP symbol). Hides the fire particles once (count from +0x1668); bal caller +0x1A50. */
uint8_t OBJ_HELI_1924(uint8_t *gobj, int32_t mode)
{
    extern int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force);
    extern void ParticleFireHide(int16_t index);
    if (gobj[0] & 0x10) {
        int32_t count;
        int32_t i;
        gobj[0] &= ~0x10;
        count = OBJ_HELI_1668(gobj, mode);
        if (count != 0) {
            for (i = 1; i <= count; i++)
                ParticleFireHide((*(uint16_t *)(gobj + 2) & 0xFFF) | ((i & 0xF) << 12));
        } else
            ParticleFireHide(*(int16_t *)(gobj + 2));
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x19D8 (no SYPHON.MAP symbol). Starts the small or medium fire sound once (via +0x18E4); bal callers +0x220, +0x7AC, +0x1B30, +0x1FB0. */
void OBJ_HELI_19D8(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_HELI_18E4(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1A40 (no SYPHON.MAP symbol). Stops the small or medium fire sound once (via +0x1924); bal callers +0x2B4, +0x1F84. */
void OBJ_HELI_1A40(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_1924(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_HELI_1924(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1AA8 (no SYPHON.MAP symbol). Fire start by flags (associated fire object, +0x19D8 or +0x1B58); bal caller +0x1FC0. */
void OBJ_HELI_1AA8(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    extern void OBJ_HELI_1B58(uint8_t *gobj);
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
        if (index != -1) {
            uint8_t *fire = (uint8_t *)(uintptr_t)gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 0x18) + 8) = 1;
            fire[0x27] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else
            OBJ_HELI_19D8(gobj);
    } else
        OBJ_HELI_1B58(gobj);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1B58 (no SYPHON.MAP symbol). Shows the fire particle at the associated object's position; bal caller +0x1B40. */
void OBJ_HELI_1B58(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    if (index != -1) {
        int32_t position[3];
        int32_t *source = *(int32_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[index] + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleFireShow(*(uint16_t *)(gobj + 2) & 0xFFF, position, 0x4CC, 0);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1C08 (no SYPHON.MAP symbol). Moving-object kill of a player (gNotKilledByMovingObject bookkeeping); bal caller +0x318. */
void OBJ_HELI_1C08(uint8_t *attacker, uint8_t *gobj)
{
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t D_8011F68C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    if (gNotKilledByMovingObject) {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            gNotKilledByMovingObject = 0;
            if (D_8011F68C)
                D_8011F68C = 2;
        }
        DamageGOBJDestroy(gobj, attacker, 18);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1C88 (no SYPHON.MAP symbol). Posts message 12 when a point is within range on XZ; bal callers +0x1DF4, +0x1E18. */
void OBJ_HELI_1C88(uint8_t *gobj, int32_t *point, uint32_t range)
{
    extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right, uint32_t *output);
    extern uint8_t D_8011F68C;
    SfOffset4 position;
    uint32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(point, (int32_t *)&position, &distance);
    if (distance < range && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && !D_8011F68C)
        SysPostMessage(12, 4, 0x29A, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1D50 (no SYPHON.MAP symbol); bal caller +0x1EE4. */
void OBJ_HELI_1D50(uint8_t *gobj, uint32_t range, int32_t extra)
{
    extern void particleFireMoveForObject(int16_t index, int32_t *position)
        __asm__("ParticleFireMove");
    extern void ParticleFireFade(int16_t index);
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_HELI_1C88(uint8_t *player, int32_t *point, uint32_t range);
    extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj,
                                     int16_t *volume, int16_t *pan);
    extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song,
                                      int16_t volume, int16_t pan);
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t *gPlayerInfo, *D_8012AAD0;
    int32_t position[3];
    int16_t volume, pan;
    int32_t *source;
    /* The sound path reuses the saved range register after the player checks. */
    register uint32_t savedRange __asm__("$17") = range;
    register int32_t scale __asm__("$17");
    register uint8_t *info __asm__("$3");
    register int32_t kind __asm__("$3");
    register int32_t *where __asm__("$5");
    register int32_t soundVolume __asm__("$2");

    (void)extra;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    kind = gobj[38];
    where = position;
    if (kind == 7)
        particleFireMoveForObject(*(int16_t *)(gobj + 2), where);
    else if (kind == 17)
        OBJ_HELI_16F0(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        OBJ_HELI_1C88(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            OBJ_HELI_1C88(D_8012AAD0, position, savedRange);
    }
    info = *(uint8_t **)(gobj + 12);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        kind = gobj[38];
        if (kind == 7)
            ParticleFireFade(*(int16_t *)(gobj + 2));
        SysSoundGetSongVolPan(0, 16, gobj, &volume, &pan);
        soundVolume = volume;
        scale >>= 9;
        volume = soundVolume * scale >> 7;
        SysSoundPlaySongVolPan(0, 16, volume, pan);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1EC0 (no SYPHON.MAP symbol). Per-frame update via +0x1D50; when stopped, puts out the fire or the medium fire, runs +0x19D8/+0x1AA8 and removes the object; bal caller +0x1A8. Byte-identical twin OBJ_VEH_27D8. */
void OBJ_HELI_1EC0(uint8_t *gobj, int32_t flags, uint8_t *done, uint32_t range, int32_t extra)
{
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void OBJ_HELI_1D50(uint8_t *gobj, uint32_t range, int32_t extra);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    extern void OBJ_HELI_1A40(uint8_t *gobj);
    extern void OBJ_HELI_1AA8(uint8_t *gobj, int32_t flags);
    OBJ_HELI_1D50(gobj, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        if (gobj[0x26] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
            if (fire != -1) {
                uint8_t *flame = (uint8_t *)(uintptr_t)gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (gobj[0x26] == 0x11) {
            OBJ_HELI_1A40(gobj);
        }
        if (gobj[0] & 0x40) {
            if (gobj[0x26] != 7)
                OBJ_HELI_19D8(gobj);
            else
                OBJ_HELI_1AA8(gobj, flags);
        }
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        *done = 1;
    }
}
