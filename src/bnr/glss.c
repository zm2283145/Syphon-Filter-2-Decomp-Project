#include "sf/recovered.h"

void OBJ_GLSS_0000(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern void OBJ_GLSS_04B4(uint8_t *, int32_t);
    extern void OBJ_GLSS_0534(uint8_t *, int32_t, int32_t);
    extern void OBJ_GLSS_06BC(uint8_t *, uint8_t *);
    extern void OBJ_GLSS_07AC(uint8_t *);
    extern void OBJ_GLSS_0844(uint8_t *);
    extern void InitFunction_074F0(uint8_t *, int32_t);
    extern void CobjAddWindowGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveWindowGobj(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void DamageExplosion(int32_t, int32_t *, uint8_t);
    extern void DamageGasCloud(int32_t, int32_t *, uint8_t, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void ObjectGlassForceShatter(int32_t, uint8_t *, int32_t, int32_t, int32_t);
    extern void ObjectBeamCheckAndDestroy(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    register uint8_t *msg __asm__("$19") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t kind __asm__("$17");
    register uint32_t message __asm__("$4");
    register int32_t index __asm__("$2");
    register SfAddress *objects __asm__("$3");
    register int32_t id __asm__("$3");
    register int32_t firstMessage __asm__("$3");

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
        firstMessage = 5;
        __asm__ ("" : "=r"(firstMessage) : "0"(firstMessage));
        kind = record[42];
    }

    if (message == firstMessage) {
        register uint32_t flags __asm__("$4") = obj[0];
        register uint32_t updated __asm__("$2");
        register uint8_t *anim __asm__("$3");
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (flags & 0x40)
            return;
        updated = flags | 0x40;
        anim = ANIM(obj);
        __asm__ ("" : "=r"(updated), "=r"(anim) : "0"(updated), "1"(anim));
        obj[0] = updated;
        if (!(anim[10] & 8) || obj[38] == 15 || kind == 97) {
            if (kind != 97 || HEALTH(obj) > 0)
                CobjAddWindowGobj(obj, 1, 0, 0);
        } else {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        if (!(obj[0] & 1))
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
    } else if (message == 4) {
        register uint32_t flags __asm__("$4") = obj[0];
        register uint32_t updated __asm__("$2");
        register uint8_t *anim __asm__("$3");
        __asm__ ("" : "=r"(flags) : "0"(flags));
        if (!(flags & 0x40))
            return;
        updated = flags & 0xbf;
        anim = ANIM(obj);
        __asm__ ("" : "=r"(updated), "=r"(anim) : "0"(updated), "1"(anim));
        obj[0] = updated;
        if (!(anim[10] & 8) || obj[38] == 15 || kind == 97) {
            if (kind != 97 || HEALTH(obj) > 0)
                CobjRemoveWindowGobj(obj);
        } else {
            CobjRemoveBulletCollisionBoxGobj(obj);
        }
        if (!(obj[0] & 1))
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message == 24) {
        if (HEALTH(obj) <= 0)
            return;
        if (kind == 44 || obj[38] == 15 || kind == 97)
            SysPostMessage(24, 4, OBJECT_ID(obj), *(uint32_t *)(msg + 4), 0, 0, 0, 0);
        else if (kind == 43) {
            register uint8_t *impactObject __asm__("$4") = obj;
            register int32_t source __asm__("$6") = *(int32_t *)(msg + 4);
            __asm__ volatile ("" : "=r"(kind) : "0"(kind));
            __asm__ ("" : "=r"(source) : "0"(source));
            OBJ_GLSS_0534(impactObject, 43, source);
        }
    } else if (message == 12) {
        uint32_t flags;
        volatile int32_t position[4];
        register int32_t *point __asm__("$18");
        int32_t *frame;
        register int32_t height __asm__("$2");
        register int32_t depth __asm__("$3");
        if (HEALTH(obj) > 0)
            goto damageDetail;
        flags = obj[0];
        if (flags & 0x80)
            return;
        obj[0] = flags | 0x80;
        point = (int32_t *)position;
        if (kind == 97)
            goto breakLinked;
        __asm__ ("" : "=r"(point) : "0"(point));
        frame = *(int32_t **)(ANIM(obj) + 12);
        position[0] = frame[5];
        height = frame[6];
        __asm__ ("" : "=r"(height) : "0"(height));
        position[1] = height;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        position[1] = -height;
        *(int32_t *)&position[2] = depth;
        if (kind == 39) {
            SysPlaySong(1, 14, 0, point);
            DamageExplosion(*(int32_t *)(msg + 4), point, 0);
        } else if (kind == 40) {
            DamageGasCloud(*(int32_t *)(msg + 4), point, 0, 0);
        } else if (kind == 41) {
            ObjectRemoveAndIgnoreBulletHoles(obj);
            ObjectGlassForceShatter(*(int32_t *)(msg + 4), obj, 6, (int32_t)(uintptr_t)point,
                                    (int32_t)(uintptr_t)point);
        }
        goto breakGlass;
breakLinked:
        OBJ_GLSS_06BC(obj, *(uint8_t **)(msg + 4));
    } else if (message == 39) {
        **(int16_t **)(msg + 16) = HEALTH(obj);
    } else if (message == 40) {
        uint8_t *anim;
        **(int16_t **)(msg + 16) = HEALTH(obj);
        if (HEALTH(obj) > 0)
            goto damageDetail;
        obj[0] |= 0x80;
        obj[1] |= 0x80;
        if (kind != 97) {
breakGlass:
            OBJ_GLSS_04B4(obj, kind);
            ObjectBeamCheckAndDestroy(obj);
            OBJ_GLSS_0844(obj);
            return;
        }
        obj[0] |= 1;
        anim = ANIM(obj);
        if (!(anim[10] & 8))
            obj[39] |= 2;
        else
            EGSAnimShowDetailDef(anim);
    } else {
        goto initialize;
    }
    return;

damageDetail:
    if (kind == 41)
        OBJ_GLSS_07AC(obj);
    return;

initialize:
    if (message == 2)
        InitFunction_074F0(obj, kind);
#undef OBJECT_ID
#undef HEALTH
#undef ANIM
}

/* OBJ_GLSS.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_glss_* section symbols. */

/* AUTHORED name: OBJ_GLSS.BNR +0x04B4 (no SYPHON.MAP symbol). Damage state by kind (41 sets detail 3); bal caller +0x404. */
void OBJ_GLSS_04B4(uint8_t *gobj, int32_t kind)
{
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    if (kind != 41) {
        uint8_t *anim = *(uint8_t **)(gobj + 8);
        if (!(anim[10] & 8))
            gobj[0x27] |= 2;
        else
            EGSAnimShowDetailDef(anim);
    } else {
        *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | 0x300;
        gobj[0x27] |= 2;
    }
}

/* OBJ_GLSS.BNR +0x534. The glass dispatcher calls this impact check at +0x264. */
void OBJ_GLSS_0534(uint8_t *object, int32_t kind, int32_t source)
{
    extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
    int32_t glass[4], other[4];
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[source];

    auto inline void position(uint8_t *obj, int32_t *out)
    {
        uint8_t *node = *(uint8_t **)(obj + 8);
        uint8_t *frame = *(uint8_t **)(node + 12);
        out[0] = *(int32_t *)(frame + 20);
        out[1] = *(int32_t *)(frame + 24);
        out[2] = *(int32_t *)(frame + 28);
        out[1] = -out[1];
    }

    /* Keep both loads in v1 as in the retail position read. */
    {
        register uint8_t *node __asm__("$3") = *(uint8_t **)(object + 8);
        register uint8_t *frame __asm__("$3") = *(uint8_t **)(node + 12);
        glass[0] = *(int32_t *)(frame + 20);
        glass[1] = *(int32_t *)(frame + 24);
        glass[2] = *(int32_t *)(frame + 28);
        glass[1] = -glass[1];
    }
    position(actor, other);
    if (kind == 37 || ((kind == 43 || glass[1] < other[1] + 105) &&
        ((iBitArrayTest(3, *(uint32_t *)(actor + 16)) && (*(uint8_t **)(actor + 16))[12] == 1)
         || (*(uint8_t **)(actor + 16))[12] == 8
         || iBitArrayTest(10, *(uint32_t *)(actor + 16))))) {
        DamageGOBJ(-1, (int16_t)source, *(int16_t *)(object + 2),
                   *(int16_t *)(*(uint8_t **)(object + 24) + 8), 16);
    }
}

/* AUTHORED name: OBJ_GLSS.BNR +0x06BC (no SYPHON.MAP symbol). Glass destroyed: explosion, song, window/collision removal, anim delete or damage display; bal caller +0x380. */
void OBJ_GLSS_06BC(uint8_t *gobj, uint8_t *attacker)
{
    extern void ObjectGetTransformedBoundingBox(uint8_t *gobj, int32_t *box);
    extern void sf_func_80072DE0(uint8_t *attacker, uint8_t *gobj, int32_t *box, int32_t *out, void *dir);
    extern void SysPlaySong(int32_t a, int32_t song, uint8_t *gobj, int32_t b);
    extern void CobjRemoveWindowGobj(uint8_t *gobj);
    extern void EGSDisplayDeleteAnim(uint8_t *camera, uint8_t *anim);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern uint8_t gExploDir[];
    if (gobj[0] & 0x40) {
        int32_t box[4];
        int32_t out[4];
        ObjectGetTransformedBoundingBox(gobj, box);
        sf_func_80072DE0(attacker, gobj, box, out, gExploDir);
        SysPlaySong(0, 35, gobj, 0);
        CobjRemoveWindowGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    }
    if (!((*(uint8_t **)(gobj + 8))[10] & 8)) {
        gobj[0x27] |= 2;
        EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(gobj + 8));
    } else {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
    gobj[0] |= 1;
}

/* AUTHORED name: OBJ_GLSS.BNR +0x07AC (no SYPHON.MAP symbol). Damage thirds to multi-state model; bal caller +0x474. */
void OBJ_GLSS_07AC(uint8_t *gobj)
{
    extern void ObjectMultiStateSetModel(uint8_t *gobj, int32_t state, uint8_t *damage);
    uint8_t *damage = *(uint8_t **)(gobj + 0x18);
    int32_t max = *(int16_t *)(damage + 6);
    int32_t hits;
    int32_t twothirds = max * 2 / 3;
    int32_t third = max / 3;
    int32_t state;
    hits = *(int16_t *)(damage + 8);
    if (hits < third)
        state = 2;
    else
        state = hits < twothirds;
    if (state != (*(uint32_t *)(gobj + 4) & 0xF00) >> 8)
        ObjectMultiStateSetModel(gobj, state, damage);
}

/* AUTHORED name: OBJ_GLSS.BNR +0x0844 (no SYPHON.MAP symbol). Destroys the associated kind-64 object; bal caller +0x414. */
void OBJ_GLSS_0844(uint8_t *gobj)
{
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    if (index != -1 && gameObjectsInfo[index * 76 + 0x2A] == 64)
        DamageGOBJDestroy((uint8_t *)(uintptr_t)gGobjArray[index], 0, 18);
}
