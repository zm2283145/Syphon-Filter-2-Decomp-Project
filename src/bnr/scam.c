#include "sf/recovered.h"

/* OBJ_SCAM.BNR module entry, named by offset. Update the camera aim, test
 * the target and process use, destruction and saved-state messages. */
void OBJ_SCAM_0000(uint8_t *msg)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { unsigned pad:16, phase:2, active:1, skip:1, visible:1, radar:1; } CameraFlags;
    extern uint8_t OBJ_SCAM_D_0D58;
    extern uint8_t OBJ_SCAM_D_0D60;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern int16_t gSneakFailObjID;
    extern uint8_t gPathData_80114010[];
    extern void ObjectRadarAdd(int32_t);
    extern void ObjectRadarRemove(int32_t);
    extern int32_t TargetViewConeCheck(int32_t, int32_t *, int32_t *, int32_t, int32_t, int32_t *);
    extern int32_t PathHandleEx(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern int32_t EGSFrameLookAtPoint(int32_t, int32_t, int32_t *, int32_t);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void UseActionStringMsg(int32_t, int32_t, int32_t, int32_t);
    extern void ObjectIDGetPosition(int16_t, int32_t *);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void ObjectBeaconUpdate(uint8_t *, uint8_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    extern void OBJ_SCAM_0CC8(uint8_t *, uint8_t *);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void InitFunction_08D70(uint8_t *, int32_t);
#define PTR(p, n) (*(uint8_t **)((p)+(n)))
#define W(p, n) (*(int32_t *)((p)+(n)))
#define H(p, n) (*(int16_t *)((p)+(n)))
#define AT(id) ((uint8_t *)(uintptr_t)gGobjArray[(id)])
#define ID H(obj, 2)
#define INFO ((uint8_t *)((uint32_t)ID * 76 + (uintptr_t)gameObjectsInfo))
#define FLAGS W(INFO, 0x30)
#define STATE (*(CameraFlags *)(INFO+0x30))
#define FRAME PTR(PTR(obj, 8), 12)
#define MOVE PTR(obj, 12)
#define HEALTH H(PTR(obj, 24), 8)
#define UNLOCKED(user) (obj[1] && ({                                \
        int32_t bit = obj[1];                                       \
        int32_t has;                                                \
        {                                                           \
            uint32_t *bits = (uint32_t *)(PTR((user), 32) + 60);     \
            if ((uint32_t)bits & 3) {                               \
                bit += ((uint32_t)bits & 3) * 8;                    \
                bits = (uint32_t *)((uint32_t)bits & ~3);           \
            }                                                       \
            {                                                       \
                int32_t index = bit >> 5;                           \
                int32_t shift = bit & 31;                           \
                uint32_t one = 1;                                   \
                has = bits[index] & (one << shift);                 \
            }                                                       \
        }                                                           \
        has;                                                        \
    }))

    Vec position;
    uint8_t *obj = AT(W(msg, 8));
    int32_t kind = INFO[0x2a];
    uint32_t type = *(uint16_t *)msg;
    if (type == 9) {
        Vec target, origin, forward, saved, look;
        uint8_t reached;
        uint8_t *user, *frame, *move, *source;
        position.x = W(INFO, 24);
        position.y = -W(INFO, 28);
        position.z = W(INFO, 32);
        EGSFrameSetPosition((SfFrame *)FRAME, 0, (uint32_t *)&position);
        if (!MOVE || (obj[0] & 32) || HEALTH <= 0)
            return;
        user = AT(W(msg, 4));
        source = PTR(PTR(user, 8), 12);
        target.x = W(source, 20);
        target.y = W(source, 24);
        target.z = W(source, 28);
        target.y = -target.y;
        source = FRAME;
        origin.x = W(source, 20);
        origin.y = W(source, 24);
        origin.z = W(source, 28);
        origin.y = -origin.y;
        /* Retail samples the forward vector twice before testing the tick. */
        {
            uint8_t *f = FRAME;
            forward.x = H(f, 4);
            forward.y = H(f, 10);
            forward.z = H(f, 16);
            forward.y = -forward.y;
        }
        {
            uint8_t *f = FRAME;
            int32_t z;
            uint32_t now;
            forward.x = H(f, 4);
            forward.y = H(f, 10);
            z = H(f, 16);
            forward.y = -forward.y;
            now = gExeTick;
            forward.z = z;
            if ((now & 7) == (ID & 7)) {
                int32_t dx = origin.x - target.x;
                int32_t dz = origin.z - target.z;
                int32_t distance = dx * dx + dz * dz;
                if (!(FLAGS & 0x200000) && distance < 0xe1000) {
                    FLAGS |= 0x200000;
                    ObjectRadarAdd(ID);
                }
                if (distance < 0x90000) {
                    int32_t visible;
                    target.y = origin.y;
                    visible = TargetViewConeCheck(ID, &origin.x, &forward.x, 0xa00, 0x555, &target.x);
                    STATE.active = 1;
                    STATE.visible = visible;
                    if (visible && distance < 0x40000 && gSneakFailObjID != -1) {
                        SysPostMessage(18, 2, ID, gSneakFailObjID, 0, 0, 0, 0);
                        if (!OBJ_SCAM_D_0D60) {
                            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID|0x190200, 0, 0, 0);
                            OBJ_SCAM_D_0D60 = 1;
                        }
                    }
                } else {
                    FLAGS &= ~0x40000;
                    FLAGS &= ~0x100000;
                }
            }
        }
        /* Move the look-at point along the path and restore the camera position. */
        frame = FRAME;
        move = MOVE;
        saved.x = W(frame, 20);
        saved.y = W(frame, 24);
        saved.z = W(frame, 28);
        W(frame, 20) = W(move, 0);
        W(frame, 24) = W(move, 4);
        W(frame, 28) = W(move, 8);
        PathHandleEx(obj, (int32_t)gPathData_80114010, 1, H(INFO, 0x4a), -1, -1, &reached);
        W(frame, 20) += W(MOVE, 0x144);
        W(frame, 24) += W(MOVE, 0x148);
        W(frame, 28) += W(MOVE, 0x14c);
        W(MOVE, 0x144) = 0;
        W(MOVE, 0x148) = 0;
        W(MOVE, 0x14c) = 0;
        W(MOVE, 0) = W(frame, 20);
        W(MOVE, 4) = W(frame, 24);
        W(MOVE, 8) = W(frame, 28);
        W(frame, 20) = saved.x;
        W(frame, 24) = saved.y;
        W(frame, 28) = saved.z;
        look.x = W(move, 0);
        look.y = W(move, 4);
        look.z = W(move, 8);
        look.y = -look.y;
        EGSFrameLookAtPoint((int32_t)frame, 0, &look.x, 0);
        SysPostMessage(9, 4, H(user, 2), ID, 0, 0, 0, 0);
    } else if (type == 5) {
        CobjAddBulletCollisionBoxGobj((SfAddress)obj, 1, 0, 0);
        {
            /* Preserve PSY-Q scheduling while assigning the next two-bit phase. */
            uint32_t mask = 0xfffc0000u;
            register int32_t id __asm__("$3") = ID;
            uint8_t *row;
            register uint32_t phase __asm__("$3");
            register uint32_t next __asm__("$6");
            register uint32_t flags __asm__("$7");
            register int32_t recipient __asm__("$7");
            register uint8_t *player __asm__("$2");
            __asm__("" : "=r"(mask), "=r"(id) : "0"(mask), "1"(id) : "$4", "$5", "$6", "$7");
            mask |= 0xffff;
            {
                uint32_t offset = (uint32_t)id * 19;
                register uint8_t *base __asm__("$3") = gameObjectsInfo;
                __asm__("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
                row = (uint8_t *)((offset << 2) + (uintptr_t)base);
            }
            __asm__("" : "=r"(row) : "0"(row));
            phase = OBJ_SCAM_D_0D58;
            flags = W(row, 0x30);
            next = phase + 1;
            flags &= mask;
            __asm__("" : "=r"(flags), "=r"(phase) : "0"(flags), "1"(phase));
            flags |= (phase & 3) << 16;
            W(row, 0x30) = flags;
            player = gPlayerInfo;
            recipient = ID;
            __asm__("" : "=r"(recipient), "=r"(player) : "0"(recipient), "1"(player), "r"(next) : "$4", "$5");
            OBJ_SCAM_D_0D58 = next;
            SysPostMessage(9, 4, H(player, 2), recipient, 0, 0, 0, 0);
        }
    } else if (type == 4) {
        CobjRemoveBulletCollisionBoxGobj(obj);
        if ((FLAGS & 0x200000) && HEALTH > 0) {
            FLAGS &= ~0x200000;
            ObjectRadarRemove(ID);
        }
    } else if (type == 16) {
        if (!(obj[0] & 4) && HEALTH > 0) {
            obj[0] |= 4;
            if (!(obj[0] & 32)) {
                if (!(obj[0] & 16) || UNLOCKED(AT(W(msg, 12)))) {
                    SysPostMessage(46, 4, ID, W(msg, 12), 0, 0, 0, 0);
                    UseAddUseString(W(msg, 12), obj, 34);
                } else {
                    UseLockedStringMsg(W(msg, 12), ID, kind);
                }
            }
        }
    } else if (type == 17) {
        if (obj[0] & 4) {
            obj[0] &= ~4;
            if (!(obj[0] & 32) && (!(obj[0] & 16) || UNLOCKED(AT(W(msg, 12))))) {
                UseRemoveUseString(W(msg, 12), ID);
                SysPostMessage(23, 4, ID, W(msg, 12), 0, 0, 0, 0);
            }
        }
    } else if (type == 46) {
        uint8_t *user = AT(W(msg, 4));
        if (!(obj[0] & 32) && (!(obj[0] & 16) || UNLOCKED(user)) && HEALTH > 0) {
            obj[0] |= 32;
            UseActionStringMsg(W(msg, 4), kind, 34, H(INFO, 0x4a));
            ObjectIDGetPosition(ID, &position.x);
            SysPlaySong(1, 20, 0, &position.x);
            ObjectBeaconUpdate(obj, 0);
            if (PTR(obj, 8)[10] & 8)
                EGSAnimShowDetailDef(PTR(obj, 8));
            EGSDisplayRemoveDamage((int32_t)obj);
            if (FLAGS & 0x200000) {
                FLAGS &= ~0x200000;
                ObjectRadarRemove(ID);
            }
            UseObject(W(msg, 4), obj);
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID|0xa0000, 0, 0, 0);
            LevelCheckObjectives(obj, kind, 0);
        }
    } else if (type == 12) {
        if (HEALTH <= 0 && !(obj[0] & 128)) {
            obj[0] |= 128;
            ObjectBeaconUpdate(obj, 0);
            OBJ_SCAM_0CC8(gPlayerInfo, obj);
            if (gMultiPlayerFlag)
                OBJ_SCAM_0CC8(gPlayer2Info, obj);
            if (FLAGS & 0x200000) {
                FLAGS &= ~0x200000;
                ObjectRadarRemove(ID);
            }
            ObjectElectronicDestruction(obj, W(msg, 4));
            if (!(obj[0] & 32) && gSneakFailObjID != -1)
                SysPostMessage(12, 2, ID, gSneakFailObjID, 0, 0, 0, 0);
        }
    } else if (type == 39) {
        *(uint16_t *)PTR(msg, 16) = obj[0];
    } else if (type == 40) {
        obj[0] = *(uint16_t *)PTR(msg, 16);
        if (HEALTH <= 0 || (obj[0] & 32))
            ObjectBeaconUpdate(obj, 0);
    } else if (type == 2) {
        InitFunction_08D70(obj, 114);
        OBJ_SCAM_D_0D60 = 0;
    }
#undef UNLOCKED
#undef HEALTH
#undef MOVE
#undef FRAME
#undef STATE
#undef FLAGS
#undef INFO
#undef ID
#undef AT
#undef H
#undef W
#undef PTR
}

/* OBJ_SCAM.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_scam_* section symbols. */

/* AUTHORED name: OBJ_SCAM.BNR +0x0CC8 (no SYPHON.MAP symbol). Posts message 17 when the use string is already listed; bal callers +0xB58, +0xB7C. */
void OBJ_SCAM_0CC8(uint8_t *user, uint8_t *used)
{
    extern uint8_t UseStringAlreadyInList(int32_t a, int32_t b);
    if (UseStringAlreadyInList(*(int16_t *)(user + 2), *(int16_t *)(used + 2)))
        SysPostMessage(17, 5, *(int16_t *)(user + 2), *(int16_t *)(used + 2),
                       *(int16_t *)(user + 2), 0, 0, 0);
}
