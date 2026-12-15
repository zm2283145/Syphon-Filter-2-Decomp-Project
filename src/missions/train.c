#include "sf/recovered.h"

void iTrainDamageDestroyedCallback(int16_t index)
{
    extern void LevelGetPathInfo(int16_t index, int32_t *count,
                                 SF2MissionRecord12 **records);
    extern void NPCShortScream(int16_t id, int32_t mode);
    int32_t count;
    SF2MissionRecord12 *records;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 1) {
        SF2MissionActor *actor = (SF2MissionActor *)gGobjArray[index];
        LevelGetPathInfo(index, &count, &records);
        if (((records[actor->info->record].flags & 0xF00) >> 8) == 7) {
            actor->state[258] = 5;
            NPCShortScream(actor->id, 2);
        }
        if (actor->info->flags & 0x80)
            actor->info->body->value_37 = 20;
        actor->info->body->value_2e = -1;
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

void iTrainHelicopterDrop_300(SF2MissionActor *actor)
{
    typedef struct {
        uint8_t flags;
        uint8_t flags_01;
        int16_t id;
        unsigned timer : 8;
        unsigned rest : 24;
    } SF2TrainDropper;
    typedef struct { int16_t x, y, z; uint8_t unknown_06[2]; int8_t index; uint8_t unknown_09[3]; } SF2TrainPathPoint;
    extern int32_t mTrainDropRetries_1C04;
    extern void NPCEnableGenerator(int32_t generator);
    extern int32_t NPCGenerate(int32_t generator);
    extern void LevelGetPathInfo(int32_t index, int32_t *count, SF2TrainPathPoint **points);
    SF2TrainDropper *dropper = (SF2TrainDropper *)actor;
    if ((dropper->flags_01 & 0x80) && dropper->timer) {
        uint32_t timer = dropper->timer;
        if (timer % 20 == 0) {
            int32_t source = ((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[dropper->id])[12];
            int32_t generator = ((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[source])[12];
            int32_t spawned;
            NPCEnableGenerator(generator);
            NPCSetGeneratorForceFlag(generator, 1);
            spawned = NPCGenerate(generator);
            NPCDisableGenerator(generator);
            if (spawned != -1) {
                SfVector3Words12 position;
                int32_t count;
                SF2TrainPathPoint *points;
                SfMatrixTranslation32View *frame =
                    ((SF2MissionActor *)gGobjArray[source])->node->frame;
                position.word[0] = frame->translation.word[0];
                position.word[1] = frame->translation.word[1];
                position.word[2] = frame->translation.word[2];
                position.word[1] = -position.word[1];
                LevelGetPathInfo(spawned, &count, &points);
                points[0].x = position.word[0];
                points[0].y = position.word[1];
                points[0].z = position.word[2];
                {
                    int32_t last = points[0].index;
                    points[last].x = position.word[0];
                    points[last].z = position.word[2];
                }
                npcForcePath((const uint8_t *)gGobjArray[spawned], 1);
            } else if (++mTrainDropRetries_1C04 < 5) {
                {
                    uint32_t word = ((uint32_t *)dropper)[1];
                    uint32_t next = word + 1;
                    word &= ~0xFF;
                    ((uint32_t *)dropper)[1] = word | (next & 0xFF);
                }
            } else {
                mTrainDropRetries_1C04 = 0;
            }
        }
        {
            uint32_t word = ((uint32_t *)dropper)[1];
            uint32_t next = word - 1;
            word &= ~0xFF;
            ((uint32_t *)dropper)[1] = word | (next & 0xFF);
        }
    }
}

void SF2Mission_TrainHeliUpdate(uint8_t *obj)
{
    extern uint8_t SF2Mission_TrainHeliSteer(uint8_t *, int32_t, int32_t, int32_t, int32_t,
        int32_t, int32_t, int32_t, int32_t, int32_t, int32_t *, int32_t, int32_t *);
    extern void SF2Mission_TrainApplyOscillation(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void iTrainHelicopterDrop_300(SF2MissionActor *);
    extern void MovementRemoveGobj(uint8_t *);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int, uint32_t (*)(uint32_t, int32_t),
                                                 void (*)(uint8_t *, int));
    extern void ObjectForceAnimDisplayState(uint8_t *, int);
    extern int32_t trainHeliBias[4], trainHeliFacing[4];
#define NEXT_PHASE() do {                                               \
    register int32_t flags __asm__("$3") = obj[1];                        \
    register int32_t step __asm__("$2") = (flags & 127) + 1;              \
    __asm__("" : "=r"(flags), "=r"(step) : "0"(flags), "1"(step));        \
    flags &= 128;                                                        \
    __asm__("" : "=r"(flags), "=r"(step) : "0"(flags), "1"(step));        \
    obj[1] = flags | (step & 127);                                       \
} while (0)
    int32_t bias[4], facing[4];
    int32_t id;

    __builtin_memcpy(bias, trainHeliBias, 16);
    __builtin_memcpy(facing, trainHeliFacing, 16);
    (*(uint8_t **)(obj + 12))[258] = 0;
    switch (obj[1] & 127) {
    case 0:
        if (!SF2Mission_TrainHeliSteer(obj, 2, 5, 0xe660, 0xa000, 32, 614, 7, 7, 307, bias, 15, 0))
            break;
        goto advance;
    case 1:
        SF2Mission_TrainHeliSteer(obj, 2, 5, 0xe660, 0xa000, 32, 614, 7, 7, 307, bias, 15, facing);
        SF2Mission_TrainApplyOscillation(obj, 2944, 144, 99, 131);
        iTrainHelicopterDrop_300((SF2MissionActor *)obj);
        if (!obj[4]) {
advance:
            NEXT_PHASE();
        }
        break;
    case 2:
        if (SF2Mission_TrainHeliSteer(obj, 2, 0, 0xe660, 0xa000, 32, 614, 7, 7, 307, bias, 15, 0)) {
            obj[0] &= ~8;
            (*(uint8_t **)(obj + 8))[8] |= 8;
            MovementRemoveGobj(obj);
            ObjectHierarchialPartsProcessing(obj, 0, ObjectHelicopterPartsCheck, ObjectForceAnimDisplayState);
            obj[39] |= 2;
            return;
        }
    }
#undef NEXT_PHASE
    id = *(int16_t *)(obj + 2);
    SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
}

void SF2Mission_TrainHeliInit(uint8_t *obj)
{
    extern void HELICOPTERObjInit(uint8_t *, int32_t);
    extern void SF2Mission_TrainStartPath(uint8_t *, int32_t, uint8_t);
    extern void ObjectSetBlinkingRadar(int32_t);
    extern int32_t mTrainDropRetries_1C04;
    register int32_t ref __asm__("$3");
    register int32_t none __asm__("$6");
    register uint8_t *table __asm__("$5");
    register int32_t count __asm__("$3");
    register int32_t mask __asm__("$4");
    register int32_t id __asm__("$4");
    int32_t rotation[4];

    HELICOPTERObjInit(obj, 106);
    *(int16_t *)(*(uint8_t **)(obj + 24) + 8) = 32767;
    if (obj[1] & 128)
        SF2Mission_TrainStartPath(obj, 2, 1);
    (*(uint8_t **)(obj + 8))[8] |= 8;
    obj[1] = 0;
    table = gameObjectsInfo;
    count = *(int16_t *)(table + *(int16_t *)(obj + 2) * 76 + 74);
    __asm__("" : "=r"(count), "=r"(table) : "0"(count), "1"(table) : "$4", "$6");
    mask = ~255;
    __asm__("" : "=r"(mask), "=r"(count) : "0"(mask), "1"(count));
    {
        register uint32_t flags __asm__("$3");
        register int32_t delay __asm__("$2") = count * 20;
        __asm__("" : "=r"(delay) : "0"(delay));
        flags = *(uint32_t *)(obj + 4);
        delay &= 255;
        flags &= mask;
        __asm__("" : "=r"(flags), "=r"(delay) : "0"(flags), "1"(delay) : "memory");
        id = *(int16_t *)(obj + 2);
        __asm__("" : "=r"(id), "=r"(flags) : "0"(id), "1"(flags));
        flags |= delay;
        __asm__("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(obj + 4) = flags;
        __asm__("" : : "m"(*(uint32_t *)(obj + 4)));
    }
    ref = *(int32_t *)(table + id * 76 + 48);
    __asm__("" : "=r"(ref) : "0"(ref) : "$6");
    none = -1;
    __asm__("" : "=r"(ref), "=r"(none) : "0"(ref), "1"(none));
    mTrainDropRetries_1C04 = 0;
    if (ref != none) {
        int32_t generator = *(int32_t *)(table + ref * 76 + 48);
        if (generator != none)
            NPCDisableGenerator(generator);
    }
    ObjectSetBlinkingRadar(*(int16_t *)(obj + 2));
    rotation[0] = 455;
    rotation[1] = 0;
    rotation[2] = 0;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 192) += rotation[0];
    *(int32_t *)(*(uint8_t **)(obj + 12) + 196) += rotation[1];
    *(int32_t *)(*(uint8_t **)(obj + 12) + 200) += rotation[2];
}

void SF2Mission_TrainHeliDispatch(uint8_t *msg)
{
    extern void SF2Mission_TrainHeliUpdate(uint8_t *);
    extern void SF2Mission_TrainHeliInit(uint8_t *);
    extern int32_t gRotationPitch_8011F710;
    extern void MovementAddGobj(uint8_t *);
    extern void ObjectRadarAdd(int16_t);
    extern void ObjectRadarRemove(int16_t);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int, uint32_t (*)(uint32_t, int32_t),
                                                 void (*)(uint8_t *, int));
    extern void ObjectForceAnimDisplayState(uint8_t *, int);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    uint8_t *obj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 8)];
    int32_t kind = *(uint16_t *)msg;

    if (kind == 9) {
        if (*(uint8_t **)(obj + 12) && (obj[0] & 8))
            SF2Mission_TrainHeliUpdate(obj);
    } else if (kind == 5) {
        obj[0] |= 64;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        ObjectRadarAdd(*(int16_t *)(obj + 2));
        ObjectHierarchialPartsProcessing(obj, 1, ObjectHelicopterPartsCheck, ObjectForceAnimDisplayState);
    } else if (kind == 4) {
        obj[0] &= ~64;
        CobjRemoveBulletCollisionBoxGobj(obj);
        ObjectRadarRemove(*(int16_t *)(obj + 2));
        ObjectHierarchialPartsProcessing(obj, 0, ObjectHelicopterPartsCheck, ObjectForceAnimDisplayState);
    } else if (kind == 15) {
        obj[1] |= 128;
    } else if (kind == 16) {
        if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && !(*(uint32_t *)obj & 0x28)) {
            int32_t id;
            obj[0] |= 0x28;
            (*(uint8_t **)(obj + 8))[8] &= ~8;
            MovementAddGobj(obj);
            id = *(int16_t *)(obj + 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (kind == 40) {
        obj[39] |= 2;
    } else if (kind == 2) {
        SF2Mission_TrainHeliInit(obj);
        gRotationPitch_8011F710 = 128;
    }
}

/* TRAIN.OVL shares its path traversal code with OBJ_HELI.BNR. */
void SF2Mission_TrainReadNode(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
{
    switch (mode) {
    case 1:
        out[0] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8);
        out[1] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 2);
        out[2] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 4);
        break;
    case 2:
        out[0] = *(int16_t *)(path + index * 12);
        out[1] = *(int16_t *)(path + index * 12 + 2);
        out[2] = *(int16_t *)(path + index * 12 + 4);
        break;
    }
}

int32_t SF2Mission_TrainNextNode(uint8_t *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index == *(int32_t *)path - 1)
            return -1;
        return index + 1;
    case 2:
        return *(int8_t *)(path + index * 12 + 8);
    }
    return -1;
}

uint8_t SF2Mission_TrainAtNode(uint8_t *gobj, int32_t mode, int32_t value)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    int32_t count;
    uint8_t *points;
    uint8_t *data;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    data = *(uint8_t **)(gobj + 12);
    switch (mode) {
    case 1:
        return value == *(int32_t *)(data + 0x124);
    case 2:
        if (value == 0)
            return 0;
        return value == (*(uint16_t *)(points + *(int32_t *)(data + 0x124) * 12 + 6) & 0xF);
    }
    return 0;
}

void SF2Mission_TrainStartPath(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t SF2Mission_TrainSetupSegment(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t SF2Mission_TrainAdvancePath(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void SF2Mission_TrainCopyVector(uint8_t *gobj, void *out);
    SfOffset4 current, target, velocity;

    SF2Mission_TrainSetupSegment(gobj, mode, 1);
    if (updateVelocity) {
        SF2Mission_TrainAdvancePath(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        SF2Mission_TrainCopyVector(gobj, &target);
        velocity.word[0] = target.word[0] - current.word[0];
        velocity.word[1] = target.word[1] - current.word[1];
        velocity.word[2] = target.word[2] - current.word[2];
        GTEMath_VectorNormal(velocity.word, velocity.word);
        {
            int32_t x = EGSMathFIXMul(velocity.word[0],
                *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
            register int32_t id __asm__("$5") = *(int16_t *)(gobj + 2);
            register int32_t y __asm__("$4") = velocity.word[1];
            int32_t factor;
            /* The retail schedule stores the scaled X in the second call's delay slot. */
            __asm__("" : "=r"(id), "=r"(y) : "0"(id), "1"(y));
            factor = *(int16_t *)(gameObjectsInfo + id * 76 + 40);
            velocity.word[0] = x;
            velocity.word[1] = EGSMathFIXMul(y, factor);
        }
        velocity.word[2] = EGSMathFIXMul(velocity.word[2],
            *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
        *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 96) = velocity;
    }
}

int32_t SF2Mission_TrainSetupSegment(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *length);
    extern int32_t SF2Mission_TrainNextNode(uint8_t *path, int32_t mode, int32_t index);
    extern void SF2Mission_TrainReadNode(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 from;
    struct V4 to;
    struct V4 delta;
    int32_t count;
    uint8_t *points;
    int32_t length;
    int32_t index;
    int32_t next;
    int32_t done;
    uint8_t *data;
    done = 0;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    index = 0;
    data = *(uint8_t **)(gobj + 0xC);
    if (!restart)
        index = *(int32_t *)(data + 0x124);
    next = SF2Mission_TrainNextNode(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    SF2Mission_TrainReadNode(points, mode, index, &from.x);
    SF2Mission_TrainReadNode(points, mode, next, &to.x);
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    EGSMath_VectorModulus(&delta, &length);
    *(int32_t *)(data + 0x124) = next;
    *(struct V4 *)(data + 0x130) = from;
    *(int32_t *)(data + 0x140) = length;
    *(struct V4 *)(data + 0x144) = delta;
    *(int32_t *)(data + 0x128) = 0;
    return done;
}

void SF2Mission_TrainInterpolate(uint8_t *gobj, int32_t mode)
{
    typedef struct { int32_t x, y, z, pad; } HeliVec;
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern void SF2Mission_TrainReadNode(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
    HeliVec position;
    HeliVec target;
    HeliVec delta;
    HeliVec remaining;
    struct { int32_t count; uint8_t *points; int32_t fraction; } path;
    int32_t index;
    int32_t length;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path.count, &path.points);
    gobj = *(uint8_t **)(gobj + 0xC);
    index = *(int32_t *)(gobj + 0x124);
    length = *(int32_t *)(gobj + 0x140);
    delta = *(HeliVec *)(gobj + 0x144);
    path.fraction = EGSMathFIXDiv(length - *(int32_t *)(gobj + 0x128), length);
    remaining.x = EGSMathFIXMul(delta.x, path.fraction);
    remaining.y = EGSMathFIXMul(delta.y, path.fraction);
    remaining.z = EGSMathFIXMul(delta.z, path.fraction);
    SF2Mission_TrainReadNode(path.points, mode, index, &target.x);
    position.x = target.x - remaining.x;
    position.y = target.y - remaining.y;
    position.z = target.z - remaining.z;
    *(HeliVec *)(gobj + 0x130) = position;
}

uint8_t SF2Mission_TrainAdvancePath(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t SF2Mission_TrainAtNode(uint8_t *gobj, int32_t mode, int32_t value);
    extern int32_t SF2Mission_TrainSetupSegment(uint8_t *gobj, int32_t mode, uint8_t flag);
    extern void SF2Mission_TrainInterpolate(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;
    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !SF2Mission_TrainAtNode(gobj, mode, selector))
        result = SF2Mission_TrainSetupSegment(gobj, mode, 0);
    else
        SF2Mission_TrainInterpolate(gobj, mode);
    return result;
}

void SF2Mission_TrainCopyVector(uint8_t *object, void *out)
{
    typedef struct { int32_t x, y, z, pad; } TrainVector;
    uint8_t *state = *(uint8_t **)(object + 12);

    *(TrainVector *)out = *(TrainVector *)(state + 0x130);
}

int32_t SF2Mission_TrainReachedLimit(uint8_t *object)
{
    uint8_t *state = *(uint8_t **)(object + 12);

    return *(int32_t *)(state + 0x128) >= *(int32_t *)(state + 0x140);
}

int32_t SF2Mission_TrainHeliVelocity(uint8_t *gobj, int32_t mode, int32_t selector, int32_t tolerance,
                       int32_t limit, int32_t gain, int32_t damping, int32_t *change)
{
    struct Scratch {
        SfOffset4 target;
        SfOffset4 current;
        volatile int32_t input[4];
        volatile int32_t drag[4];
        uint32_t normal[4];
        volatile int32_t velocity[4];
        volatile int32_t total[4];
        volatile int32_t dot;
        int32_t unused84;

    } scratch;
    extern uint8_t SF2Mission_TrainAdvancePath(uint8_t *, int32_t, int32_t);
    extern void SF2Mission_TrainCopyVector(uint8_t *, void *);
    extern uint8_t SF2Mission_TrainAtNode(uint8_t *, int32_t, int32_t);
    extern int32_t SF2Mission_TrainReachedLimit(uint8_t *);
    register uint8_t *object __asm__("$19") = gobj;
    register int32_t pathMode __asm__("$22") = mode;
    register int32_t maxError __asm__("$20");
    register int32_t maxChange __asm__("$21");
    register int32_t scale __asm__("$16");
    register int32_t resist __asm__("$17");
    register int32_t *delta __asm__("$18") = change;
    register uint8_t *firstObject __asm__("$4") = gobj;
    register int32_t firstSelector __asm__("$6") = selector;
    register int32_t pathSelector __asm__("$23");
    uint8_t pathDone;
    register int32_t reached __asm__("$18");
    register int32_t totalX __asm__("$6");
    register int32_t totalY __asm__("$5");
    register int32_t totalZ __asm__("$4");
    register int32_t comparison __asm__("$2");
    int32_t dz;

#define OBJECT_DATA() (*(uint8_t *volatile *)(object + 12))
#define DATA_WORD(offset) (*(int32_t *)(OBJECT_DATA() + (offset)))
#define COPY_WORDS(output, pointer) (*(SfOffset4 *)(output) = *(const SfOffset4 *)(pointer))
    /* Keep the selector in a2 until the first call's delay slot; GCC saves s7 before binding the tolerance. */
    __asm__ ("" : : "r"(firstSelector) : "$23", "$20");
    __asm__ ("" : "=r"(object), "=r"(pathMode), "=r"(firstSelector)
                : "0"(object), "1"(pathMode), "2"(firstSelector));
    maxError = tolerance;
    __asm__ ("" : "=r"(maxError) : "0"(maxError));
    maxChange = limit;
    __asm__ ("" : "=r"(maxChange) : "0"(maxChange), "r"(maxError));
    scale = gain;
    resist = damping;
    __asm__ ("" : "=r"(scale), "=r"(resist)
                : "0"(scale), "1"(resist), "r"(maxError), "r"(maxChange));
    COPY_WORDS(&scratch.current, OBJECT_DATA());
    __asm__ ("" : "=r"(delta) : "0"(delta));
    __asm__ ("" : "=r"(firstObject), "=r"(firstSelector)
                : "0"(firstObject), "1"(firstSelector), "m"(scratch.current));
    pathSelector = firstSelector;
    pathDone = SF2Mission_TrainAdvancePath(firstObject, mode, firstSelector);
    SF2Mission_TrainCopyVector(object, &scratch.target);
    {
        register int32_t x __asm__("$2") = scratch.target.word[0];
        register int32_t origin __asm__("$3") = scratch.current.word[0];
        register int32_t originY __asm__("$4");
        register int32_t originZ __asm__("$5");
        register int32_t early __asm__("$8");
        __asm__ ("" : "=r"(x), "=r"(origin) : "0"(x), "1"(origin));
        x -= origin;
        early = x * scale;
        originY = scratch.current.word[1];
        originZ = scratch.current.word[2];
        __asm__ ("" : "=r"(originY), "=r"(originZ) : "0"(originY), "1"(originZ), "m"(scratch.current));
        scratch.input[0] = x;
        scratch.input[1] = scratch.target.word[1] - originY;
        scratch.input[2] = scratch.target.word[2] - originZ;
        __asm__ ("" : "=r"(early) : "0"(early));
        delta[0] = early;
    }
    {
        register int32_t axis __asm__("$2") = scratch.input[1];
        register int32_t product __asm__("$8");
        __asm__ ("" : "=r"(axis) : "0"(axis));
        product = axis * scale;
        __asm__ ("" : "=r"(product) : "0"(product));
        delta[1] = product;
        axis = scratch.input[2];
        __asm__ ("" : "=r"(axis) : "0"(axis));
        product = axis * scale;
        __asm__ ("" : "=r"(product) : "0"(product));
        delta[2] = product;
    }
    COPY_WORDS(scratch.input, OBJECT_DATA() + 0x70);
    delta[0] -= scratch.input[0];
    delta[1] -= scratch.input[1];
    delta[2] -= scratch.input[2];
    {
        register uint8_t *dragSource __asm__("$2") = OBJECT_DATA();
        __asm__ ("" : "=r"(dragSource) : "0"(dragSource));
        __asm__ ("" : "=r"(resist) : "0"(resist), "r"(dragSource));
        resist = -resist;
        COPY_WORDS(scratch.input, dragSource + 0x20);
    }
    ((int32_t *)scratch.drag)[0] = EGSMathFIXMul(scratch.input[0], resist);
    ((int32_t *)scratch.drag)[1] = EGSMathFIXMul(scratch.input[1], resist);
    scratch.drag[2] = EGSMathFIXMul(scratch.input[2], resist);
    delta[0] += scratch.drag[0];
    delta[1] += scratch.drag[1];
    delta[2] += scratch.drag[2];
    if ((int32_t)EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)delta, scratch.normal) > maxChange) {
        delta[0] = EGSMathFIXMul(scratch.normal[0], maxChange);
        delta[1] = EGSMathFIXMul(scratch.normal[1], maxChange);
        delta[2] = EGSMathFIXMul(scratch.normal[2], maxChange);
    }
    DATA_WORD(0x70) += delta[0];
    DATA_WORD(0x74) += delta[1];
    DATA_WORD(0x78) += delta[2];
    COPY_WORDS(scratch.velocity, OBJECT_DATA() + 0x70);
    scale = EGSMathFIXMul(delta[0], scratch.velocity[0]);
    resist = EGSMathFIXMul(delta[1], scratch.velocity[1]);
    dz = EGSMathFIXMul(delta[2], scratch.velocity[2]);
    {
        register int32_t left __asm__("$4");
        register int32_t right __asm__("$3");
        register uint8_t *source __asm__("$3") = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        left = *(int32_t *)(source + 0x60);
        right = *(int32_t *)(source + 0x70);
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right));
        totalX = left + right;
        scratch.total[0] = totalX;
        source = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        left = *(int32_t *)(source + 0x64);
        right = *(int32_t *)(source + 0x74);
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right));
        reached = 0;
        totalY = left + right;
        scratch.total[1] = totalY;
        source = OBJECT_DATA();
        __asm__ ("" : "=r"(source) : "0"(source));
        scale += resist;
        left = *(int32_t *)(source + 0x68);
        right = *(int32_t *)(source + 0x78);
        scale += dz;
        scratch.dot = scale;
        __asm__ ("" : "=r"(left), "=r"(right) : "0"(left), "1"(right), "m"(scratch.dot));
        totalZ = left + right;
    }
    ((int32_t *)scratch.total)[2] = totalZ;
    __asm__ ("" : "=r"(totalX), "=r"(totalY), "=r"(reached)
                : "0"(totalX), "1"(totalY), "2"(reached));
    if (scale <= 0) {
        register int32_t lower __asm__("$3") = -maxError;
        if (maxError < 0)
            goto within;
        comparison = totalX < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalX;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = totalY < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalY;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = totalZ < lower;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
        comparison = maxError < totalZ;
        __asm__ ("" : "=r"(comparison) : "0"(comparison));
        if (comparison)
            goto check_path;
within:
        reached = 1;
    }
check_path:
    {
        uint8_t active = SF2Mission_TrainAtNode(object, pathMode, pathSelector);
        __asm__ ("" : : "m"(((int32_t *)scratch.total)[2]));
        if (!active && !pathDone)
            return 0;
    }
    if ((uint8_t)SF2Mission_TrainReachedLimit(object) != 0) {
        comparison = (uint8_t)reached;
        __asm__ ("" : : "r"(comparison));
        if (comparison != 0)
            return 1;
    }
    return 0;
#undef COPY_WORDS
#undef DATA_WORD
#undef OBJECT_DATA
}

uint8_t SF2Mission_TrainHeliSteer(uint8_t *obj, int32_t mode, int32_t selector,
                                  int32_t tolerance, int32_t limit, int32_t gain,
                                  int32_t damping, int32_t tilt, int32_t turn,
                                  int32_t rotationDrag, int32_t *bias, int32_t drag,
                                  int32_t *facing)
{
    extern int32_t SF2Mission_TrainHeliVelocity(uint8_t *, int32_t, int32_t, int32_t,
                                                int32_t, int32_t, int32_t, int32_t *);
    extern void PhysicsGobjTriggerRotation(uint8_t *, int32_t *, int32_t *, int32_t);
    extern uint8_t EGSGeometryFIX_PointProjectOnPlaneAlongY(void *, void *, void *);
    extern SfSpPlane trainZeroPlane;
    SfSpVec change;
    SfSpVec motion;
    SfSpVec correction;
    SfSpVec right;
    SfSpVec up;
    SfSpVec forward;
    SfSpVec direction;
    SfSpMatrix m;
    int16_t *src;
    uint8_t done;
    register int32_t x __asm__("$2");
    register int32_t z __asm__("$3");
    register int32_t sum __asm__("$4");
    int32_t diff, half, quarter;

    (*(uint8_t **)(obj + 12))[257] = 7;
    motion = *(SfSpVec *)(*(uint8_t **)(obj + 12) + 32);
    if (bias) {
        motion.x -= bias[0];
        motion.y -= bias[1];
        motion.z -= bias[2];
    }
    correction.x = EGSMathFIXMul(motion.x, -drag);
    correction.y = EGSMathFIXMul(motion.y, -drag);
    correction.z = EGSMathFIXMul(motion.z, -drag);
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += correction.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += correction.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += correction.z;

    done = SF2Mission_TrainHeliVelocity(obj, mode, selector, tolerance, limit, gain, damping, &change.x);

    /* Convert the frame basis to movement coordinates by reversing Y. */
    src = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
    m.m[0][0] = src[0];
    m.m[0][1] = -src[1];
    m.m[0][2] = src[2];
    m.m[1][0] = -src[3];
    m.m[1][1] = src[4];
    m.m[1][2] = -src[5];
    m.m[2][0] = src[6];
    m.m[2][1] = -src[7];
    m.m[2][2] = src[8];
    right.x = m.m[0][0];
    right.y = m.m[1][0];
    right.z = m.m[2][0];
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    forward.x = m.m[0][2];
    forward.y = m.m[1][2];
    forward.z = m.m[2][2];
    GTEMath_VectorNormal((uint32_t *)&change, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &up.x, &direction.x, tilt);

    /* With no explicit heading, turn only above the fuzzy XZ speed threshold. */
    if (!facing) {
        x = motion.x;
        z = motion.z;
        if (x < 0)
            x = -x;
        if (z < 0)
            z = -z;
        __asm__("" : "=r"(x), "=r"(z) : "0"(x), "1"(z));
        sum = x + z;
        diff = x - z;
        half = sum >> 1;
        quarter = sum >> 2;
        if (diff < 0)
            diff = z - x;
        if (diff < half)
            sum -= quarter;
        else if (half + quarter >= diff)
            sum -= sum >> 3;
        if (sum <= 0xccc0)
            goto dampen;
    }
    if (facing) {
        direction = *(SfSpVec *)facing;
    } else {
        SfSpPlane plane;
        int32_t y;
        __builtin_memcpy(&plane, &trainZeroPlane, sizeof(plane));
        plane.normal = up;
        EGSGeometryFIX_PointProjectOnPlaneAlongY(&motion, &plane, &y);
        direction.x = motion.x;
        direction.y = y;
        direction.z = motion.z;
    }
    GTEMath_VectorNormal((uint32_t *)&direction, (uint32_t *)&direction);
    PhysicsGobjTriggerRotation(obj, &forward.x, &direction.x, turn);
dampen:
    PhysicsGobjDampenRotation(obj, rotationDrag);
    return done;
}

int32_t SF2Mission_TrainCyclePhase(int32_t tick, int32_t period)
{
    return ((tick % period) * 4096) / period;
}

int32_t SF2Mission_TrainScale(int32_t amplitude, int32_t factor)
{
    return (amplitude * factor) / 4096;
}

int32_t SF2Mission_TrainOscillation(int32_t amplitude, int32_t tick, int32_t period)
{
    extern int32_t rsin(int32_t phase);
    extern int32_t SF2Mission_TrainScale(int32_t, int32_t);
    extern int32_t SF2Mission_TrainCyclePhase(int32_t, int32_t);

    return SF2Mission_TrainScale(amplitude, rsin(SF2Mission_TrainCyclePhase(tick, period)));
}

void SF2Mission_TrainApplyOscillation(uint8_t *object, int32_t amplitude, int32_t periodX, int32_t periodY, int32_t periodZ)
{
    typedef struct { int32_t x, y, z, pad; } TrainVector;
    extern int32_t SF2Mission_TrainOscillation(int32_t, int32_t, int32_t);
    extern int32_t trainTick;
    TrainVector offset;
    TrainVector wave;

    memset(&wave, 0, sizeof(wave));
    wave.x = SF2Mission_TrainOscillation(amplitude, trainTick, periodX);
    wave.y = SF2Mission_TrainOscillation(amplitude, trainTick, periodY);
    wave.z = SF2Mission_TrainOscillation(amplitude, trainTick, periodZ);
    offset = wave;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x70) += offset.x;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x74) += offset.y;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x78) += offset.z;
}
