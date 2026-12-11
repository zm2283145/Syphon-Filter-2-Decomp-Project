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
