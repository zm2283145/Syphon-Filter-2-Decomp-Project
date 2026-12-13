#include "sf/recovered.h"

int32_t OBJ_HELI_0EA4(uint8_t *gobj, int32_t mode, int32_t selector, int32_t tolerance,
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
        volatile uint8_t active;
        uint8_t unused89[7];
    } scratch;
    extern uint8_t OBJ_HELI_0D8C(uint8_t *, int32_t, int32_t);
    extern void OBJ_HELI_0E54(uint8_t *, SfOffset4 *);
    extern uint8_t OBJ_HELI_08CC(uint8_t *, int32_t, int32_t);
    extern int32_t OBJ_HELI_0E84(uint8_t *);
    register uint8_t *object __asm__("$19") = gobj;
    register int32_t pathMode __asm__("$22") = mode;
    register int32_t maxError __asm__("$20");
    register int32_t maxChange __asm__("$21");
    register int32_t scale __asm__("$16");
    register int32_t resist __asm__("$17");
    register int32_t *delta __asm__("$18") = change;
    register uint8_t *firstObject __asm__("$4") = gobj;
    register int32_t firstSelector __asm__("$6") = selector;
    int32_t pathSelector;
    register int32_t reached __asm__("$18");
    register int32_t totalX __asm__("$6");
    register int32_t totalY __asm__("$5");
    register int32_t totalZ __asm__("$4");
    register int32_t comparison __asm__("$2");
    int32_t dz;

#define OBJECT_DATA() (*(uint8_t *volatile *)(object + 12))
#define DATA_WORD(offset) (*(int32_t *)(OBJECT_DATA() + (offset)))
#define COPY_WORDS(output, pointer) (*(SfOffset4 *)(output) = *(const SfOffset4 *)(pointer))
    /* Keep the selector in a2 until the first call's delay slot; GCC saves s8 before binding the tolerance. */
    __asm__ ("" : : "r"(firstSelector) : "$30", "$20");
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
    *(uint8_t *)&scratch.active = OBJ_HELI_0D8C(firstObject, mode, firstSelector);
    OBJ_HELI_0E54(object, &scratch.target);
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
        uint8_t active = OBJ_HELI_08CC(object, pathMode, pathSelector);
        __asm__ ("" : : "m"(((int32_t *)scratch.total)[2]));
        if (!active && !scratch.active)
            return 0;
    }
    if ((uint8_t)OBJ_HELI_0E84(object) != 0) {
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
