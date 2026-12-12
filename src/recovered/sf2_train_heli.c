#include "sf/recovered.h"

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
