#include "sf/recovered.h"

/* SLUMS2.OVL +0x28: particle effect timed callback. */
void iSlums2ParticleTimerCallback(uint8_t *object)
{
    extern uint8_t *ParticleFindGroup(int16_t index);
    extern int32_t rsin(int32_t angle);
    extern void ParticleFireHide(int16_t index);
    extern void ParticleFireShow(int16_t index, SfVector3Words12 *position,
                                 int32_t strength, int32_t mode);
    int32_t time = *(int32_t *)(object + 4);
    if (time < 128) {
        uint8_t *group = ParticleFindGroup(*(int16_t *)(object + 2));
        if (group) {
            int32_t wave = rsin(time << 4);
            int32_t direction[3];
            int32_t scale;
            group[43] = ((wave << 3) + (wave << 2)) >> 12;
            direction[0] = *(int16_t *)(group + 24);
            direction[1] = *(int16_t *)(group + 26);
            direction[2] = *(int16_t *)(group + 28);
            scale = (wave + 2) << 1;
            GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
            direction[0] = (scale * direction[0]) >> 12;
            direction[1] = (scale * direction[1]) >> 12;
            direction[2] = (scale * direction[2]) >> 12;
            group[46] = 15;
            *(uint32_t *)(group + 8) |= 16;
        }
    } else if (time == 128) {
        ParticleFireHide(*(int16_t *)(object + 2));
    } else if (time == 192) {
        SfMatrixTranslation32View *frame;
        SfVector3Words12 position;
        frame = ((SF2MissionActor *)object)->node->frame;
        position.word[0] = frame->translation.word[0];
        position.word[1] = frame->translation.word[1];
        position.word[2] = frame->translation.word[2];
        position.word[1] = -(int32_t)position.word[1];
        ParticleFireShow(*(int16_t *)(object + 2), &position, 0, 0);
        time = -1;
    }
    time++;
    *(int32_t *)(object + 4) = time;
}

void iSlums2FinishInit(SF2MissionActor *actor, int32_t kind)
{
    extern void LevelGetPathInfo(int16_t index, int32_t *count,
                                 SF2MissionRecord12 **records);
    int32_t count;
    SF2MissionRecord12 *records;
    if (kind == 79) {
        LevelGetPathInfo(actor->id, &count, &records);
        if (records)
            ((uint8_t *)actor)[36] |= 0x40;
    }
}

void Slums2Init(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern void iSlums2FinishInit(SF2MissionActor *actor, int32_t kind);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iSlums2FinishInit;
}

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
