#include "sf/recovered.h"

void OBJ_VEH_0000(uint8_t *msg)
{
#define PTR(p, off) (*(uint8_t **)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define HP (*(int16_t *)(PTR(obj, 24) + 8))
#define MASK (*(uint32_t *)(obj + 4))
#define COLLISION ((obj[1] & 128) || !(*(uint16_t *)(gameObjectsInfo + ID * 76 + 74) & 2))
#define POST(type, priority) SysPostMessage(type, priority, ID, ID, 0, 0, 0, 0)
    extern void OBJ_VEH_10DC(uint8_t *, int32_t, uint32_t, uint8_t *, uint8_t *);
    extern void OBJ_VEH_27D8(uint8_t *, int32_t, uint8_t *, uint32_t, int32_t);
    extern void OBJ_VEH_2414(uint8_t *);
    extern void OBJ_VEH_22E4(uint8_t *, int32_t);
    extern void OBJ_VEH_24C4(uint8_t *);
    extern void OBJ_VEH_2394(uint8_t *, int32_t);
    extern void OBJ_VEH_2520(uint8_t *, uint8_t *);
    extern int32_t OBJ_VEH_09C8(uint8_t *, int32_t);
    extern void OBJ_VEH_0A48(uint8_t *);
    extern void OBJ_VEH_0A34(uint8_t *);
    extern void OBJ_VEH_1250(uint8_t *);
    /* Both retail calls pass the kind in a1. The +0x918 helper ignores it. */
    extern void OBJ_VEH_0918();
    extern void OBJ_VEH_0BBC(uint8_t *, int32_t, int32_t);
    extern void OBJ_VEH_1070(uint8_t *, uint32_t);
    extern void VEHICLEObjInit(uint8_t *, int32_t, uint32_t);
    extern void ObjectSoundBlockLoopStart(int32_t *, int32_t, int32_t, uint8_t *);
    extern void ObjectSoundBlockLoopStop(int32_t *, uint8_t *);
    extern void ObjectRadarAdd(int16_t);
    extern void ObjectRadarRemove(int16_t);
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void ObjectForceAnimDisplayState(uint8_t *, int32_t);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int32_t, int32_t (*)(), void (*)());
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern uint8_t ObjectRestorePositionNPathInfo(uint8_t *, uint8_t *);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern int32_t mVehicleSndData[];
    SfAddress *objects = gGobjArray;
    uint8_t *obj = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 8)];
    register uint8_t *info __asm__("$2") = (uint8_t *)(ID * 76 + (uintptr_t)gameObjectsInfo);
    int32_t kind = info[42];
    int32_t flags = *(int16_t *)(info + 74);
    int32_t type = *(uint16_t *)msg;
    int32_t next;

    if (type == 9) {
        uint8_t reached, done;
        if (HP <= 0 || !PTR(obj, 12) || !(obj[0] & 8))
            return;
        done = reached = 0;
        OBJ_VEH_10DC(obj, kind, flags, &reached, &done);
        if (!reached)
            goto update;
        SysPostMessage(1, 2, 0xffff, 0xffff, 0x150000 | (uint16_t)ID, 0, 0, 0);
        POST(23, 5);
        if (!done) {
            obj[0] |= 8;
            POST(15, 4);
        }
    } else if (type == 15) {
        uint8_t reached, done;
        if (!PTR(obj, 12) || !(obj[0] & 8))
            return;
        {
            int32_t health = HP;
            done = 0;
            if (health > 0) {
                reached = 0;
                OBJ_VEH_10DC(obj, kind, flags, &reached, &done);
            } else {
                OBJ_VEH_27D8(obj, flags, &done, 256, 4096);
            }
        }
        if (!done) {
            next = 15;
            goto post;
        }
        obj[0] &= ~8;
    } else if (type == 5) {
        obj[0] |= 64;
        if (HP > 0) {
            if (obj[0] & 8)
                ObjectSoundBlockLoopStart(mVehicleSndData, 0, -1, obj);
            if (MASK & 0xf00)
                OBJ_VEH_2414(obj);
            if ((obj[39] & 32) && (obj[0] & 8))
                ObjectRadarAdd(ID);
        } else if (!(obj[0] & 8)) {
            OBJ_VEH_22E4(obj, flags);
        }
        ObjectHierarchialPartsProcessing(obj, 1, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        if (COLLISION)
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
    } else if (type == 4) {
        obj[0] &= ~64;
        if (HP > 0) {
            if (obj[0] & 8)
                ObjectSoundBlockLoopStop(mVehicleSndData, obj);
            if (MASK & 0xf00)
                OBJ_VEH_24C4(obj);
            if (obj[39] & 32)
                ObjectRadarRemove(ID);
        } else if (!(obj[0] & 8)) {
            OBJ_VEH_2394(obj, flags);
        }
        ObjectHierarchialPartsProcessing(obj, 0, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
        CobjRemoveBulletCollisionBoxGobj(obj);
        if (COLLISION)
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (type == 24) {
        if (obj[0] & 8)
            OBJ_VEH_2520(obj, (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)]);
    } else if (type == 16) {
        if (HP <= 0 || (*(uint32_t *)obj & 0x8008) != 0x8000)
            return;
        if ((obj[0] & 32) && !(flags & 4))
            return;
        obj[0] = (obj[0] & 127) | 0x28;
        if (flags & 4)
            ObjectVehicleAnimDisplayState(obj, 1);
        else
            ObjectStartAmbientSoundCheck(kind, flags, 0, obj, 0);
        if (obj[0] & 64) {
            if (obj[39] & 32)
                ObjectRadarAdd(ID);
            ObjectSoundBlockLoopStart(mVehicleSndData, 0, -1, obj);
        }
        ObjectRemoveAndIgnoreBulletHoles(obj);
        ObjectHierarchialPartsProcessing(obj, 0, OBJ_VEH_09C8, OBJ_VEH_0A48);
update:
        next = 9;
post:
        POST(next, 4);
    } else if (type == 23) {
        if (obj[0] & 8) {
            obj[0] &= ~8;
            if (obj[0] & 64)
                ObjectSoundBlockLoopStop(mVehicleSndData, obj);
            if (!(flags & 4))
                OBJ_VEH_1250(obj);
            obj[36] |= 128;
            ObjectHierarchialPartsProcessing(obj, 0, ObjectVehiclePartsCheck, OBJ_VEH_0A34);
        }
        if ((obj[39] & 32) && !(flags & 4)) {
            obj[39] &= ~32;
            ObjectRadarRemove(ID);
        }
    } else if (type == 12) {
        if (HP > 0)
            OBJ_VEH_0918(obj, kind);
        else {
            POST(23, 5);
            OBJ_VEH_0BBC(obj, kind, *(int32_t *)(msg + 4));
        }
    } else if (type == 39) {
        if (!(obj[1] & 128))
            *(int16_t *)PTR(msg, 16) = HP;
        else
            ObjectSavePosition(obj, msg);
    } else if (type == 40) {
        if (!(obj[1] & 128))
            HP = *(int16_t *)PTR(msg, 16);
        else if (ObjectRestorePositionNPathInfo(obj, msg)) {
            obj[0] |= 32;
            if (flags & 4)
                ObjectVehicleAnimDisplayState(obj, 1);
        } else {
            PathSetPositionToPoint(obj, (obj[0] & 32) ? PathGetNumPoints(obj) - 1 : 0);
            if (obj[0] & 32)
                OBJ_VEH_1070(obj, flags);
        }
        if (HP > 0) {
            OBJ_VEH_0918(obj, kind);
            if ((*(uint32_t *)obj & 0x8008) == 0x8008) {
                obj[36] &= 127;
                POST(9, 4);
            }
        } else if (PTR(obj, 8)[10] & 8) {
            EGSAnimShowDetailDef(PTR(obj, 8));
        }
    } else if (type == 2) {
        VEHICLEObjInit(obj, kind, flags);
        obj[0] &= ~16;
        MASK &= ~0xf000;
    }
#undef POST
#undef COLLISION
#undef MASK
#undef HP
#undef ID
#undef PTR
}
