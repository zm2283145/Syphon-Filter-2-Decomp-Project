#include "sf/recovered.h"

/* CAT dispatcher at BNR offset 0; local handlers use PC-relative calls. */
void OBJ_CAT_0000(uint8_t *packet)
{
    extern void OBJ_CAT_0378(uint8_t *, uint8_t *);
    extern void OBJ_CAT_0448(uint8_t *);
    extern void OBJ_CAT_07B4(uint8_t *);
    extern void OBJ_CAT_0840(uint8_t *);
    extern void OBJ_CAT_09A0(uint8_t *);
    extern void OBJ_CAT_0A10(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void FALLINGObjInit(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern void PathGetPoint(uint8_t *, int32_t, uint32_t *);
    extern uint8_t D_8011F68C;
    register uint8_t *msg __asm__("$5") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t kind __asm__("$17");
    register uint32_t message __asm__("$4");
    register SfAddress *objects __asm__("$6");
    register int32_t index __asm__("$2");
    register int32_t objectId __asm__("$3");
    register int32_t startMessage __asm__("$3");
    uint32_t pos[4];

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    obj = (uint8_t *)(uintptr_t)objects[index];
    objectId = *(int16_t *)(obj + 2);
    __asm__ ("" : "=r"(objectId) : "0"(objectId) : "memory");
    message = *(volatile uint16_t *)msg;
    __asm__ ("" : "=r"(objectId), "=r"(message) : "0"(objectId), "1"(message) : "memory");
    {
        register int32_t offset __asm__("$2") = (objectId * 19);
        register uint8_t *base __asm__("$3");
        register uint8_t *record __asm__("$2");
        __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
        base = gameObjectsInfo;
        record = (uint8_t *)((uint32_t)offset * 4 + (uintptr_t)base);
        __asm__ ("" : "=r"(record) : "0"(record));
        startMessage = 9;
        __asm__ ("" : "=r"(startMessage) : "0"(startMessage));
        kind = record[0x2a];
    }

    if (message == startMessage) {
        if (kind == 120)
            OBJ_CAT_0448(obj);
        else
            OBJ_CAT_0840(obj);
    } else if (message == 5) {
        if (kind == 120) {
            if ((obj[1] & 7) < 2) {
                obj[0] = 0;
                *(uint32_t *)(obj + 4) = gExeTick;
            }
        } else {
            obj[0] |= 0x40;
            OBJ_CAT_09A0(obj);
        }
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
    } else if (message == 4) {
        CobjRemoveBulletCollisionBoxGobj(obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        if (kind == 13) {
            obj[0] &= ~0x40;
            OBJ_CAT_0A10(obj);
        }
    } else if (message == 24) {
        if (kind == 120) {
            if (!(obj[1] & 7))
                OBJ_CAT_0378(obj, msg);
        } else {
            uint8_t *sender = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)];
            if (*(int16_t *)(*(uint8_t **)(sender + 24) + 8) > 0 && !D_8011F68C)
                SysPostMessage(12, 4, 666, *(int16_t *)(sender + 2), 0, 0, 0, 0);
        }
    } else if (message == 16 || message == 18) {
        if (kind == 13 && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && !(obj[0] & 8))
            OBJ_CAT_07B4(obj);
    } else if (message == 39) {
        register uint32_t *saved __asm__("$4") = *(uint32_t **)(msg + 12);
        __asm__ ("" : "=r"(saved) : "0"(saved));
        if (kind == 120)
            *saved = obj[1];
        else
            *saved = obj[0];
    } else if (message == 40) {
        register int32_t pointIndex __asm__("$5");
        register int32_t health __asm__("$2");
        if (kind == 120) {
            uint32_t saved = **(uint32_t **)(msg + 12);
            uint32_t state = saved & 7;
            obj[1] = saved;
            if (state && state != 4) {
                obj[1] = (saved & 0xf8) | 4;
                *(int16_t *)(*(uint8_t **)(obj + 24) + 8) = -1;
            }
        } else {
            uint32_t saved = **(uint32_t **)(msg + 12);
            obj[0] = saved;
            if (saved & 8) {
                obj[0] = saved & 0xf7;
                *(int16_t *)(*(uint8_t **)(obj + 24) + 8) = -1;
            }
        }
        health = *(int16_t *)(*(uint8_t **)(obj + 24) + 8);
        __asm__ ("" : "=r"(health) : "0"(health));
        pointIndex = health > 0 ? 0 : PathGetNumPoints(obj) - 1;
        PathGetPoint(obj, pointIndex, pos);
        EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(obj + 8) + 12), 0, pos);
    } else if (message == 2) {
        FALLINGObjInit(obj, kind);
    }
}
