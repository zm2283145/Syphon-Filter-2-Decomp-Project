#include "sf/recovered.h"

/* SF2 mission overlay routines (agent ovl-b), round 7. Function, callee and
 * global names are January 2000 prototype SYPHON.MAP names (module order and
 * sizes agree with the retail overlays). mTrainShakeParams_28,
 * mTrainShake_1BC0, mTrainVector_1BB0, gTrainVector_801332FC,
 * gLevelFlag_8011F7E8, gLevelFlag_8011F6D8, iSlums2Empty_220,
 * iSlums2DoorObjDispatch_228 (a variant of the SLUMS DOORSLUMSObjDispatch),
 * gActor_8012AAD0, gPathData_80114010, iHwaySetup_384, iHwaySetAlarm_560,
 * iHwayInterruptA_15EC, iHwayInterruptB_15C0, gHwayTexture_8011468C
 * and the mHway* statics have no map counterpart and are
 * AUTHORED names. PathHandleEx is inferred from prototype map order. Struct
 * field use is an authored observation. */

void iSlums2Empty_220(void)
{
}

void iSlums2DoorObjDispatch_228(void *message)
{
    typedef struct {
        uint16_t type;
        uint8_t unknown_02[2];
        int32_t sender;
        int32_t target;
        int32_t *payload;
    } SF2Slums2Message;
    extern SF2PlayerInfoView gPlayerInfo;
    extern SF2MissionActor *gActor_8012AAD0;
    extern uint8_t gPathData_80114010[];
    extern void PathHandleEx(SF2MissionActor *actor, void *path, int32_t a2,
                             int32_t a3, int32_t a4, int32_t a5, uint8_t *hit);
    extern void CobjAddBulletCollisionBoxGobj(SF2MissionActor *actor, int32_t a1,
                                              int32_t a2, int32_t a3);
    extern void CobjRemoveBulletCollisionBoxGobj(SF2MissionActor *actor);
    extern void DamageGOBJDestroy(SF2MissionActor *actor, SF2MissionActor *target,
                                  int32_t type);
    extern void LevelCreateGOBJ(int16_t id, int32_t mode);
    extern void PathSetupEX(SF2MissionActor *actor, int32_t mode);
    SF2Slums2Message *msg = message;
    SF2MissionActor *self = (SF2MissionActor *)gGobjArray[msg->target];
    uint32_t type = msg->type;
    if (type == 9) {
        if (self->state && (self->flags & 8)) {
            uint8_t hit = 0;
            PathHandleEx(self, gPathData_80114010, 1, 0, -1, -1, &hit);
            if (hit) {
                self->flags &= ~8;
                ((uint8_t *)self)[36] &= ~0x40;
                self->flags_27 |= 2;
            }
        }
    } else if (type == 5) {
        self->flags |= 0x40;
        CobjAddBulletCollisionBoxGobj(self, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)self, 1, 0, 0, 1);
    } else if (type == 4) {
        self->flags &= ~0x40;
        CobjRemoveBulletCollisionBoxGobj(self);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)self);
    } else if (type == 24) {
        SF2MissionActor *other = (SF2MissionActor *)gGobjArray[msg->sender];
        if (other->health->current > 0)
            DamageGOBJDestroy(other, self, 142);
        if (self->flags & 0x40) {
            if (other == *(SF2MissionActor **)&gPlayerInfo || other == gActor_8012AAD0)
                CobjRemoveBulletCollisionBoxGobj(self);
        }
    } else if (type == 18 || type == 16) {
        if (!(self->flags & 0x20)) {
            self->flags |= 0x28;
            ((uint8_t *)self)[36] |= 0x40;
        }
    } else if (type == 39) {
        *msg->payload = self->flags;
    } else if (type == 40) {
        int32_t value = *msg->payload;
        self->flags = value;
        if (value & 0x20)
            self->flags_27 |= 2;
    } else if (type == 2) {
        self->kind = 0;
        LevelCreateGOBJ(self->id, 0);
        self->node->unknown_00[9] = 64;
        self->flags &= 0x97;
        PathSetupEX(self, 1);
        if (self->state)
            self->unknown_01 |= 0x80;
        else
            self->unknown_01 &= 0x7F;
    }
}

void iDiscoFallStart(SF2MissionActor *actor)
{
    extern SF2PlayerInfoView gPlayerInfo;
    extern void MovementAddGobj(SF2MissionActor *actor);
    extern int32_t PathGetNumPoints(SF2MissionActor *actor);
    extern void PathGetPoint(SF2MissionActor *actor, int32_t index,
                             SfVector3Words12 *point);
    extern void ObjectRemoveAndIgnoreBulletHoles(SF2MissionActor *actor);
    extern void EGSAnimShowDetailDef(SF2MissionNode *node);
    SfVector3Words12 point;
    actor->flags |= 8;
    MovementAddGobj(actor);
    PathGetPoint(actor, PathGetNumPoints(actor) - 1, &point);
    *(int16_t *)(actor->state + 262) = point.word[1];
    ((int32_t *)actor)[1] = EGSDisplayGetAnimSector(
        **(const uint8_t ***)((uint8_t *)&gPlayerInfo + 0xE0),
        (const uint8_t *)actor->node);
    ObjectRemoveAndIgnoreBulletHoles(actor);
    if (((uint8_t *)actor->node)[10] & 8)
        EGSAnimShowDetailDef(actor->node);
    ((uint8_t *)actor)[36] |= 0x40;
}
void iDiscoFallAction(SF2MissionActor *actor, uint8_t *done)
{
    typedef struct { int32_t word[4]; } SF2DiscoWords16;
    typedef struct { int32_t count; SfAddress *items; } SF2DiscoActivation;
    extern SF2DiscoActivation *objActivationList;
    extern void DamageGOBJ(int32_t source, int16_t attacker, int16_t target,
                           int16_t amount, int32_t type);
    extern void MovementRemoveGobj(SF2MissionActor *actor);
    SF2DiscoWords16 position;
    SfVector3Words12 other;
    int32_t distance;
    SF2DiscoActivation *list;
    int32_t i;
    uint8_t stopped = movementGobjIsStopMoving((uint8_t *)actor);
    position = *(SF2DiscoWords16 *)actor->state;
    list = &objActivationList[((int32_t *)actor)[1]];
    for (i = 0; i < list->count; i++) {
        SF2MissionActor *target = *(SF2MissionActor **)(list->items[i] + 52);
        if (target->health->current > 0) {
            SfMatrixTranslation32View *frame = target->node->frame;
            other.word[0] = frame->translation.word[0];
            other.word[1] = frame->translation.word[1];
            other.word[2] = frame->translation.word[2];
            other.word[1] = -other.word[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(position.word, other.word, &distance);
            if (distance < 96)
                DamageGOBJ(-1, actor->id, target->id, target->health->current, 18);
        }
    }
    if (stopped) {
        *done = 1;
        actor->flags &= ~8;
        MovementRemoveGobj(actor);
        ((uint8_t *)actor)[36] &= ~0x40;
        if (((uint8_t *)actor->node)[10] & 8)
            ((uint8_t *)actor)[36] |= 0x80;
        else
            actor->flags_27 |= 2;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)actor->id | 0x150000, 0, 0, 0);
    }
}
void iTrainFinishHelicopterDropSourceInit(SF2MissionActor *actor, int32_t kind)
{
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(
        SfMatrixTranslation32View **frame, SfMatrixTranslation32View *source);
    if (kind == 25 || kind == 46) {
        actor->health->current = 32767;
        ((uint8_t *)actor)[36] &= ~0x10;
    } else if (kind == 106) {
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(
            &((SF2MissionActor *)gGobjArray[((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[actor->id])[12]])->node->frame,
            actor->node->frame);
    }
}
void TrainInit(void)
{
    typedef struct { int32_t word[4]; } SF2TrainWords16;
    extern SF2TrainWords16 mTrainShakeParams_28;
    extern uint8_t mTrainShake_1BC0[];
    extern SfVector3Words12 mTrainVector_1BB0;
    extern SfVector3Words12 gTrainVector_801332FC;
    extern uint8_t gLevelFlag_8011F7E8;
    extern uint8_t gLevelFlag_8011F6D8;
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void GameCameraShakeStart(SfAddress object, void *shake, int32_t a2,
                                     int32_t a3, void *params, int32_t a5,
                                     int32_t a6);
    extern void snd_SetMIDIRegister(int32_t reg, int32_t value);
    extern void iTrainFinishHelicopterDropSourceInit(SF2MissionActor *actor, int32_t kind);
    SF2TrainWords16 params = mTrainShakeParams_28;
    GameCameraShakeStart(*(SfAddress *)(*(uint8_t **)(*(uint8_t **)&gPlayerInfo + 32) + 224),
                         mTrainShake_1BC0, -1, 3, &params, 0, 0);
    gLevelFlag_8011F7E8 = 1;
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iTrainFinishHelicopterDropSourceInit;
    gTrainVector_801332FC.word[0] = mTrainVector_1BB0.word[0];
    gTrainVector_801332FC.word[1] = mTrainVector_1BB0.word[1];
    gTrainVector_801332FC.word[2] = mTrainVector_1BB0.word[2];
    DamageSetDestroyedCallback((uint32_t)iTrainDamageDestroyedCallback);
    snd_SetMIDIRegister(5, 1);
    SysSoundSetReverbDepth(0, 0);
    gLevelFlag_8011F6D8 = 1;
}
void iHwaySetup_384(void)
{
    typedef struct { uint8_t unknown_00[48]; } SF2HwayPoly48;
    typedef struct { SfAddress frame; uint8_t unknown_04[8]; } SF2HwayFrame12;
    typedef struct { uint8_t unknown_00[4]; SfAddress frame; uint8_t unknown_08[36]; } SF2HwayLight44;
    extern SF2HwayPoly48 mHwayPolys_2840[72];
    extern uint8_t *gHwayTexture_8011468C;
    extern SF2HwayFrame12 mHwayFrames_18F8[72];
    extern SF2HwayLight44 mHwayLights_1DE8[];
    extern int32_t mHwayLightState_1F18[];
    extern int32_t mHwayLightId_1EF0[];
    extern SF2HwayLight44 mHwayLights_1C58[9];
    extern SfAddress mHwayFrames_1EC8[9];
    extern SF2HwayLight44 mHwayLight_1E98;
    extern uint8_t mHwayFlag_1EC4;
    extern uint8_t mHwayFlag_1EC5;
    extern SfAddress mHwayPlayerFrame_1E9C;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void EGSDisplayBuildPoly4FT(SF2HwayPoly48 *packet, uint32_t color,
                                       uint32_t xy0, uint32_t xy1, uint32_t xy2,
                                       uint32_t xy3, uint8_t *texture,
                                       uint32_t mode);
    extern void EGSFrameCreate(void *frame);
    int32_t i;
    int32_t mode;
    SF2HwayPoly48 *poly = mHwayPolys_2840;
    for (i = 0, mode = 1; i < 72; i++) {
        EGSDisplayBuildPoly4FT(poly, 0, 0, 0, 0, 0,
                               (uint8_t *)((SF2HwayLight44 *)gHwayTexture_8011468C + 2 + (i & 1)), mode);
        *(int32_t *)poly = 0;
        poly++;
    }
    for (i = 0; i < 72; i++) {
        EGSFrameCreate(&mHwayFrames_18F8[i]);
        if (i & 15) {
            int32_t index = i / 16;
            mHwayLightState_1F18[index] = 0;
            mHwayLightId_1EF0[index] = -1;
            EGSDisplayPointSourceInit((uint8_t *)&mHwayLights_1DE8[index]);
            EGSDisplayPointSourceFrame((uint32_t *)&mHwayLights_1DE8[index],
                                       mHwayFrames_18F8[i].frame);
        }
    }
    for (i = 0; i < 9; i++) {
        EGSFrameCreate(&mHwayFrames_1EC8[i]);
        mHwayLights_1C58[i].frame = mHwayFrames_1EC8[i];
        EGSDisplayPointSourceInit((uint8_t *)&mHwayLights_1C58[i]);
    }
    EGSDisplayPointSourceInit((uint8_t *)&mHwayLight_1E98);
    mHwayFlag_1EC4 = 0;
    mHwayFlag_1EC5 = 0;
    mHwayPlayerFrame_1E9C = (SfAddress)(*(SF2MissionActor **)&gPlayerInfo)->node->frame;
}
uint8_t iHwaySetAlarm_560(uint8_t on)
{
    extern uint8_t mHwayFlag_1EC4;
    extern int32_t mHwayLightState_1F18[];
    extern int32_t mHwayLightId_1EF0[];
    extern void iHwayInterruptA_15EC(void);
    extern void iHwayInterruptB_15C0(void);
    extern void ParticleFireFade(int16_t id);
    extern void SysStopSong(int32_t a, int32_t b);
    extern int32_t SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    uint8_t old = mHwayFlag_1EC4;
    if (on) {
        if (!old) {
            EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptA_15EC, 30, 0);
            EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptB_15C0, 30, 0);
        }
    } else {
        int32_t i;
        for (i = 0; i < 9; i++) {
            if (mHwayLightState_1F18[i]) {
                ParticleFireFade(mHwayLightState_1F18[i]);
                SysStopSong(0, mHwayLightId_1EF0[i]);
                mHwayLightState_1F18[i] = 0;
                mHwayLightId_1EF0[i] = -1;
            }
        }
        SysStopSong(0, 32);
        SysPlaySong(0, 33, 0, 0);
    }
    mHwayFlag_1EC4 = on;
    return old;
}
