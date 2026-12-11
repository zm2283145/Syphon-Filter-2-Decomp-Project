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
