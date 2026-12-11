#include "sf/recovered.h"

void OBJ_TGT_0000(uint8_t *packet)
{
#define RECORD(id) (gameObjectsInfo + (id) * 76)
#define ID(obj) (*(int16_t *)((obj) + 2))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
    typedef struct { int32_t values[4]; } TargetPoint;
    extern void OBJ_TGT_05E8(uint8_t *, int32_t);
    extern void OBJ_TGT_0654(uint8_t *, uint8_t *);
    extern void OBJ_TGT_0724(uint8_t *, uint8_t *);
    extern void OBJ_TGT_0854(uint8_t *, int32_t, int32_t);
    extern void OBJ_TGT_0C18(uint8_t *, uint8_t *);
    extern void OBJ_TGT_0CF4(uint8_t *);
    extern void OBJ_TGT_0D88(uint8_t *);
    extern void TGTObjInit(uint8_t *, int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectSoundBlockLoopStart(int *, int32_t, int32_t, int16_t *);
    extern void ObjectSoundBlockLoopStop(int *, uint8_t *);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern int32_t EGSFrameLookAtPoint(SfAddress, SfAddress, int32_t *, int32_t);
    extern int32_t mTgtSpecialSndData[];
    register uint8_t *msg __asm__("$19") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t kind __asm__("$17");
    register uint32_t message __asm__("$18");
    register int32_t index __asm__("$2");
    register SfAddress *objects __asm__("$3");
    register int32_t id __asm__("$3");
    register uint8_t *record __asm__("$7");
    register int32_t trigger __asm__("$2");

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    obj = (uint8_t *)(uintptr_t)objects[index];
    id = ID(obj);
    __asm__ ("" : "=r"(id) : "0"(id) : "memory");
    message = *(volatile uint16_t *)msg;
    __asm__ ("" : "=r"(id), "=r"(message) : "0"(id), "1"(message) : "memory");
    {
        register int32_t offset __asm__("$2") = id * 19;
        register uint8_t *base __asm__("$3");
        __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
        base = gameObjectsInfo;
        __asm__ ("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
        offset *= 4;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
    }
    __asm__ ("" : "=r"(record) : "0"(record));
    trigger = 9;
    __asm__ ("" : "=r"(trigger) : "0"(trigger));
    kind = record[0x2a];

    if (message == trigger) {
        uint8_t done;
        if (!*(uint8_t **)(obj + 12) || !(obj[0] & 8))
            return;
        done = 0;
        if (kind == 124)
            OBJ_TGT_0724(obj, &done);
        else if (kind == 93)
            OBJ_TGT_0C18(obj, &done);
        if (done)
            obj[0x24] &= ~0x40;
    } else if (message == 5) {
        register uint32_t limitedKind __asm__("$2");
        if (kind != 93)
            obj[0] |= 0x40;
        if ((obj[0] & 0x80) && kind == 31)
            OBJ_TGT_0CF4(obj);
        if (kind == 93 || (kind == 125 && HEALTH(obj) <= 0))
            return;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        limitedKind = (uint32_t)(kind - 32);
        __asm__ ("" : "=r"(limitedKind) : "0"(limitedKind));
        if (limitedKind < 2 && *(int16_t *)(RECORD(ID(obj)) + 0x4a))
            return;
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 0);
    } else if (message == 4) {
        register uint32_t limitedKind __asm__("$2");
        if (kind != 93)
            obj[0] &= ~0x40;
        if ((obj[0] & 0x80) && kind == 31)
            OBJ_TGT_0D88(obj);
        if (kind == 93 || (kind == 125 && HEALTH(obj) <= 0))
            return;
        CobjRemoveBulletCollisionBoxGobj(obj);
        limitedKind = (uint32_t)(kind - 32);
        __asm__ ("" : "=r"(limitedKind) : "0"(limitedKind));
        if (limitedKind < 2 && *(int16_t *)(RECORD(ID(obj)) + 0x4a))
            return;
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message - 16 < 2) {
        int32_t linked;
        if (kind != 93 || HEALTH(obj) <= 0)
            return;
        linked = *(int32_t *)(record + 0x30);
        if (message == 16) {
            obj[0] |= 0x40;
            ObjectSoundBlockLoopStart(mTgtSpecialSndData, 0, -1, (int16_t *)obj);
        } else {
            obj[0] &= ~0x40;
            ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
        }
        if (linked != -1)
            SysPostMessage(message, 4, 0xfffe, linked, *(uint32_t *)(msg + 12),
                           *(uint32_t *)(msg + 16), 0, 0);
    } else if (message == 12) {
        uint32_t flags;
        if (HEALTH(obj) > 0)
            return;
        flags = obj[0];
        if (flags & 0x80)
            return;
        flags |= 0x80;
        obj[0] = flags;
        if ((uint32_t)(kind - 123) < 2 || (uint32_t)(kind - 32) < 2) {
            OBJ_TGT_0854(obj, kind, *(int32_t *)(msg + 4));
            return;
        }
        if (kind == 92) {
            if ((ANIM(obj)[10] & 8) && (uint32_t)((uint16_t)sf2_level_index[0] - 18) < 2) {
                uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
                if (other && (uint32_t)(other[0x26] - 1) < 2) {
                    TargetPoint point = **(TargetPoint **)(other + 12);
                    EGSFrameLookAtPoint(*(SfAddress *)(ANIM(obj) + 12), 0, point.values, 0);
                }
            }
        } else if (kind == 21) {
            ObjectElectronicDestruction(obj, *(int32_t *)(msg + 4));
            return;
        } else if (kind == 31) {
            if (flags & 0x40)
                OBJ_TGT_0CF4(obj);
        } else if (kind == 125) {
            OBJ_TGT_0654(obj, *(uint8_t **)(msg + 4));
            return;
        } else if (kind == 93) {
            ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
            if (obj[1] & 0x80) {
                obj[0x24] |= 0x40;
                return;
            }
        }
        OBJ_TGT_05E8(obj, *(int32_t *)(msg + 4));
    } else if (message == 40) {
        if (HEALTH(obj) <= 0) {
            uint32_t flags = obj[0] | 0x80;
            uint8_t *anim = ANIM(obj);
            obj[0] = flags;
            if (!(anim[10] & 8)) {
                obj[0x27] |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef(anim);
            }
        }
    } else if (message == 2) {
        TGTObjInit(obj, kind);
    }
#undef ANIM
#undef HEALTH
#undef ID
#undef RECORD
}
