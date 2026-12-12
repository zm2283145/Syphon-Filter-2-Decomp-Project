#include "sf/recovered.h"

/* DISCO.OVL +0x68C. Emit two bursts when the mirror ball hits the floor. */
void ParticleMirrorBallShatter(uint8_t *origin)
{
    extern SfOffset4 mDiscoParticleDirection_38;
    extern SfOffset4 mDiscoParticleMask_48;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterMask(uint8_t *, SfOffset4 *);
    extern void ParticleInitDirection(SfOffset4 *, int32_t, int32_t);
    extern void ParticleInitLifeColorMaskFade(int32_t, int32_t, int32_t);
    extern void ParticleInitLifeColorMask(int32_t, int32_t, int32_t);
    extern uint8_t *ParticleStart(int32_t, int32_t, int32_t);
    SfOffset4 direction = mDiscoParticleDirection_38;
    SfOffset4 mask = mDiscoParticleMask_48;
    uint8_t *group;

    direction.word[1] = 0x4000;
    ParticleInitEmitterMask(origin, &mask);
    ParticleInitAngle(0x555, 255, 255);
    ParticleInitLifeColorMaskFade(10, 0x808080, 0x7f7f7f);
    particleInitFlag = 0x2000041;
    ParticleInitDirection(&direction, 0x7fff, 3);
    particleInitRadius = 40;
    group = ParticleStart(80, 7, 2);
    if (group) {
        group[0x2c] = 1;
        *(int16_t *)(group+0x26) = *(int32_t *)(origin+4) - 32;
    }
    ParticleInitDirection(&direction, 0x7fff, 2);
    particleInitFlag = 0x2200181;
    ParticleInitLifeColorMask(10, 0x808080, 0x7f7f7f);
    group = ParticleStart(50, 7, 2);
    if (group) {
        group[0x2c] = 2;
        *(int8_t *)(group+0x2e) = -10;
        *(int16_t *)(group+0x26) = *(int32_t *)(origin+4) - 32;
    }
}

/* DISCO.OVL +0x81C. Dispatch messages to the falling stage objects. */
void TGTDISCOObjDispatch(uint8_t *msg)
{
    extern void iDiscoSparks_404(SF2MissionActor *);
    extern void iDiscoFallStart(SF2MissionActor *);
    extern void iDiscoFallAction(SF2MissionActor *, uint8_t *);
    extern void ParticleMirrorBallShatter(uint8_t *);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern int32_t MovementAddGobj(uint8_t *);
    extern int32_t MovementRemoveGobj(void *);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern int32_t PathGetNumPoints(SF2MissionActor *);
    extern void PathGetPoint(SF2MissionActor *, int32_t, SfOffset4 *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t D_8012C7D8[];
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    extern uint8_t PathSetupEX(void *, uint8_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern int32_t PhysicsGobjBasicInit(uint8_t *, uint32_t, uint32_t);
    /* This caller passes the complete mode word. The MAIN routine
     * uses the low half of that argument. */
    extern uint32_t CollisionGobjBasicInit(SfAddress, int32_t, int32_t, int32_t, int32_t, int32_t);
    SF2MissionActor *obj = (SF2MissionActor *)gGobjArray[*(int32_t *)(msg+8)];
    uint32_t type = *(uint16_t *)msg;
    int32_t kind = gameObjectsInfo[obj->id*76+42];
    struct { uint8_t done; uint8_t pad[7]; } status;
    SfOffset4 point;
    if (type == 38) {
        if (obj->state)
            iDiscoSparks_404(obj);
        if (obj->flags & 64)
            SysPostMessage(38, 4, obj->id, obj->id, 0, 0, 0, 0);
    } else if (type == 9) {
        if (obj->state && (obj->flags & 8)) {
            status.done = 0;
            iDiscoFallAction(obj, &status.done);
            if (status.done) {
                if (kind == 118)
                    SysPlaySong(1, 17, (int32_t)obj, 0);
                else {
                    ParticleMirrorBallShatter(obj->state);
                    SysPlaySong(0, 19, (int32_t)obj, 0);
                }
            }
        }
    } else if (type == 5) {
        obj->flags |= 64;
        CobjAddBulletCollisionBoxGobj((SfAddress)obj, 1, 0, 0);
        if (kind == 8 && obj->health->current > 0) {
            MovementAddGobj((uint8_t *)obj);
            point.word[0] = point.word[2] = 0;
            point.word[1] = 0x16c16;
            *(SfOffset4 *)(obj->state+0xe0) = point;
            SysPostMessage(38, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
    } else if (type == 4) {
        obj->flags &= ~64;
        CobjRemoveBulletCollisionBoxGobj((uint8_t *)obj);
        if (kind == 8 && obj->health->current > 0)
            MovementRemoveGobj(obj);
    } else if (type == 12) {
        if (obj->health->current <= 0 && !(obj->flags & 128)) {
            obj->flags |= 128;
            iDiscoFallStart(obj);
            if (kind == 8)
                SysPlaySong(0, 17, (int32_t)obj, 0);
        }
    } else if (type == 40) {
        if (obj->health->current <= 0) {
            obj->flags |= 128;
            if (kind == 118) {
                PathGetPoint(obj, PathGetNumPoints(obj)-1, &point);
                if (((uint8_t *)obj->node)[10] & 8)
                    EGSAnimShowDetailDef((uint8_t *)obj->node);
            } else
                obj->flags_27 |= 2;
        }
    } else if (type == 2) {
        LevelCreateGOBJ(obj->id, 0);
        obj->kind = 3;
        TargetInitGobj((uint8_t *)obj, D_8012C7D8, 0);
        *(int32_t *)obj->unknown_10 = 0;
        obj->flags &= 0x77;
        PathSetupEX(obj, 1);
        if (!obj->state)
            MovementGobjInit((uint8_t *)obj, 0, 0, 0, 0);
        PhysicsGobjBasicInit((uint8_t *)obj, 2048, 1);
        CollisionGobjBasicInit((SfAddress)obj, *(int32_t *)(obj->state+4), 0, 4096, 0, 0);
        if (kind == 118) {
            ((uint8_t *)obj)[36] |= 16;
            ((uint8_t *)obj->node)[11] |= 64;
        }
        *(int32_t *)obj->unknown_04 = -1;
    }
}

/* DISCO.OVL +0xC00. Registered by DiscoInit to finish linking objects. */
void iDiscoFinishInit(SF2MissionActor *obj, int32_t kind)
{
#define INFO(id) ((uint8_t *)((uint32_t)(id)*76 + (uintptr_t)records))
    if (kind == 117) {
        int32_t id = obj->id;
        uint8_t *records = gameObjectsInfo;
        if (*(int16_t *)(INFO(id)+72) == -1) {
            uint8_t more = 1;
            do {
                int32_t next = *(int32_t *)(INFO(id)+48);
                if (next != -1) {
                    if ((INFO(next)[42] == 117 || INFO(next)[42] == 101) &&
                        *(int32_t *)obj->unknown_04 == -1)
                        *(int32_t *)obj->unknown_04 = id;
                    else
                        more = 0;
                    id = next;
                } else
                    more = 0;
            } while (more);
        }
    } else if (kind == 21) {
        ((uint8_t *)obj->node)[11] |= 64;
    }
#undef INFO
}

/* DISCO.OVL +0xD04. Speaker state, collision and destruction messages. */
void SPEAKERObjDispatch(uint8_t *msg)
{
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t D_8012C7D8[];
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    SF2MissionActor *obj = (SF2MissionActor *)gGobjArray[*(int32_t *)(msg+8)];
    uint32_t type = *(uint16_t *)msg;
    int32_t kind = gameObjectsInfo[obj->id*76+42];
    if (type == 5) {
        obj->flags |= 64;
        CobjAddBulletCollisionBoxGobj((SfAddress)obj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 0);
    } else if (type == 4) {
        obj->flags &= ~64;
        CobjRemoveBulletCollisionBoxGobj((uint8_t *)obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (type == 39) {
        if (obj->health->current > 0)
            **(int16_t **)(msg+16) = !(obj->flags & 2);
    } else if (type == 40) {
        if (obj->health->current > 0 && **(int16_t **)(msg+16)) {
            obj->flags_27 |= 2;
            obj->flags &= ~2;
        } else
            SysPostMessage(12, 5, obj->id, obj->id, 0, 0, 0, 0);
    } else if (type == 12) {
        if (obj->health->current <= 0 && !(obj->flags & 128)) {
            obj->flags |= 128;
            if (obj->flags & 64)
                ObjectElectronicDestruction((uint8_t *)obj, *(int32_t *)(msg+4));
            if (!(((uint8_t *)obj->node)[10] & 8)) {
                obj->flags_27 |= 2;
                ObjectRemoveAndIgnoreBulletHoles((uint8_t *)obj);
            } else
                EGSAnimShowDetailDef((uint8_t *)obj->node);
        }
    } else if (type == 2) {
        LevelCreateGOBJ(obj->id, 0);
        obj->kind = 3;
        TargetInitGobj((uint8_t *)obj, D_8012C7D8, 0);
        {
            register uint32_t options __asm__("$3") = obj->unknown_01;
            register uint32_t flags __asm__("$2") = obj->flags;
            *(int32_t *)obj->unknown_10 = 0;
            options &= 128;
            flags |= 2;
            __asm__("" : "=r"(options), "=r"(flags) : "0"(options), "1"(flags));
            obj->unknown_01 = options;
            obj->flags = flags & 0x3f;
        }
        ((uint8_t *)obj->node)[9] = 64;
        if (kind == 117) {
            *(int32_t *)((uint8_t *)obj->node+24) = 0;
            ((uint8_t *)obj->node)[9] = 16;
            obj->flags_27 |= 2;
            obj->flags &= ~2;
            *(int16_t *)(gameObjectsInfo+obj->id*76+72) = -1;
        }
    }
}
