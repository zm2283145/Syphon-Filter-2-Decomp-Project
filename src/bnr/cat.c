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

/* AUTHORED name: OBJ_CAT.BNR +0x0378 (no SYPHON.MAP symbol). Catwalk fall: movement, message 9, sound, camera shake; bal caller +0x188. */
void OBJ_CAT_0378(uint8_t *gobj, uint8_t *message)
{
    extern void MovementAddGobj(uint8_t *gobj);
    extern void ObjectSoundBlockStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern void GameCameraShakeStart(SfAddress camera, void *shake, int32_t a, int32_t b,
                                     void *vector, SfAddress model, int32_t c);
    extern uint8_t mFallingCatwalkSndData[];
    extern uint8_t mCatwalkShakeVec[];
    extern uint8_t D_8012C8C4[];
    uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 4)];
    gobj[0] = 0;
    gobj[1] = (gobj[1] & ~7) | 1;
    MovementAddGobj(gobj);
    SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    ObjectSoundBlockStart(mFallingCatwalkSndData, 0, 44, gobj);
    GameCameraShakeStart(*(SfAddress *)(*(uint8_t **)(other + 0x20) + 0xE0), D_8012C8C4, 20, 1,
                         mCatwalkShakeVec, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 12), 0);
}

void OBJ_CAT_0448(uint8_t *obj)
{
    typedef struct {
        int32_t x, y, z, pad;
    } CatVector;
#define MOTION(obj) (*(uint8_t * volatile *)((obj) + 12))
/* Retail reads and stores the first component even when adding zero. */
#define ACCEL(obj, axis) (*(volatile int32_t *)(MOTION(obj) + 0xf0 + (axis) * 4))
#define ACCEL_Z(obj) (*(int32_t *)(MOTION(obj) + 0xf8))
    extern int32_t PathGetVelocity(uint8_t *);
    extern void PathGetPoint(uint8_t *, int32_t, CatVector *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void MatrixNormal_0(uint8_t *, uint8_t *);
    extern void MovementRemoveGobj(uint8_t *);
    uint8_t *motion = MOTION(obj);
    uint8_t finished;
    CatVector pathPoint;
    CatVector spin;
    CatVector acceleration;
    int32_t phase;

    if (!motion)
        return;

    phase = obj[1] & 7;
    finished = 0;
    if (phase == 1) {
        int32_t peak;
        obj[0]++;
        peak = (obj[1] & 0x80) ? PathGetVelocity(obj) : 13;
        if (obj[0] >= peak) {
            register int32_t height __asm__("$2");
            ObjectRemoveAndIgnoreBulletHoles(obj);
            obj[1] = (obj[1] & ~7) | 2;
            pathPoint.y = 0;
            pathPoint.x = 0;
            pathPoint.z = 0x16c16;
            __asm__ volatile ("" : : "m"(pathPoint) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += pathPoint.y;
            ACCEL_Z(obj) += pathPoint.z;
            PathGetPoint(obj, 1, &pathPoint);
            height = pathPoint.y;
            __asm__ ("" : "=r"(height) : "0"(height));
            *(int32_t *)(obj + 4) = height;
            *(int16_t *)(MOTION(obj) + 0x106) = height;
        } else if (obj[0] & 1) {
            spin.z = (obj[0] & 2) ? -326223 : 326223;
            spin.y = 0;
            spin.x = 0;
            __asm__ volatile ("" : : "m"(spin) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += spin.y;
            ACCEL_Z(obj) += spin.z;
        }
    } else if (phase == 2 && *(int32_t *)(motion + 4) < *(int16_t *)(motion + 0x106) + 75) {
        pathPoint = *(CatVector *)(motion + 0x30);
        spin = *(CatVector *)(MOTION(obj) + 0xb0);
        __asm__ volatile ("" : : "m"(pathPoint), "m"(spin) : "memory");
        if ((uint32_t)pathPoint.y <= 10000 && spin.z == 0) {
            obj[1] = (obj[1] & ~7) | 3;
            acceleration.y = 0;
            acceleration.x = 0;
            acceleration.z = -932067;
            __asm__ volatile ("" : : "m"(acceleration) : "memory");
            ACCEL(obj, 0) += 0;
            ACCEL(obj, 1) += acceleration.y;
            ACCEL_Z(obj) += acceleration.z;
            SysPlaySong(0, 16, obj, 0);
        }
    } else if ((obj[1] & 7) == 3 && (uint8_t)movementGobjIsStopMoving(obj)) {
        uint8_t *frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 12);
        finished = 1;
        *(int16_t *)(frame + 2) = 0;
        *(int16_t *)(frame + 14) = 0;
        *(int16_t *)(frame + 6) = 0;
        *(int16_t *)(frame + 10) = 0;
        MatrixNormal_0(frame, frame);
        obj[0x24] |= 0x80;
        MovementRemoveGobj(obj);
        obj[1] = (obj[1] & ~7) | 4;
        *(int16_t *)(*(uint8_t **)(obj + 24) + 8) = -1;
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(obj + 2) | 0x150000, 0, 0, 0);
    }

    if (!finished) {
        int16_t id = *(int16_t *)(obj + 2);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
#undef ACCEL
#undef ACCEL_Z
#undef MOTION
}

/* AUTHORED name: OBJ_CAT.BNR +0x07B4 (no SYPHON.MAP symbol). Catwalk fall start: path end point, movement, bullet holes, sound; bal caller +0x24C. */
void OBJ_CAT_07B4(uint8_t *gobj)
{
    extern int32_t PathGetNumPoints(uint8_t *gobj);
    extern void PathGetPoint(uint8_t *gobj, int32_t index, int32_t *point);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    extern void ObjectSoundBlockStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern uint8_t mFallingCatwalkSndData[];
    int32_t point[3];
    gobj[0] |= 8;
    PathGetPoint(gobj, PathGetNumPoints(gobj) - 1, point);
    MovementAddGobj(gobj);
    *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x106) = point[1];
    ObjectRemoveAndIgnoreBulletHoles(gobj);
    ObjectSoundBlockStart(mFallingCatwalkSndData, 0, 46, gobj);
    gobj[0x24] |= 0x40;
}

/* AUTHORED name: OBJ_CAT.BNR +0x0840 (no SYPHON.MAP symbol). Falling catwalk update: fire particles follow the model, sound volume scaled by the object speed, removal and message 1 once it stops; bal caller +0x84. */
void OBJ_CAT_0840(uint8_t *gobj)
{
    extern void ParticleFireMove(int16_t index, int32_t *position);
    extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj, int16_t *volume, int16_t *pan);
    extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song, int16_t volume, int16_t pan);
    extern void MovementRemoveGobj(uint8_t *gobj);
    int32_t position[3];
    int16_t volume;
    int16_t pan;
    int32_t *source;
    int32_t *where;
    uint8_t *info;
    int32_t scale;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    where = position;
    if (gobj[0] & 0x40)
        ParticleFireMove(*(int16_t *)(gobj + 2), where);
    info = *(uint8_t **)(gobj + 0xC);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        SysSoundGetSongVolPan(0, 0x10, gobj, &volume, &pan);
        volume = volume * (scale >> 9) >> 7;
        SysSoundPlaySongVolPan(0, 0x10, volume, pan);
    }
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        gobj[0x24] &= ~0x40;
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = -1;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0x150000, 0, 0, 0);
    }
}

/* AUTHORED name: OBJ_CAT.BNR +0x09A0 (no SYPHON.MAP symbol). Shows the fire particle at the model position (y negated) and starts its sound; bal caller +0xE0. */
void OBJ_CAT_09A0(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    int32_t position[3];
    int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    ParticleFireShow(*(int16_t *)(gobj + 2), position, 0x800, 2);
    ObjectSmallFireSndStart(gobj);
}

/* OBJ_CAT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_cat_* section symbols. */

/* AUTHORED name: OBJ_CAT.BNR +0x0A10 (no SYPHON.MAP symbol). Hides the fire particle and stops its sound; bal caller +0x150. */
void OBJ_CAT_0A10(uint8_t *gobj)
{
    extern void ParticleFireHide(int16_t index);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    ParticleFireHide(*(int16_t *)(gobj + 2));
    ObjectSmallFireSndStop(gobj);
}
