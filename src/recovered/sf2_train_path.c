#include "sf/recovered.h"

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
