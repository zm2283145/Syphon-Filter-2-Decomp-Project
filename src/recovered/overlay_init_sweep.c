#include "sf/recovered.h"

/* Bulk-sweep near misses refined into exact INIT.OVL C. */

/* SYPHON.MAP CollisionGobjInit (INIT offset 0xAA04; LevelGetHMDModel anchors
 * the overlay map delta). Allocates the 0x1A8-byte collision block for a
 * gobj, clears its state and enters the requested collision mode. */
int32_t CollisionGobjInit(uint8_t *gobj, uint8_t *mode)
{
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t flags, int32_t a,
                                       int32_t b, int32_t c, int32_t d);
    extern void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, int32_t info);
    uint8_t *info;
    uint8_t *collision;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, -0x7FFF, -1, -1, -1, -1);
    info = *(uint8_t **)(gobj + 0xC);
    collision = (uint8_t *)EGSMemMalloc(0x1A8);
    *(uint8_t **)(info + 0x160) = collision;
    if (collision == 0) {
        return 0;
    }
    *(int32_t *)(collision + 0x118) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x8) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0xC) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x10) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 4;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11C) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11D) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11E) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x120) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x124) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x128) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x130) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x134) = 0;
    CollisionGobjSetFaceDepthInfo(gobj, 0);
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) &= ~1;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 2;
    CollisionGobjSetMode((const SfCollisionGobj *)gobj, mode);
    return 1;
}

/* SYPHON.MAP CameraInit (INIT offset 0xEC98, directly after the credited
 * SYSCameraInit). Creates a camera, chooses mode 0xB for split-screen,
 * level 0xE or ARENA levels, assigns the next camera id and sets its yaw. */
uint8_t *CameraInit(const SfOffset4 *defaults, int32_t angle, int32_t fov, uint8_t *fourth, uint8_t fifth, uint32_t seventh)
{
    extern void EGSDisplayProjectionAngleToDistance(int32_t angle, uint16_t *out);
    extern void EGSFrameSetRotationYXZ(void *frame, int32_t x, int32_t y);
    extern int strncmp(const char *a, const char *b, int n);
    extern uint16_t CameraGlobal0;
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern char cameraArenaLevel_80158D64[];
    uint16_t distance;
    struct { void *frame; uint16_t pad4; uint16_t flags; uint8_t pad8[0xC]; int32_t id; } *camera;
    uint32_t mode;

    EGSDisplayProjectionAngleToDistance(fov, &distance);
    mode = 2;
    if (gCameraID < 2 || gSysInfo == 0xE ||
        strncmp(gLevelNames[gSysInfo], cameraArenaLevel_80158D64, 5) == 0) {
        mode = 0xB;
    }
    EGSCameraCreate(0, defaults, distance, fourth, fifth, mode, seventh, (SfAddress *)&camera);
    camera->id = (int16_t)CameraGlobal0++;
    camera->flags |= 8;
    EGSFrameSetRotationYXZ(camera->frame, 0, angle);
    return (uint8_t *)camera;
}

/* INIT.OVL 0xA790, referenced from the MAIN pointer table at 0x8010C644.
 * End-of-level save handling: re-arm the players for a fresh or multiplayer
 * game, otherwise continue or restore the saved player, then post message 0xF. */
void InitFunction_0A790(void)
{
    extern int32_t mSaveEOLLock;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t SaveIsPlayerVirginal(void);
    extern void func_80040CBC(uint8_t *gobj);
    extern void func_800AD9F4(void);
    extern void SaveReturnToSOL(void);
    extern void SavePlayerRestore(void);
    extern void func_8015DCE8(void);

    if ((SaveIsPlayerVirginal() & 0xFF) || gMultiPlayerFlag != 0) {
        func_80040CBC(gPlayerInfo);
        if (gMultiPlayerFlag != 0) {
            func_80040CBC(sf_gPlayer2Info);
        }
    } else if (gContinueLevel[0] != 0) {
        func_800AD9F4();
    } else {
        SaveReturnToSOL();
        SavePlayerRestore();
    }
    mSaveEOLLock = 0;
    func_8015DCE8();
    SysPostMessage(0xF, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

/* INIT.OVL 0x8140: attaches a flashlight gobj to its holder, copying the
 * holder frame into both objects and refreshing the flashlight frame. */
void InitFunction_08140(uint8_t *gobj)
{
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress src);
    int16_t index;
    int32_t link;
    int32_t parent;
    uint8_t *other;
    uint8_t *owner;
    uint32_t *light;

    index = *(int16_t *)(gobj + 2);
    link = *(int32_t *)(gameObjectsInfo + index * 0x4C + 0x30);
    if (link == -1) {
        return;
    }
    other = (uint8_t *)gGobjArray[link];
    if (other[0x26] != 0xE) {
        return;
    }
    
    *(int16_t *)(gameObjectsInfo + link * 0x4C + 0x48) = index;
    parent = *(int32_t *)(gameObjectsInfo + link * 0x4C + 0x30);
    if (parent != -1) {
        owner = (uint8_t *)gGobjArray[parent];
        if (owner[0x26] != 7) {
            return;
        }
        *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x48) = *(uint16_t *)(owner + 2);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(other, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(gobj, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
        if (owner[1] & 0x80) {
            return;
        }
    } else {
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(other + 8) + 0xC), 0);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(gobj + 8) + 0xC), *(SfAddress *)(*(uint8_t **)(other + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
    }
    light[1] |= 2;
}

/* INIT.OVL 0x8D70, between ROTATINGObjInit and SNEAKFAILObjInit: object
 * initializer that places the gobj on its path and, for kind 0x41, allocates
 * and configures a flashlight. */
void InitFunction_08D70(uint8_t *gobj, int32_t kind)
{
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void PathSetupEX(uint8_t *gobj, int32_t mode);
    extern void PathGetPoint(uint8_t *gobj, int32_t index, int32_t *point);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void TargetInitGobj(uint8_t *gobj, void *target, int mode);
    uint32_t *light;
    int32_t *point;

    InitCallee_8015BB50(*(int16_t *)(gobj + 2), 0);
    *(int32_t *)(*(uint8_t **)(gobj + 8) + 0x18) = 0;
    *(*(uint8_t **)(gobj + 8) + 9) = 0x1C;
    gobj[0] = (gobj[0] | 2) & 0x3F;
    PathSetupEX(gobj, 1);
    if (*(int32_t **)(gobj + 0xC) != 0) {
        PathGetPoint(gobj, 0, *(int32_t **)(gobj + 0xC));
        point = *(int32_t **)(gobj + 0xC);
        point[1] = -point[1];
    }
    GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(gobj + 8) + 0xC), 0);
    if (kind != 0x72) {
        if (kind == 0x41) {
            gobj[0x26] = 0xB;
            light = (uint32_t *)EGSMemMalloc(0x50);
            *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) = light;
            EGSDisplayFlashlightInit(light);
            EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
            EGSDisplayFlashlightParams(light, 0x96, 0xC, 6);
            light[1] |= 2;
        } else {
            gobj[0x26] = 0;
            gobj[0x24] |= 0x80;
        }
        gobj[1] = (gobj[1] & 0x80) | 0xC;
    } else {
        gobj[0x26] = 0x12;
        gobj[1] = 0x1A;
        gobj[0] = (gobj[0] & 0x5F) | 0x10;
        gobj[0x24] |= 0x80;
        gobj[0x27] |= 0x30;
    }
    TargetInitGobj(gobj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(gobj + 0x10) = 0;
}

/* INIT offset 0x7F8C (no map name). Clears the object's type and state
 * words, sets its health word to 0x7FFF and negates five of its
 * gameObjectsInfo fields. */
void InitFunction_07F8C(uint8_t *gobj)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    int16_t index;

    index = *(int16_t *)(gobj + 2);
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + index * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(index, 0);
        *(*(uint8_t **)(gobj + 8) + 8) |= 8;
    }
    gobj[0x26] = 0;
    *(int32_t *)(gobj + 0x10) = 0;
    gobj[0] &= 0xED;
    *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12);
    *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C) = -*(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C);
}

/* INIT offset 0x74F0 (no map name). Initialises a target object; the type
 * code selects its object kind, bounding-volume setup and path setup. */
void InitFunction_074F0(uint8_t *arg0, int32_t arg1) {
    #define M2C_FIELD(e, t, o) (*(t)((uint8_t *)(e) + (o)))
    extern uint8_t InitGlobal_8012C7D8[];
    uint8_t var_v0;
    uint8_t var_v0_2;

    InitCallee_8015BB50(*(int16_t *)(arg0 + 2), 0);
    M2C_FIELD(arg0, uint8_t *, 0x26) = (arg1 == 0x61) ? 3 : ((arg1 == 0x29) ? 0xF : 0xE);
    M2C_FIELD(arg0, int32_t *, 0x10) = 0;
    M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0x35);
    M2C_FIELD(arg0, uint8_t *, 1) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 1) & 0x7F);
    if (((uint32_t) (arg1 - 0x26) >= 2U) && (arg1 != 0x28)) {
        if (arg1 != 0x24) {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0xFE);
            if (((uint32_t) (arg1 - 0x2B) < 2U) || (arg1 == 0x25)) {
                InitBxv(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10), int16_t *, 0x3A) = 0x180;
                if (arg1 != 0x2B) {
                    PathSetupEX_NoMoveInfo(arg0, 0);
                }
            } else if (arg1 == 0x29) {
                InitBxv(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10));
                M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x10), int16_t *, 0x3A) = 0x180;
            } else if (arg1 == 0x61) {
                M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x40;
                M2C_FIELD(arg0, uint8_t *, 1) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 1) | 0x80);
            }
        } else {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x17;
        }
    } else {
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x15;
        M2C_FIELD(arg0, uint8_t *, 0x24) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0x24) | 0x20);
    }
    if ((M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), uint8_t *, 0xA) & 8) || (M2C_FIELD(arg0, uint8_t *, 0x26) == 0xF)) {
        var_v0_2 = M2C_FIELD(arg0, uint8_t *, 0x24) | 0x80;
    } else {
        var_v0_2 = M2C_FIELD(arg0, uint8_t *, 0x24) & 0x7F;
    }
    M2C_FIELD(arg0, uint8_t *, 0x24) = var_v0_2;
    TargetInitGobj((int32_t) arg0, (int32_t) InitGlobal_8012C7D8, 0);
    if (arg1 == 0x61) {
        if (!(M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), uint8_t *, 0xA) & 8)) {
            M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 1);
            M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 0x18), int16_t *, 8) = -1;
        }
    }
    ObjectMakeMinimumBox(arg0, 32, 16, 32);
#undef M2C_FIELD
}

/* INIT offset 0x837C (no map name). Initialises a target object with
 * movement, physics and collision blocks and attaches a flashlight frame;
 * type 0x40 takes a separate flag path. */
void InitFunction_0837C(uint8_t *arg0, int32_t arg1) {
    #define M2C_FIELD(e, t, o) (*(t)((uint8_t *)(e) + (o)))
    extern uint8_t InitGlobal_8012C7D8[];
    int32_t temp_v0;
    uint8_t *temp_v1;

    InitCallee_8015BB50(M2C_FIELD(arg0, int16_t *, 2), 0);
    M2C_FIELD(arg0, int8_t *, 0x26) = 0xB;
    TargetInitGobj((int32_t) arg0, (int32_t) InitGlobal_8012C7D8, 0);
    M2C_FIELD(arg0, int32_t *, 0x10) = 0;
    if (arg1 != 0x40) {
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0x18) = 0;
        M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int8_t *, 9) = 0x17;
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) & 0xDF);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((int32_t) (M2C_FIELD(arg0, uint8_t **, 8) + 0xC), 0);
    } else {
        temp_v1 = M2C_FIELD(arg0, uint8_t **, 8);
        M2C_FIELD(temp_v1, uint8_t *, 8) = (uint8_t) (M2C_FIELD(temp_v1, uint8_t *, 8) | 8);
        M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) (M2C_FIELD(arg0, uint8_t *, 0) | 0x20);
        M2C_FIELD(arg0, int32_t *, 4) = (int32_t) ((M2C_FIELD(arg0, int32_t *, 4) & ~0xFF) | 0x12);
    }
    M2C_FIELD(arg0, int8_t *, 1) = 0;
    M2C_FIELD(arg0, uint8_t *, 0) = (uint8_t) ((M2C_FIELD(arg0, uint8_t *, 0) | 3) & 0xB7);
    MovementGobjInit((int32_t) arg0, 0, 0, 0, 0);
    PhysicsGobjBasicInit((int32_t) arg0, 0x800, 1);
    CollisionGobjBasicInit((int32_t) arg0, M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 0xC), int32_t *, 4), 0x666, 0x1000, 0x800, 0);
    temp_v0 = EGSMemMalloc(0x50);
    M2C_FIELD(((M2C_FIELD(arg0, int16_t *, 2) * 0x4C) + gameObjectsInfo), int32_t *, 0x24) = temp_v0;
    InitFunction_0832C(arg0, temp_v0, 0xFF);
    EGSDisplayFlashlightFrame(temp_v0, M2C_FIELD(M2C_FIELD(arg0, uint8_t **, 8), int32_t *, 0xC), 0);
    if (arg1 != 0x40) {
        M2C_FIELD(temp_v0, int32_t *, 4) = (int32_t) (M2C_FIELD(temp_v0, int32_t *, 4) | 2);
    }
#undef M2C_FIELD
}

/* INIT.OVL 0x66A4, after iObjectBeamAttachFlashlightVehicle, as iFinishBeamInit
 * follows it in the January 17 prototype map. Links a beam to its flashlight
 * vehicle and copies the vehicle frame onto the beam and its partner. */
void iFinishBeamInit(uint8_t *arg0) {
    struct BeamGobjHdr_ { uint8_t b0; uint8_t b1; int16_t id; };
#define INFO(i) (gameObjectsInfo + (i) * 0x4C)
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void iObjectBeamAttachFlashlightVehicle(uint8_t *, uint8_t *);
    extern int32_t ObjectMatchTwoToRefID(int32_t, int32_t, int32_t *, int32_t *, int32_t);
    extern uint8_t *ObjectMatchToRefID(int32_t, int32_t);
    uint8_t *s0;
    uint8_t *s2;
    uint8_t *s1p;
    uint8_t *m;
    int32_t idx;
    int32_t s1;
    int16_t id;
    uint8_t s4;
    int32_t sp18;
    int32_t sp1C;

    id = *(int16_t *)(arg0 + 2);
    idx = *(int32_t *)(INFO(id) + 0x30);
    if (idx != -1) {
        s0 = (uint8_t *)gGobjArray[idx];
        *(int16_t *)(INFO(idx) + 0x48) = id;
        if (s0[0x26] == 14) {
            if (*(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) != -1) {
                return;
            }
            s1 = *(int32_t *)(INFO(*(int16_t *)(s0 + 2)) + 0x30);
            if (s1 == -1) {
                return;
            }
            s2 = (uint8_t *)gGobjArray[s1];
            s4 = s2[0x26];
            if (s4 != 7) {
                return;
            }
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
            if (s2[1] & 0x80) {
                iObjectBeamAttachFlashlightVehicle(arg0, s2);
                {
                int32_t val = **(int32_t **)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                *(int32_t *)(INFO(*(int16_t *)(s2 + 2)) + 0x30) = val;
                }
            }
            sp18 = *(int16_t *)(s0 + 2);
            if (ObjectMatchTwoToRefID(s1, *(uint8_t *)(INFO(((struct BeamGobjHdr_ *)s0)->id) + 0x2A), &sp18, &sp1C, 0) & 0xFF) {
                s1p = (uint8_t *)gGobjArray[sp1C];
                m = ObjectMatchToRefID(*(int16_t *)(s1p + 2), 9);
                if (*(int16_t *)(m + 2) != *(int16_t *)(s1p + 2)) {
                    *(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) = *(int16_t *)(m + 2);
                    *(int16_t *)(INFO(*(int16_t *)(m + 2)) + 0x48) = *(int16_t *)(arg0 + 2);
                    *(int16_t *)(INFO(*(int16_t *)(s1p + 2)) + 0x48) = *(int16_t *)(m + 2);
                    if (s2[0x26] == s4) {
                        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(m + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
                        if (s2[1] & 0x80) {
                            {
                            int32_t val = *(int32_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                            *(int32_t *)(INFO(*(int16_t *)(m + 2)) + 0x24) = val;
                            }
                            m[0] |= 2;
                        }
                    }
                }
            }
        } else if (s0[0x26] == 11) {
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s0 + 8) + 0xC)));
        }
    }
#undef INFO
}
