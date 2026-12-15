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

/* AUTHORED name: OBJ_VEH.BNR +0x08C4 (no SYPHON.MAP symbol). Sets the detail nibble of word +4 and shows the anim detail; bal caller +0xC18. */
void OBJ_VEH_08C4(uint8_t *gobj, int32_t level)
{
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    uint8_t *anim;
    *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | ((level << 8) & 0xF00);
    anim = *(uint8_t **)(gobj + 8);
    if (anim[10] & 8)
        EGSAnimShowDetailDef(anim);
}

/* AUTHORED name: OBJ_VEH.BNR +0x0918 (no SYPHON.MAP symbol). Damage thirds to the detail nibble, fire via +0x2414 at state 1; bal callers +0x6A0, +0x7F4. */
void OBJ_VEH_0918(uint8_t *gobj)
{
    extern void OBJ_VEH_2414(uint8_t *gobj);
    uint8_t *damage = *(uint8_t **)(gobj + 0x18);
    int32_t max = *(int16_t *)(damage + 6);
    int32_t hits;
    int32_t third = max / 3;
    int32_t twothirds = max * 2 / 3;
    int32_t state;
    hits = *(int16_t *)(damage + 8);
    if (hits < third)
        state = 2;
    else
        state = hits < twothirds;
    if (state != (*(uint32_t *)(gobj + 4) & 0xF00) >> 8) {
        *(uint32_t *)(gobj + 4) = (*(uint32_t *)(gobj + 4) & ~0xF00) | (state << 8);
        if (state == 1)
            OBJ_VEH_2414(gobj);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x09C8 (no SYPHON.MAP symbol). Parts predicate by kind; s7-relative callback pointer passed at +0x598 and +0xDF8. */
int32_t OBJ_VEH_09C8(uint8_t *gobj, int32_t kind)
{
    int32_t result = 0;
    if (kind == 37 || kind == 44
        || ((kind == 32 || kind == 33)
            && *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x4A) == 0))
        result = 1;
    return result;
}

/* OBJ_VEH.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_veh_* section symbols. */

/* AUTHORED name: OBJ_VEH.BNR +0x0A34 (no SYPHON.MAP symbol). Sets flag 0x80 in byte +0x24; module-base (s7) relative callback pointer passed at +0x640. */
void OBJ_VEH_0A34(uint8_t *gobj)
{
    gobj[0x24] |= 0x80;
}

/* AUTHORED name: OBJ_VEH.BNR +0x0A48 (no SYPHON.MAP symbol). ObjectRemoveAndIgnoreBulletHoles wrapper; s7-relative callback pointer passed to ObjectHierarchialPartsProcessing at +0x5A0 and +0xE00. */
void OBJ_VEH_0A48(uint8_t *gobj)
{
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *gobj);
    ObjectRemoveAndIgnoreBulletHoles(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x0A68 (no SYPHON.MAP symbol). Vehicle destroy callback (anim state for kinds 58/36); s7-relative callback pointer passed at +0xD70. */
void OBJ_VEH_0A68(uint8_t *gobj, int32_t attacker)
{
    extern void ObjectForceAnimDisplayState(uint8_t *gobj, int32_t state);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    uint8_t kind = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 0x2A];
    if (kind == 58 || kind == 36)
        ObjectForceAnimDisplayState(gobj, 0);
    DamageGOBJDestroy(gobj, attacker != -1 ? (uint8_t *)(uintptr_t)gGobjArray[attacker] : 0, 16);
}

/* AUTHORED name: OBJ_VEH.BNR +0x0B1C (no SYPHON.MAP symbol). Destroys the vehicle when a point is within 640 units; bal callers +0xCA8, +0xCCC. */
void OBJ_VEH_0B1C(uint8_t *gobj, uint8_t *attacker, int32_t *point)
{
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    SfOffset4 position;
    int32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&position, point, &distance);
    if (distance < 641 && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
        DamageGOBJDestroy(gobj, attacker, 18);
}

void OBJ_VEH_0BBC(uint8_t *obj, int32_t path, int32_t attackerId)
{
#define PTR(p,off) (*(uint8_t **)((p) + (off)))
#define WORD(p,off) (*(int32_t *)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define INFO(off) (*(int16_t *)(gameObjectsInfo + ID * 76 + (off)))
    typedef struct { int32_t lift, scale; } Impulse;
    extern Impulse OBJ_VEH_D_2948[8];
    extern uint8_t *gPlayerInfo[], *gPlayer2Info[];
    extern void OBJ_VEH_08C4(uint8_t *, int32_t);
    extern void OBJ_VEH_24C4(uint8_t *);
    extern void OBJ_VEH_0B1C(uint8_t *, uint8_t *, int32_t *);
    extern int32_t OBJ_VEH_09C8(uint8_t *, int32_t);
    extern void OBJ_VEH_0A48(uint8_t *);
    extern void OBJ_VEH_0A68(uint8_t *, int32_t);
    extern void ObjectExplosion(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectMedFireSndStart(uint8_t *);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int32_t, int32_t (*)(), void (*)());
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void MovementAddGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern int32_t rand(void);
    SfSpVec spin, position, origin;
    Impulse table[8];
    Impulse *impulse;
    int32_t source, index, bits, x, z, id;

    register int32_t attacker __asm__("$18");
    register int32_t sourceId __asm__("$6") = attackerId;

    {
        uint8_t *frame = PTR(PTR(obj, 8), 12);
        int32_t y, z;
        register int32_t first __asm__("$2") = WORD(frame, 20);
        __asm__("" : "=r"(first), "=r"(sourceId) : "0"(first), "1"(sourceId));
        attacker = sourceId;
        __asm__("" : "=r"(attacker), "=r"(first) : "0"(attacker), "1"(first));
        position.x = first;
        y = WORD(frame, 24);
        position.y = y;
        __asm__ volatile("" : : "m"(position.y));
        z = WORD(frame, 28);
        position.y = -y;
        position.z = z;
    }
    obj[0] |= 128;
    OBJ_VEH_08C4(obj, 3);
    if (*(uint32_t *)(obj + 4) & 0xf00)
        OBJ_VEH_24C4(obj);
    ObjectExplosion(&position.x, 4096, attacker);
    if (!(obj[1] & 128) && (INFO(74) & 2)) {
        OBJ_VEH_0B1C(gPlayerInfo[0], obj, &position.x);
        if (gMultiPlayerFlag)
            OBJ_VEH_0B1C(gPlayer2Info[0], obj, &position.x);
    }
    ParticleFireShow(ID, &position.x, 2730, 2);
    SysPlaySong(0, 17, obj, 0);
    source = INFO(72);
    if (source != -1) {
        uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[source];
        other[0] |= 64;
        ObjectMedFireSndStart(other);
    }
    ObjectHierarchialPartsProcessing(obj, attacker, ObjectVehiclePartsCheck, OBJ_VEH_0A68);
    MovementAddGobj(obj);
    {
        register uint32_t flags __asm__("$2") = obj[0];
        register uint8_t *model __asm__("$3") = PTR(obj, 8);
        int32_t y, z;
        __asm__("" : "=r"(flags), "=r"(model) : "0"(flags), "1"(model));
        obj[0] = flags | 8;
        model = PTR(model, 12);
        origin.x = WORD(model, 20);
        y = WORD(model, 24);
        origin.y = y;
        __asm__ volatile("" : : "m"(origin.y));
        z = WORD(model, 28);
        origin.y = -y;
        origin.z = z;
        *(SfSpVec *)(PTR(obj, 12) + 64) = origin;
    }
    ObjectRemoveAndIgnoreBulletHoles(obj);
    ObjectHierarchialPartsProcessing(obj, 0, OBJ_VEH_09C8, OBJ_VEH_0A48);
    __builtin_memcpy(table, OBJ_VEH_D_2948, sizeof(table));
    MovementBasicInfoReset((uint32_t *)PTR(obj, 12), 0);
    MovementBasicInfoReset((uint32_t *)(PTR(obj, 12) + 128), 0);
    index = rand() & 3;
    if (!((0xc001c >> sf2_level_index[0]) & 1))
        index += 4;
    {
        register int32_t offset __asm__("$3") = index * sizeof(Impulse);
        register uint8_t *base __asm__("$2");
        __asm__("" : "=r"(offset) : "0"(offset) : "$2");
        base = (uint8_t *)table;
        __asm__("" : "=r"(base), "=r"(offset) : "0"(base), "1"(offset));
        impulse = (Impulse *)(base + offset);
    }
    spin.x = spin.z = 0;
    spin.y = impulse->lift;
    WORD(PTR(obj, 12), 112) += spin.x;
    WORD(PTR(obj, 12), 116) += spin.y;
    WORD(PTR(obj, 12), 120) += spin.z;
    bits = rand();
    x = (bits & 1) ? 1 : -1;
    z = (bits & 2) ? 1 : -1;
    spin.x = x * 2896;
    spin.y = 0;
    spin.z = z * 2896;
    {
        int32_t scaled = EGSMathFIXMul(spin.x, impulse->scale);
        int32_t factor = impulse->scale;
        spin.x = scaled;
        spin.y = EGSMathFIXMul(spin.y, factor);
    }
    spin.z = EGSMathFIXMul(spin.z, impulse->scale);
    PTR(obj, 12)[257] = 7;
    WORD(PTR(obj, 12), 240) += spin.x;
    WORD(PTR(obj, 12), 244) += spin.y;
    WORD(PTR(obj, 12), 248) += spin.z;
    id = ID;
    SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
#undef INFO
#undef ID
#undef WORD
#undef PTR
}

/* AUTHORED name: OBJ_VEH.BNR +0x1028 (no SYPHON.MAP symbol). Timer callback posting message 16; s7-relative pointer passed to SysExeTickQueueTimer at +0x10B4. */
void OBJ_VEH_1028(uint8_t *gobj)
{
    int32_t index;
    gobj[0] &= ~0x20;
    index = *(int16_t *)(gobj + 2);
    SysPostMessage(16, 2, index, index, 0, 0, 0, 0);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1070 (no SYPHON.MAP symbol). On flag 4: anim display state, message 23, and queues the +0x1028 timer callback ($s7-relative pointer); bal callers +0x7D4, +0x1218. */
void OBJ_VEH_1070(uint8_t *gobj, uint32_t flags)
{
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    extern void OBJ_VEH_1028(uint8_t *gobj);
    int32_t index;
    if (flags & 4) {
        ObjectVehicleAnimDisplayState(gobj, 0);
        index = *(int16_t *)(gobj + 2);
        SysPostMessage(23, 2, index, index, 0, 0, 0, 0);
        SysExeTickQueueTimer(OBJ_VEH_1028, 4, gobj);
    }
}

void OBJ_VEH_10DC(uint8_t *gobj, int32_t path, uint32_t flags, uint8_t *reached, uint8_t *done)
{
    extern uint8_t *gPlayerInfo;
    extern SfAddress mSndBankList[];
    extern uint8_t gPathData_80114010[];
    extern void snd_SetSoundPitchBend(SfAddress bank, int32_t sound, int16_t bend);
    extern int32_t snd_GetSoundPitch(SfAddress bank, int32_t sound, int32_t voice);
    extern void snd_SetSoundPitch(SfAddress bank, int32_t sound, int32_t pitch);
    extern int32_t MovementCalculateApproachSpeed(uint8_t *gobj, uint8_t *target, int32_t mode);
    extern int32_t OBJ_VEH_1358(uint8_t *gobj, int32_t path, uint32_t flags, void *data, int32_t a, int32_t b,
                             int32_t c, int32_t d, uint8_t *reached, uint8_t *done, int32_t e);
    extern void OBJ_VEH_1070(uint8_t *gobj, uint32_t flags);
    uint8_t *player = gPlayerInfo;
    int32_t sound = gobj[1] & 0x7F;
    SfAddress bank = mSndBankList[0];
    register uint32_t driving __asm__("$21");
    register uint32_t state __asm__("$2") =
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 0x20) + 0xDC) + 0x1D8) == 0x12;
    __asm__("" : "=r"(state) : "0"(state));
    driving = state;
    if (sound) {
        int32_t doppler;
        snd_SetSoundPitchBend(bank, sound, (gobj[6] * 0x7FFF) >> 4);
        doppler = snd_GetDopplerPitchMod(GameVelocityToMilesPerHour(MovementCalculateApproachSpeed(gobj, player, driving)));
        snd_SetSoundPitch(bank, sound, snd_GetSoundPitch(bank, sound, -1) + doppler);
    }
    OBJ_VEH_1358(gobj, path, flags, gPathData_80114010, 4, (flags & 4) ? 2 : 0, -1, -1, reached, done, 0);
    if (*done)
        OBJ_VEH_1070(gobj, flags);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1250 (no SYPHON.MAP symbol). Timer callback: stops the object's looping song; s7-relative pointer passed to SysExeTickQueueTimer at +0x1330, bal caller +0x620. */
void OBJ_VEH_1250(uint8_t *gobj)
{
    extern void ObjectGetSong(int32_t kind, int32_t sound, int32_t n, int32_t *bank, int32_t *song);
    extern int32_t snd_IsSoundALooper(SfAddress bank, int32_t song);
    extern void SysStopSong(int32_t bank, int32_t song);
    extern SfAddress mSndBankList[];
    int32_t bank;
    int32_t song;
    int32_t id;
    id = *(int16_t *)(gobj + 2);
    bank = -1;
    song = -1;
    ObjectGetSong(gameObjectsInfo[id * 76 + 0x2A], *(int16_t *)(gameObjectsInfo + id * 76 + 0x4A), 2, &bank, &song);
    if (bank != -1 && song != -1 && snd_IsSoundALooper(mSndBankList[bank], song))
        SysStopSong(bank, song);
}

/* AUTHORED name: OBJ_VEH.BNR +0x1308 (no SYPHON.MAP symbol). Starts the ambient sound and queues the +0x1250 stop callback ($s7-relative pointer); bal caller +0x1728. */
void OBJ_VEH_1308(uint8_t *gobj, int32_t kind, int32_t sound)
{
    extern void ObjectStartAmbientSoundCheck(int32_t kind, int32_t sound, int32_t n, uint8_t *gobj, int32_t e);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    extern void OBJ_VEH_1250(uint8_t *gobj);
    ObjectStartAmbientSoundCheck(kind, sound, 2, gobj, 0);
    SysExeTickQueueTimer(OBJ_VEH_1250, 5, gobj);
}

/* Follow a path segment, damping pitch and reporting approach and stop.
 * Register bindings and empty barriers preserve the PSY-Q scheduling.
 * $s7 is the heap module base and stays reserved across all calls. */
int32_t OBJ_VEH_1358(uint8_t *object, int32_t kind, uint32_t options, void *unused,
                     int32_t mode, int32_t action, int32_t startIndex, int32_t endIndex,
                     uint8_t *reached, uint8_t *done, int32_t threshold)
{
    typedef struct { int16_t x, y, z, pad; } Point;
    typedef struct { int32_t count; Point *points; } Path;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef SfSpVec Vec;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, Path **);
    extern int32_t EGSMath_VectorModulus(void *, int32_t *);
    extern void OBJ_VEH_1308(uint8_t *, int32_t, int32_t);
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(Vec *, Vec *);
    extern void RotMatrixYXZ(Angles *, SfSpMatrix *);
    extern void EGSGeometry_PointProjectOnPlane(Vec *, SfSpPlane *, Vec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, SfSpMatrix *);
    extern void GameSysRequestMove(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    Vec start, end, unit, angles;
    SfSpMatrix matrix;
    Vec position, size;
    struct { int32_t count; Path *path; } pathInfo;
#define path pathInfo.path
#define countOut pathInfo.count
    Vec initial, distance;
    struct { int32_t along, pad; } projection;
#define along projection.along
    Vec velocity;
    struct { int32_t speed, pad; } magnitude;
#define speed magnitude.speed
    Vec front;
    struct { int32_t dot, pad; } alignment;
#define dot alignment.dot
    union { Vec projected; struct { Angles rotation, temp; } angle; } output;
    SfSpPlane plane;
    Vec delta;
    struct { int32_t kind, pad; } saved;
#define pathKind saved.kind
    int32_t from;
    int32_t divisor;
    register int32_t first __asm__("$16") = startIndex;
    register int32_t last __asm__("$17") = endIndex;
    register uint8_t *obj __asm__("$18") = object;
    uint32_t flags = options;
    register uint8_t *movement __asm__("$21");
    register uint8_t *frame __asm__("$20");
    uint8_t fast;
    uint8_t reverse;
    int32_t to;
    int32_t cutoff;
    int32_t next;
    int32_t accel;
    int32_t x, y, z, offset, sizeY, ticks;
    int32_t limit;
    Vec *bounds;
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define S(p,n) (*(int16_t *)((p)+(n)))
#define V(p,n) (*(Vec *)((p)+(n)))
#define MOVE PTR(obj, 12)
#define GEAR ((*(uint32_t *)(obj+4) & 0xff0000) >> 16)
#define SET_GEAR(v) (*(uint32_t *)(obj+4) = (*(uint32_t *)(obj+4) & ~0xff0000u) | (((v)<<16)&0xff0000u))
#define GETPOS(v) do {                                \
    (v).x = W(frame, 20);                             \
    (v).y = W(frame, 24);                             \
    __asm__ volatile("" : : "m"((v).y));              \
    (v).z = W(frame, 28);                             \
    (v).y = -(v).y;                                   \
} while(0)
#define SIGN(v) ((v)>0 ? 1 : (v)>>31)
    __asm__("" : : "r"(first));
    __asm__("" : : "r"(flags), "r"(obj));
    fast = 0;
    pathKind = kind;

    path = 0;
    movement = MOVE;
    if (sf2_level_index[0] != 18)
        fast = sf2_level_index[0] != 2 && sf2_level_index[0] != 3;
    LevelGetPathInfo(S(obj, 2), &countOut, &path);
    {
        register int32_t index __asm__("$3") = (int16_t)first;
        register int32_t mask __asm__("$2");
        int32_t missing;
        __asm__("" : "=r"(index) : "0"(index));
        missing = -1;
        __asm__("" : "=r"(index), "=r"(missing) : "0"(index), "1"(missing));
        mask = -(index != -1);
        __asm__("" : "=r"(mask) : "0"(mask), "r"(missing));
        index &= mask;
        __asm__("" : "=r"(index) : "0"(index));
        {
            register int32_t shifted __asm__("$2") = (uint32_t)last << 16;
            __asm__("" : "=r"(shifted), "=r"(index) : "0"(shifted), "1"(index));
            from = index;
            {
                register uint8_t *anim __asm__("$3") = PTR(obj,8);
                __asm__("" : "=r"(anim), "=r"(shifted) : "0"(anim), "1"(shifted));
                frame = PTR(anim,12);
            }
            shifted >>= 16;
            __asm__("" : "=r"(shifted), "=r"(missing) : "0"(shifted), "1"(missing));
            to = shifted == missing ? path->count - 1 : shifted;
        }
    }
    if (W(movement,0x124) == from) {
        GETPOS(initial);
        W(MOVE,0x80) = 0;
        W(MOVE,0x84) = 0;
        W(MOVE,0x88) = 0;
        W(movement,0x124)++;
    }
    {
        register int32_t firstX __asm__("$2") = W(frame,20);
        register Path *route __asm__("$5") = path;
        __asm__("" : "=r"(route), "=r"(firstX) : "0"(route), "1"(firstX));
        position.x = firstX;
        position.y = W(frame,24);
        __asm__ volatile("" : : "m"(position.y));
        position.z = W(frame,28);
        position.y = -position.y;
        end.x = route->points[to].x;
        end.y = route->points[to].y;
        end.z = route->points[to].z;
        start.x = route->points[from].x;
        start.y = route->points[from].y;
        start.z = route->points[from].z;
    }
    unit.x = end.x - start.x;
    unit.y = end.y - start.y;
    unit.z = end.z - start.z;
    GTEMath_VectorNormal((uint32_t *)&unit, (uint32_t *)&unit);
    distance.x = end.x - position.x;
    distance.y = end.y - position.y;
    distance.z = end.z - position.z;
    x = EGSMathFIXMul(distance.x, unit.x);
    y = EGSMathFIXMul(distance.y, unit.y);
    z = EGSMathFIXMul(distance.z, unit.z);

    bounds = *(Vec **)(PTR(obj,8)+16);
    size.x = bounds[1].x - bounds[0].x;
    size.y = bounds[1].y - bounds[0].y;
    size.z = bounds[1].z - bounds[0].z;
    along = x+y+z;
    limit = W(movement,0x140) << 12;
    velocity = V(MOVE,0x70);
    EGSMath_VectorModulus(&velocity,&speed);
    __asm__("" : : "r"(flags));
    if (!fast) {
        register int32_t scale __asm__("$2") = 11;
        __asm__("" : "=r"(scale) : "0"(scale));
        __asm__("" : : "r"(flags) : "$19", "$22");
        scale = limit * scale;
        divisor = 12;
        cutoff = scale / 8192;
    } else {
        divisor = 1;
        cutoff = 0;
    }

    __asm__("" : : "r"(flags));
    if ((along < cutoff || along <= 0) && action != 2) {
        uint32_t gear;

        next = speed - (W(movement,0x140)<<12)/divisor;
        {
            int32_t clamped = speed;
            if (next < clamped)
                clamped = next;
            next = clamped;
        }
        {
            register int32_t positive __asm__("$2") = next > 0;
            __asm__("" : "=r"(positive) : "0"(positive));
            next &= -positive;
        }
        accel = next - speed;
        gear = GEAR;
        if (gear) {
            if (gear==3)
                OBJ_VEH_1308(obj,pathKind,flags);
            {
                register uint32_t old __asm__("$3") = *(uint32_t *)(obj+4);
                register uint32_t clear __asm__("$5") = ~0xff0000u;
                register uint32_t lowered __asm__("$2") = old & 0xff0000u;
                old &= clear;
                lowered = (lowered - 0x10000) & 0xff0000u;
                old |= lowered;
                *(uint32_t *)(obj+4) = old;
            }
        }
    } else {
        int32_t top = W(movement,0x140) << 12;
        accel = top - speed;
        if (flags & 2) {
            register int32_t requested __asm__("$3") = accel;
            __asm__("" : "=r"(requested) : "0"(requested));
            if (top < requested)
                requested = top;
            accel = requested;
        } else {
            register int32_t requested __asm__("$5") = accel;
            __asm__("" : "=r"(requested) : "0"(requested));
            if (top/60 < requested)
                requested = top/60;
            accel = requested;
        }
        next = speed + accel;
        if (!(obj[0] & 128)) {
            if (GEAR<16 && !(flags&4)) {
                uint32_t raised = GEAR+1;
                SET_GEAR(raised);
                if (GEAR==16)
                    obj[0] |= 128;
            }
        } else if (GEAR >= 4) {
            uint32_t lowered = GEAR-1;
            SET_GEAR(lowered);
        }
    }
    {
        int32_t pitch, rate, previous, step;
        register int32_t signPitch __asm__("$3");
        register int32_t signRate __asm__("$2");
        int32_t force;
        rate = W(MOVE,0xa0);
        pitch = W(MOVE,0x80);
        front.x = S(frame,4);
        front.y = S(frame,10);
        front.z = S(frame,16);
        front.y = -front.y;
        dot = front.x*unit.x + front.y*unit.y + front.z*unit.z;
        reverse = dot < 0;

        force = (-7 * accel)/8;
        if (reverse)
            force = -force;
        __asm__("" : "=r"(force) : "0"(force) : "$5");
        force += -((pitch<<12)+rate+force)/4;
        previous = force;
        force += -(rate + force)/64;
        if (!force)
        {
            register int32_t sign __asm__("$2") = SIGN(previous);
            __asm__("" : "=r"(sign) : "0"(sign));
            force = sign;
        }
        rate = (W(MOVE,0xa0) += force);
        step = rate/4096;
        {
            register int32_t sign __asm__("$2") = SIGN(pitch);
            __asm__("" : "=r"(sign) : "0"(sign));
            signPitch = sign;
        }
        {
            register int32_t sign __asm__("$2") = SIGN(rate);
            __asm__("" : "=r"(sign) : "0"(sign));
            signRate = sign;
        }
        if (!step && pitch && signRate != signPitch)
            step = signRate;
        W(MOVE,0x80) += step;
    }
    angles.y = ratan2(unit.x, unit.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&unit,&angles);
    angles.z = 0;
    if (reverse)
        angles.y = -angles.y;
    angles.x = W(MOVE,0x80);
    memset(&output.angle.temp,0,8);
    output.angle.temp.x = angles.x;
    output.angle.temp.y = angles.y;
    output.angle.temp.z = angles.z;
    output.angle.rotation = output.angle.temp;
    RotMatrixYXZ(&output.angle.rotation,&matrix);
    V(MOVE,0xc0) = V(MOVE,0x80) = angles;
    {
        register int32_t largest __asm__("$3") = size.y;
        register int32_t depth __asm__("$4") = size.z;
        register int32_t width __asm__("$5") = size.x;
        __asm__("" : "=r"(largest), "=r"(depth), "=r"(width) : "0"(largest), "1"(depth), "2"(width));
        sizeY = width;
        if (largest < depth)
            largest = depth;
        if (sizeY < largest)
            sizeY = largest;
    }
    {
        register int32_t product __asm__("$2");
        if (rsin(angles.x)>=0) {
            product = sizeY * rsin(angles.x);
        } else {
            product = sizeY * -rsin(angles.x);
        }

        offset = product / 2;
    }
    offset /= 8;
    offset /= 4096;
    plane.point = position;
    plane.normal = unit;
    EGSGeometry_PointProjectOnPlane(&end,&plane,&output.projected);
    offset = output.projected.y + offset - position.y;
    delta.x = EGSMathFIXMul(unit.x,next);
    delta.y = EGSMathFIXMul(unit.y,next);
    delta.z = EGSMathFIXMul(unit.z,next);
    V(MOVE,0x70) = delta;
    delta.x /= 4096;
    delta.y /= 4096;
    delta.z /= 4096;
    delta.y = offset;
    V(movement,0x144) = delta;
    EGSFrameSetRotationMatrix(frame,0,&matrix);
    GameSysRequestMove(obj);
    *reached = 0;
    *done = 0;
    if (action==2 && along<=0) {
        *reached = 1;
        *done = 1;
        PathSetPositionToPoint(obj,from);
        return 1;
    }
    {
        int32_t top = W(movement,0x140)<<12;
        if (along > cutoff) {
            ticks = ((along-cutoff)<<12)/top;
            ticks += divisor;
        } else if (speed)
            ticks = ((along<<13)/speed)/4096 + 1;
        else
            ticks = 0;
    }
    if ((along<=cutoff && !speed) || threshold >= ticks)
        *reached = 1;
    if (along<=cutoff && !speed) {
        int32_t rate = W(MOVE,0xa0);
        if (rate<0) rate = -rate;
        if (rate<922) {
            int32_t pitch = W(MOVE,0x80);
            if (pitch<0) pitch = -pitch;
            if (pitch<2) {
                *done = 1;
                W(MOVE,0xa0) = 0;
                W(MOVE,0xa4) = 0;
                W(MOVE,0xa8) = 0;
            }
        }
    }
    return 1;
#undef pathKind
#undef countOut
#undef path
#undef along
#undef speed
#undef dot
#undef SIGN
#undef GETPOS
#undef SET_GEAR
#undef GEAR
#undef MOVE
#undef V
#undef S
#undef W
#undef PTR
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EA4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1668; bal callers +0x1F84, +0x218C. */
int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_VEH.BNR +0x1EE8 (no SYPHON.MAP symbol). Same body as OBJ_HELI_16AC; bal callers +0x2068, +0x20E8. */
void OBJ_VEH_1EE8(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

void OBJ_VEH_1F2C(uint8_t *gobj, int32_t modeArg, uint8_t moveArg)
{
    extern int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force);
    extern void OBJ_VEH_1EE8(int32_t index, int32_t *position,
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
    count = OBJ_VEH_1EA4(gobj, state.mode);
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
                OBJ_VEH_1EE8(particleId, position, value, callMode, callMove);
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
        OBJ_VEH_1EE8(*(int16_t *)(gobj + 2), fallbackWorld, value, mode, state.move);
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x2120 (no SYPHON.MAP symbol). Same body as OBJ_HELI_18E4 (calls +0x1F2C); bal caller +0x2224. */
uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_VEH_1F2C(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_VEH_1F2C(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_VEH.BNR +0x2160 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1924 (via +0x1EA4); bal caller +0x228C. */
uint8_t OBJ_VEH_2160(uint8_t *gobj, int32_t mode)
{
    extern int32_t OBJ_VEH_1EA4(uint8_t *gobj, int32_t force);
    extern void ParticleFireHide(int16_t index);
    if (gobj[0] & 0x10) {
        int32_t count;
        int32_t i;
        gobj[0] &= ~0x10;
        count = OBJ_VEH_1EA4(gobj, mode);
        if (count != 0) {
            for (i = 1; i <= count; i++)
                ParticleFireHide((*(uint16_t *)(gobj + 2) & 0xFFF) | ((i & 0xF) << 12));
        } else
            ParticleFireHide(*(int16_t *)(gobj + 2));
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_VEH.BNR +0x2214 (no SYPHON.MAP symbol). Same body as OBJ_HELI_19D8 (via +0x2120); bal callers +0x236C, +0x28C8. */
void OBJ_VEH_2214(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2120(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_VEH_2120(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x227C (no SYPHON.MAP symbol). Same body as OBJ_HELI_1A40 (via +0x2160); bal callers +0x23EC, +0x289C. */
void OBJ_VEH_227C(uint8_t *gobj)
{
    extern uint8_t OBJ_VEH_2160(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_VEH_2160(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_VEH.BNR +0x22E4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1AA8 (via +0x2214, +0x2414); bal callers +0x2A8, +0x28D8. */
void OBJ_VEH_22E4(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void OBJ_VEH_2214(uint8_t *gobj);
    extern void OBJ_VEH_2414(uint8_t *gobj);
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
        if (index != -1) {
            uint8_t *fire = (uint8_t *)(uintptr_t)gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 0x18) + 8) = 1;
            fire[0x27] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else
            OBJ_VEH_2214(gobj);
    } else
        OBJ_VEH_2414(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2394 (no SYPHON.MAP symbol). Fire sound / particle stop by flags (calls +0x227C, +0x24C4); bal caller +0x3E0. */
void OBJ_VEH_2394(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void OBJ_VEH_227C(uint8_t *gobj);
    extern void OBJ_VEH_24C4(uint8_t *gobj);
    if (!(flags & 8)) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48) != -1)
            ObjectSmallFireSndStop(gobj);
        else
            OBJ_VEH_227C(gobj);
    } else
        OBJ_VEH_24C4(gobj);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2414 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1B58; bal callers +0x25C, +0x9B0, +0x237C. */
void OBJ_VEH_2414(uint8_t *gobj)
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

/* AUTHORED name: OBJ_VEH.BNR +0x24C4 (no SYPHON.MAP symbol). Vehicle helper */
void OBJ_VEH_24C4(uint8_t *gobj)
{
    extern void sf_func_80070F80(int32_t id);
    int16_t id = *(int16_t *)(gobj + 2);
    if (*(int16_t *)(gameObjectsInfo + id * 76 + 0x48) != -1)
        sf_func_80070F80(id & 0xFFF);
}

/* AUTHORED name: OBJ_VEH.BNR +0x2520 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1C08; bal caller +0x49C. */
void OBJ_VEH_2520(uint8_t *attacker, uint8_t *gobj)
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

/* AUTHORED name: OBJ_VEH.BNR +0x25A0 (no SYPHON.MAP symbol). Same body as OBJ_HELI_1C88; bal callers +0x270C, +0x2730. */
void OBJ_VEH_25A0(uint8_t *gobj, int32_t *point, uint32_t range)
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

/* AUTHORED name: OBJ_VEH.BNR +0x2668 (no SYPHON.MAP symbol); bal caller +0x27FC. */
void OBJ_VEH_2668(uint8_t *gobj, uint32_t range, int32_t extra)
{
    extern void particleFireMoveForObject(int16_t index, int32_t *position)
        __asm__("ParticleFireMove");
    extern void ParticleFireFade(int16_t index);
    extern void OBJ_VEH_1F2C(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_VEH_25A0(uint8_t *player, int32_t *point, uint32_t range);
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
        OBJ_VEH_1F2C(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        OBJ_VEH_25A0(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            OBJ_VEH_25A0(D_8012AAD0, position, savedRange);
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

/* AUTHORED name: OBJ_VEH.BNR +0x27D8 (no SYPHON.MAP symbol). Twin of OBJ_HELI_1EC0 (callees +0x2668/+0x227C/+0x2214/+0x22E4); bal caller +0x1D8. */
void OBJ_VEH_27D8(uint8_t *gobj, int32_t flags, uint8_t *done, uint32_t range, int32_t extra)
{
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void OBJ_VEH_2668(uint8_t *gobj, uint32_t range, int32_t extra);
    extern void OBJ_VEH_2214(uint8_t *gobj);
    extern void OBJ_VEH_227C(uint8_t *gobj);
    extern void OBJ_VEH_22E4(uint8_t *gobj, int32_t flags);
    OBJ_VEH_2668(gobj, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        if (gobj[0x26] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
            if (fire != -1) {
                uint8_t *flame = (uint8_t *)(uintptr_t)gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (gobj[0x26] == 0x11) {
            OBJ_VEH_227C(gobj);
        }
        if (gobj[0] & 0x40) {
            if (gobj[0x26] != 7)
                OBJ_VEH_2214(gobj);
            else
                OBJ_VEH_22E4(gobj, flags);
        }
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        *done = 1;
    }
}
