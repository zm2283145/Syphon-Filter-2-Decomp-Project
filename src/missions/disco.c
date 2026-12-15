#include "sf/recovered.h"

void iDiscoDamageDestroyedCallback(int16_t index, int16_t target)
{
    extern void ObjectIDGetPosition(int16_t index, SfOffset4 *out);
    extern void DamageExplosion(int16_t target, SfOffset4 *position, int32_t flags);
    SfOffset4 position;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 93) {
        ObjectIDGetPosition(index, &position);
        DamageExplosion(target, &position, 0);
    }
}

void DiscoInit(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern int32_t mDiscoState_1008;
    extern void iDiscoFinishInit(SF2MissionActor *, int32_t);
    DamageSetDestroyedCallback((uint32_t)iDiscoDamageDestroyedCallback);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iDiscoFinishInit;
    mDiscoState_1008 = 0;
}

void FLOORDISCOObjDispatch(void *object)
{
    extern void LevelCreateGOBJ(int16_t id, int32_t mode);
    SF2MissionActor *actor =
        (SF2MissionActor *)gGobjArray[((int32_t *)object)[2]];
    actor->kind = 0;
    LevelCreateGOBJ(actor->id, 0);
    actor->flags_27 |= 2;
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

/* SF2 mission overlay routines (agent ovl-b), round 8. Callee and global names
 * are January 2000 prototype SYPHON.MAP names. iDiscoSparks_404,
 * iTrainHelicopterDrop_300, mDiscoParticleMask_28, mDiscoParticleDirection_38,
 * mDiscoState_1008 and mTrainDropRetries_1C04 have no map counterpart (static
 * routines and data) and are AUTHORED names. Struct field use is an authored
 * observation. */
void iDiscoSparks_404(SF2MissionActor *actor)
{
    typedef struct { int32_t word[4]; } SF2DiscoWords16;
    typedef struct SF2DiscoParticle {
        int32_t position[3];
        struct SF2DiscoParticle *next;
        uint8_t unknown_10[16];
        unsigned rgb : 24;
        unsigned code : 8;
        uint8_t unknown_24[2];
        int16_t mode;
    } SF2DiscoParticle;
    typedef struct {
        SF2DiscoParticle *first;
        uint8_t unknown_04[26];
        int16_t owner;
        uint8_t unknown_20[4];
        int16_t timer;
        uint8_t unknown_26[6];
        uint8_t type;
    } SF2DiscoEmitter;
    extern SF2DiscoEmitter *mDiscoState_1008;
    extern SF2DiscoWords16 mDiscoParticleMask_28;
    extern SF2DiscoWords16 mDiscoParticleDirection_38;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterMask(uint8_t *origin, SF2DiscoWords16 *mask);
    extern void ParticleInitDirection(SF2DiscoWords16 *direction, int32_t a, int32_t b);
    extern SF2DiscoEmitter *ParticleStart(int32_t count, int32_t type, int32_t mode);
    extern int32_t rand(void);
    if (mDiscoState_1008 == 0) {
        SF2DiscoWords16 mask = mDiscoParticleMask_28;
        SF2DiscoWords16 direction = mDiscoParticleDirection_38;
        SF2DiscoEmitter *emitter;
        ParticleInitLifeColor(3, 0xFFFFFF);
        ParticleInitAngle(1365, 0, 255);
        ParticleInitEmitterMask(actor->state, &mask);
        particleInitFlag = 0x03040020;
        ParticleInitDirection(&direction, 0, 0);
        particleInitRadius = 4;
        emitter = ParticleStart(30, 7, 2);
        if (emitter) {
            emitter->type = 3;
            emitter->timer = 0;
            mDiscoState_1008 = emitter;
            emitter->owner = actor->id;
        }
    } else {
        SF2DiscoParticle *particle = mDiscoState_1008->first;
        int32_t *origin = (int32_t *)actor->state;
        int32_t count = 0;
        while (particle) {
            SF2DiscoParticle *next;
            particle->mode = 3;
            next = particle->next;
            if (count < 20) {
                int32_t red, green, blue;
                particle->position[0] = origin[0] + (rand() & 63) - 32;
                particle->position[1] = origin[1] + (rand() & 63) - 32;
                particle->position[2] = origin[2] + (rand() & 63) - 32;
                red = rand();
                green = rand();
                blue = rand();
                particle->rgb = ((((red & 0xFF) << 16) + ((green & 0xFF) << 8) + (blue & 0xFF))
                                 & 0x7F7F7F) | 0x808080;
            } else if (!(gExeTick & 1)) {
                particle->position[0] = origin[0] + (rand() & 15) - 8;
                particle->position[1] = origin[1] + (rand() & 31) - 16;
                particle->position[2] = origin[2] + (rand() & 15) - 8;
            }
            count++;
            particle = next;
        }
    }
}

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
