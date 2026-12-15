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

/* OBJ_TGT.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_tgt_* section symbols. */

/* AUTHORED name: OBJ_TGT.BNR +0x05E8 (no SYPHON.MAP symbol). Removes bullet holes or shows the detail and removes damage; bal caller +0x538. */
void OBJ_TGT_05E8(uint8_t *gobj, int32_t source)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    uint8_t *anim = *(uint8_t **)(gobj + 8);
    (void)source;
    if (!(anim[10] & 8)) {
        gobj[0x27] |= 2;
        ObjectRemoveAndIgnoreBulletHoles(gobj);
    } else {
        EGSAnimShowDetailDef(anim);
        EGSDisplayRemoveDamage(gobj);
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0654 (no SYPHON.MAP symbol). Target destroyed: explosion, song, collision removal, damage display; bal caller +0x4E4. */
void OBJ_TGT_0654(uint8_t *gobj, uint8_t *attacker)
{
    extern void ObjectGetTransformedBoundingBox(uint8_t *gobj, int32_t *box);
    extern void sf_func_80072DE0(uint8_t *attacker, uint8_t *gobj, int32_t *box, int32_t *out, void *dir);
    extern void SysPlaySong(int32_t a, int32_t song, uint8_t *gobj, int32_t b);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void EGSDisplayRemoveDamage(uint8_t *gobj);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern uint8_t gExploDir[];
    if (gobj[0] & 0x40) {
        int32_t box[4];
        int32_t out[4];
        ObjectGetTransformedBoundingBox(gobj, box);
        sf_func_80072DE0(attacker, gobj, box, out, gExploDir);
        SysPlaySong(0, 35, gobj, 0);
        CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    }
    if (!((*(uint8_t **)(gobj + 8))[10] & 8))
        gobj[0x27] |= 2;
    else {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0724 (no SYPHON.MAP symbol). Periodic explosion at the model position; final explosion and removal once the vertical velocity is no longer positive; bal caller +0xA0. */
void OBJ_TGT_0724(uint8_t *gobj, uint8_t *done)
{
    extern uint32_t gExeTick;
    extern uint8_t gExploDir[];
    extern void ParticleExplosion(int32_t owner, int32_t *position, void *dir, int32_t size, int32_t a);
    extern void MovementRemoveGobj(uint8_t *gobj);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 velocity;
    int32_t position[3];
    int32_t final[3];
    if ((gExeTick & 3) == (*(uint16_t *)(gobj + 2) & 3)) {
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, 0x800, 0);
    }
    velocity = *(struct V4 *)(*(uint8_t **)(gobj + 0xC) + 0x20);
    if (velocity.y <= 0) {
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        final[0] = source[5];
        final[1] = source[6];
        final[2] = source[7];
        final[1] = -final[1];
        ParticleExplosion(-1, final, gExploDir, 0x1000, 0);
        MovementRemoveGobj(gobj);
        gobj[0x27] |= 2;
        gobj[0] &= ~8;
        *done = 1;
    }
}

void OBJ_TGT_0854(uint8_t *target, int32_t reason, int32_t source)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define MOTION(obj) (*(uint8_t * volatile *)((obj) + 12))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern void damageAtPosition(int32_t, int32_t *, uint32_t) __asm__("DamageExplosion");
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern int32_t rand(void);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int16_t);
    extern void ObjectHugeExplosion(uint8_t *, int32_t);
    register uint8_t *obj __asm__("$18") = target;
    register int32_t mode __asm__("$16") = reason;
    register int32_t origin __asm__("$17");
    register int32_t fullMode __asm__("$19");
    volatile int32_t pos[4];
    volatile int32_t delta[4];
    register uint8_t *initialAnim __asm__("$2");
    register int32_t *frame __asm__("$3");
    register int32_t *position __asm__("$5");
    register int32_t owner __asm__("$4");
    register int32_t width __asm__("$2");
    register int32_t height __asm__("$2");
    register int32_t depth __asm__("$3");
    register uint32_t damageType __asm__("$6");

    __asm__ ("" : "=r"(obj), "=r"(mode) : "0"(obj), "1"(mode));
    initialAnim = ANIM(obj);
    __asm__ ("" : "=r"(initialAnim) : "0"(initialAnim));
    origin = source;
    frame = *(int32_t **)(initialAnim + 12);
    __asm__ ("" : "=r"(frame) : "0"(frame), "r"(origin));
    owner = origin;
    __asm__ ("" : "=r"(owner) : "0"(owner));
    width = frame[5];
    __asm__ ("" : "=r"(width) : "0"(width));
    position = (int32_t *)pos;
    __asm__ ("" : "=r"(position) : "0"(position));
    pos[0] = width;
    height = frame[6];
    __asm__ ("" : "=r"(height) : "0"(height));
    damageType = 0;
    __asm__ ("" : "=r"(damageType) : "0"(damageType));
    pos[1] = height;
    depth = frame[7];
    __asm__ ("" : "=r"(depth) : "0"(depth));
    pos[1] = -height;
    *(int32_t *)&pos[2] = depth;
    damageAtPosition(owner, position, damageType);

    fullMode = mode;
    __asm__ ("" : "=r"(fullMode) : "0"(fullMode));
    mode = (int16_t)mode;
    __asm__ ("" : "=r"(mode) : "0"(mode), "r"(fullMode));
    if (mode == 123) {
        uint8_t *anim = ANIM(obj);
        if (!(anim[10] & 8)) {
            obj[0x27] |= 2;
            ObjectRemoveAndIgnoreBulletHoles(obj);
        } else {
            EGSAnimShowDetailDef(anim);
            EGSDisplayRemoveDamage(obj);
        }
    } else if (mode == 124) {
        obj[0] |= 8;
        MovementAddGobj(obj);
        delta[2] = 0;
        *(int32_t *)&delta[0] = 0;
        delta[1] = (rand() % 10 * 327 + 3276) * 32;
        *(int32_t *)(MOTION(obj) + 0x70) += delta[0];
        *(int32_t *)(MOTION(obj) + 0x74) += delta[1];
        *(int32_t *)(MOTION(obj) + 0x78) += delta[2];
        {
            int32_t turn = rand() % 15 * 4096;
            delta[1] = 0;
            *(int32_t *)&delta[0] = (turn / 360) * 4096;
        }
        delta[2] = ((rand() % 15 * 4096) / 360) * 4096;
        *(int32_t *)(MOTION(obj) + 0xf0) += delta[0];
        *(int32_t *)(MOTION(obj) + 0xf4) += delta[1];
        *(int32_t *)(MOTION(obj) + 0xf8) += delta[2];
        ObjectRemoveAndIgnoreBulletHoles(obj);
        obj[0x24] |= 0x40;
    } else {
        int32_t reference;
        if (*(int16_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x4a)) {
            uint8_t *anim = ANIM(obj);
            if (!(anim[10] & 8)) {
                obj[0x27] |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef(anim);
                EGSDisplayRemoveDamage(obj);
            }
        }
        reference = *(int32_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x30);
        if (reference != -1) {
            SfAddress *objects = gGobjArray;
            uint8_t *linked = (uint8_t *)(uintptr_t)objects[reference];
            uint8_t *attacker;
            *(int16_t *)(*(uint8_t **)(linked + 24) + 8) = 1;
            attacker = origin == -1 ? 0 : (uint8_t *)(uintptr_t)objects[origin];
            DamageGOBJDestroy(linked, attacker, 16);
        }
        {
            register int32_t explosionMode __asm__("$2") = (int16_t)fullMode;
            __asm__ ("" : "=r"(explosionMode) : "0"(explosionMode));
            if (explosionMode == 33)
                ObjectHugeExplosion(obj, origin);
        }
    }
#undef OBJECT_ID
#undef MOTION
#undef ANIM
}

/* AUTHORED name: OBJ_TGT.BNR +0x0C18 (no SYPHON.MAP symbol). Periodic explosion at the model position and path handling; bal caller +0xBC. */
void OBJ_TGT_0C18(uint8_t *gobj, uint8_t *done)
{
    extern uint32_t gExeTick;
    extern uint8_t gExploDir[];
    extern uint8_t gPathData_80114010[];
    extern void ParticleExplosion(int32_t owner, int32_t *position, void *dir, int32_t size, int32_t a);
    extern void PathHandleEx(uint8_t *gobj, void *path, int32_t a, int32_t b, int32_t c, int32_t d, uint8_t *done);
    if ((gExeTick & 3) == (*(uint16_t *)(gobj + 2) & 3)) {
        int32_t position[3];
        int32_t *source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, 0x800, 0);
    }
    PathHandleEx(gobj, gPathData_80114010, 4, 0, -1, -1, done);
    if (*done) {
        gobj[0] &= ~8;
        gobj[0x27] |= 2;
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0CF4 (no SYPHON.MAP symbol). Shows the fire particle at the model position (y negated) and starts the water loop sound once; bal callers +0x128, +0x4C8. */
void OBJ_TGT_0CF4(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ObjectSoundBlockLoopStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern uint8_t mWaterSndData[];
    uint8_t flags = gobj[0];
    if (!(flags & 2)) {
        int32_t position[3];
        int32_t *source;
        gobj[0] = flags | 2;
        source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleFireShow(*(int16_t *)(gobj + 2), position, 0x400, 0);
        ObjectSoundBlockLoopStart(mWaterSndData, 0, 47, gobj);
    }
}

/* AUTHORED name: OBJ_TGT.BNR +0x0D88 (no SYPHON.MAP symbol). Hides the fire particle and stops the water loop sound; bal caller +0x218. */
void OBJ_TGT_0D88(uint8_t *gobj)
{
    extern void ParticleFireHide(int16_t index);
    extern void ObjectSoundBlockLoopStop(uint8_t *data, uint8_t *gobj);
    extern uint8_t mWaterSndData[];
    if (gobj[0] & 2) {
        gobj[0] &= ~2;
        ParticleFireHide(*(int16_t *)(gobj + 2));
        ObjectSoundBlockLoopStop(mWaterSndData, gobj);
    }
}
