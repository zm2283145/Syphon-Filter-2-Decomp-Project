#include "sf/recovered.h"

void GameCameraGetDirectionToTarget(uint8_t *camera, int32_t *direction)
{
    extern void GameCameraGetTargetPosition(uint8_t *camera, int32_t *position);
    int32_t from[4];
    int32_t to[4];

    *(SfOffset4 *)from = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 144);
    from[0] += *(int32_t *)(camera + 0x129c);
    from[1] += *(int32_t *)(camera + 0x12a0);
    from[2] += *(int32_t *)(camera + 0x12a4);
    if (!camera[0x129a] && (*(int32_t *)(camera + 308) != 6 || !camera[312])) {
        GameCameraGetTargetPosition(camera, to);
    } else {
        *(SfOffset4 *)to = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 4);
        to[0] += *(int32_t *)(camera + 0x129c);
        to[1] += *(int32_t *)(camera + 0x12a0);
        to[2] += *(int32_t *)(camera + 0x12a4);
    }
    direction[0] = from[0] - to[0];
    direction[1] = from[1] - to[1];
    direction[2] = from[2] - to[2];
}

/* Blend the target offsets and clamp the wrapped pitch and yaw for the active camera mode. */
void iGameCameraKeepTargetInView(uint8_t *input_camera, SfOffset4 *input_rotation)
{
#define READ32(base, offset) (*(int32_t *)((base) + (offset)))
#define READ_PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define BIAS_LIMIT(shift) do {                                 \
    __asm__("" : "=r"(limit) : "0"(limit));                     \
    if (limit >= 0)                                            \
        rounded = limit;                                       \
    else                                                       \
        rounded = limit + ((1 << (shift)) - 1);                 \
    __asm__("" : "=r"(rounded) : "0"(rounded));                 \
} while (0)
#define SYMMETRIC_LIMIT(shift) do {                             \
    register int32_t limit __asm__("$4") = limits[0];           \
    register int32_t rounded __asm__("$2");                     \
    BIAS_LIMIT(shift);                                         \
    maximum = rounded >> (shift);                              \
    rounded = -limit;                                          \
    __asm__("" : "=r"(rounded) : "0"(rounded), "r"(maximum));   \
    minimum = rounded >> (shift);                              \
    if (rounded < 0) {                                         \
        __asm__("" : : "r"(minimum));                           \
        rounded += (1 << (shift)) - 1;                          \
        __asm__("" : "=r"(rounded) : "0"(rounded));             \
        minimum = rounded >> (shift);                          \
    }                                                          \
} while (0)
#define WRAP_DELTA(output, value) do {                         \
    register int32_t difference __asm__("$2") = (value);      \
    register int32_t angle_delta __asm__("$3");               \
    __asm__("" : "=r"(difference) : "0"(difference));         \
    angle_delta = difference & 0xfff;                         \
    __asm__("" : "=r"(angle_delta) : "0"(angle_delta));        \
    (output) = angle_delta;                                   \
    if (angle_delta > 2048) {                                 \
        register int32_t wrapped __asm__("$2");               \
        __asm__("" : : "m"(output));                          \
        wrapped = angle_delta - 4096;                         \
        __asm__("" : "=r"(wrapped) : "0"(wrapped));            \
        (output) = wrapped;                                   \
    }                                                         \
    __asm__("" : "=m"(output) : "m"(output));                  \
} while (0)
#define TARGET_HAS_UNBLOCKED_ACTION(result, default_action, use_action) do { \
    register uint8_t *actor __asm__("$4");                     \
    register uint8_t *other __asm__("$4");                     \
    register uint8_t *status __asm__("$3");                    \
    register uint32_t raw_tagged __asm__("$2");                \
    register uint32_t tagged __asm__("$5");                    \
    register uint32_t bit __asm__("$4");                       \
    register uint32_t *mask __asm__("$5");                     \
    register int32_t word_index __asm__("$2");                 \
    register uint32_t bit_mask __asm__("$3");                   \
    register uint32_t mask_word __asm__("$2");                 \
    register int32_t action __asm__("$6");                     \
    register int32_t *other_status __asm__("$2");              \
    __asm__ volatile("lw %0,%1\n\tnop" : "=r"(actor) : "m"(READ_PTR(camera, 0xdc))); \
    action = 0;                                               \
    if (!actor)                                               \
        goto default_action;                                  \
    status = READ_PTR(actor, 0x14);                            \
    if (!status || *(int16_t *)status < 0 ||                   \
        !(READ32(status, 0) & 0x20000))                        \
        goto use_action;                                      \
    raw_tagged = READ32(actor, 0x10);                         \
    __asm__("" : "=r"(raw_tagged) : "0"(raw_tagged));           \
    tagged = raw_tagged;                                       \
    if (!raw_tagged)                                          \
        goto default_action;                                  \
    bit = 1;                                                  \
    if (tagged & 3) {                                         \
        register int32_t low_bits __asm__("$2") = tagged & 3;    \
        __asm__("" : "=r"(low_bits) : "0"(low_bits));           \
        low_bits <<= 3;                                       \
        __asm__("" : "=r"(low_bits) : "0"(low_bits));          \
        bit = low_bits + 1;                                   \
        tagged &= ~3U;                                        \
    }                                                         \
    __asm__("" : "=r"(bit), "=r"(tagged) : "0"(bit), "1"(tagged)); \
    mask = (uint32_t *)(uintptr_t)tagged;                       \
    word_index = (int32_t)bit >> 5;                             \
    bit &= 31;                                                \
    __asm__("" : "=r"(word_index), "=r"(bit) : "0"(word_index), "1"(bit)); \
    bit_mask = 1;                                              \
    __asm__("" : "=r"(bit_mask) : "0"(bit_mask));                \
    mask_word = mask[word_index];                             \
    __asm__("" : "=r"(mask_word) : "0"(mask_word), "r"(bit_mask)); \
    __asm__("sllv %0,%0,%1" : "=r"(bit_mask) : "r"(bit), "0"(bit_mask)); \
    if (!(mask_word & bit_mask))                               \
        goto default_action;                                  \
    other = READ_PTR(camera, 0xe0);                            \
    __asm__("" : "=r"(other) : "0"(other));                     \
    if (!other)                                              \
        goto default_action;                                  \
    if (other[0x26] != 2 && !gMultiPlayerFlag)                  \
        goto use_action;                                      \
    other_status = (int32_t *)READ_PTR(other, 0x14);            \
    __asm__("" : "=r"(other_status) : "0"(other_status));       \
    raw_tagged = *other_status;                                \
    __asm__("" : "=r"(raw_tagged) : "0"(raw_tagged));           \
    raw_tagged &= 0x400000;                                    \
    __asm__("" : "=r"(raw_tagged) : "0"(raw_tagged));           \
    if (raw_tagged)                                           \
        goto use_action;                                      \
    action = 1;                                               \
    __asm__("" : "=r"(action) : "0"(action));                  \
default_action:                                               \
    __asm__("" : "=r"(action) : "0"(action));                  \
use_action:                                                   \
    (result) = action;                                        \
    __asm__("" : "=r"(result) : "0"(result));                  \
} while (0)
    extern uint8_t gMultiPlayerFlag;
    register uint8_t *camera __asm__("$7") = input_camera;
    register SfOffset4 *rotation __asm__("$12") = input_rotation;
    int32_t base[4];
    int32_t delta[4];
    int32_t result[4];
    int32_t start[4];
    int32_t smooth[4];
    int32_t limits[2];
    uint8_t *settings;
    int32_t mode;
    register int32_t vertical __asm__("$5");
    register int32_t maximum __asm__("$5");
    register int32_t minimum __asm__("$4");
    register int32_t upper_shift __asm__("$11");
    register int32_t lower_shift __asm__("$10");
    register int32_t vertical_shift __asm__("$9");
    register int32_t unblocked __asm__("$2");
    register int32_t multiplayer __asm__("$2");

    __asm__("" : "=r"(camera), "=r"(rotation) : "0"(camera), "1"(rotation));
    *(SfOffset4 *)result = *rotation;
    __asm__ volatile("" : "=m"(result[0]), "=m"(result[1]), "=m"(result[2]), "=m"(result[3])
                     : "m"(result[0]), "m"(result[1]), "m"(result[2]), "m"(result[3]));
    upper_shift = 0;
    lower_shift = 0;
    __asm__("" : "=r"(upper_shift), "=r"(lower_shift) : "0"(upper_shift), "1"(lower_shift));
    /* Leave the R3000 load delay clear so the branch can initialize the shift. */
    __asm__ volatile("lbu %0,%1\n\tnop" : "=r"(multiplayer) : "m"(gMultiPlayerFlag));
    vertical_shift = 0;
    if (multiplayer) {
        register uint8_t *layout __asm__("$2") = READ_PTR(READ_PTR(camera, 0), 12);
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        __asm__("" : "=r"(layout) : "0"(layout));
        first = *(int16_t *)(layout + 4);
        __asm__("" : "=r"(first) : "0"(first));
        second = *(int16_t *)(layout + 6);
        __asm__("" : "=r"(second) : "0"(second));
        if (second < first) {
            upper_shift = 5;
            lower_shift = 1;
        } else {
            vertical_shift = 1;
        }
    }

    settings = READ_PTR(camera, 0xa4);
    if (READ32(settings, 0x8e0) == 0)
        base[0] = READ32(settings, 0x918);
    else
        *(SfOffset4 *)base = *(SfOffset4 *)(settings + 0x918);
    settings = READ_PTR(camera, 0xa4);
    if (READ32(settings, 0x8e0) == 0)
        start[0] = READ32(settings, 0x8e8);
    else
        *(SfOffset4 *)start = *(SfOffset4 *)(settings + 0x8e8);
    {
        register int32_t x_base __asm__("$2") = base[0];
        register int32_t x0 __asm__("$4") = start[0];
        register int32_t y0 __asm__("$6") = start[1];
        register int32_t x __asm__("$5");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3") = base[2];
        register int32_t z0 __asm__("$8") = start[2];
        register int32_t x_result __asm__("$2");
        __asm__("" : "=r"(x_base) : "0"(x_base));
        __asm__("" : "=r"(x0), "=r"(y0), "=r"(z), "=r"(z0)
                : "0"(x0), "1"(y0), "2"(z), "3"(z0), "r"(x_base));
        x_base -= x0;
        __asm__("" : "=r"(x_base) : "0"(x_base));
        x = x_base;
        __asm__("" : "=r"(x) : "0"(x));
        z -= z0;
        y = base[1] - y0;
        smooth[0] = x;
        smooth[2] = z;
        __asm__ volatile("" : "=m"(smooth[0]), "=m"(smooth[2])
                         : "m"(smooth[0]), "m"(smooth[2]));
        smooth[1] = y;
        if (x < 0) {
            __asm__("" : : "m"(smooth[1]));
            x += 255;
        }
        x >>= 8;
        __asm__("" : : "m"(smooth[1]));
        smooth[0] = x;
        y /= 256;
        smooth[1] = y;
        z /= 256;
        smooth[2] = z;
        x0 += x;
        x = y0 + y;
        __asm__("lw %0,%1" : "=r"(x_result) : "m"(result[0]), "r"(x0), "r"(x));
        __asm__("" : "=r"(z0) : "0"(z0), "r"(x_result));
        y0 = z0 + z;
        __asm__("" : "=r"(x0), "=r"(x), "=r"(y0) : "0"(x0), "1"(x), "2"(y0));
        base[0] = x0;
        base[1] = x;
        base[2] = y0;
        WRAP_DELTA(delta[0], x_result - x0);
        WRAP_DELTA(delta[1], result[1] - x);
        WRAP_DELTA(delta[2], result[2] - y0);
    }

    settings = READ_PTR(camera, 0xa4);
    if (READ32(settings, 4) == 0)
        limits[0] = READ32(settings, 0x3c);
    else {
        register int32_t *incoming_area __asm__("$29");
        register int32_t first __asm__("$2") = READ32(settings, 0x3c);
        register int32_t second __asm__("$3") = READ32(settings, 0x40);
        register int32_t third __asm__("$4") = READ32(settings, 0x44);
        register int32_t fourth __asm__("$5") = READ32(settings, 0x48);
        __asm__("" : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth), "=r"(incoming_area)
                : "0"(first), "1"(second), "2"(third), "3"(fourth));
        limits[0] = first;
        limits[1] = second;
        incoming_area[22] = third;
        incoming_area[23] = fourth;
        __asm__ volatile("" : "=m"(limits[0]), "=m"(limits[1])
                         : "m"(limits[0]), "m"(limits[1]));
    }

    mode = READ32(camera, 0x134);
    if (mode == 17)
        vertical = 0;
    else if (mode == 15) {
        register int32_t reciprocal __asm__("$4");
        register int32_t limit __asm__("$3");
        register int32_t scaled __asm__("$2");
        register int32_t high __asm__("$13");
        register int32_t quotient __asm__("$3");
        __asm__("lui %0,0x51eb" : "=r"(reciprocal));
        __asm__("lw %0,%1" : "=r"(limit) : "m"(limits[0]), "r"(reciprocal));
        __asm__("ori %0,%0,0x851f" : "=r"(reciprocal) : "0"(reciprocal), "r"(limit));
        scaled = (limit << 3) - limit;
        __asm__("" : "=r"(scaled) : "0"(scaled), "r"(reciprocal));
        __asm__("mult %0,%2\n\tsra %0,%0,31\n\tmfhi %1"
                : "=r"(scaled), "=r"(high) : "r"(reciprocal), "0"(scaled));
        quotient = high >> 4;
        __asm__("" : "=r"(quotient) : "0"(quotient));
        vertical = quotient - scaled;
    } else if (mode == 3 || mode == 7) {
        register int32_t angle_limit __asm__("$3");
        register int32_t numerator __asm__("$2");
        TARGET_HAS_UNBLOCKED_ACTION(unblocked, vertical_default, vertical_action);
        vertical = 0;
        if (!unblocked) {
            angle_limit = limits[0];
            __asm__("" : "=r"(angle_limit) : "0"(angle_limit));
            numerator = (angle_limit << 1) + angle_limit;
            __asm__("" : "=r"(numerator) : "0"(numerator));
            vertical = numerator >> 3;
            if (numerator < 0) {
                __asm__("" : : "r"(vertical));
                numerator += 7;
                __asm__("" : "=r"(numerator) : "0"(numerator));
                vertical = numerator >> 3;
            }
        }
    } else if (mode == 6 && !camera[0x129a] && !camera[0x138]) {
        register int32_t numerator __asm__("$2") = limits[0];
        __asm__("" : "=r"(numerator) : "0"(numerator));
        vertical = numerator >> 2;
        if (numerator < 0) {
            __asm__("" : : "r"(vertical));
            numerator += 3;
            __asm__("" : "=r"(numerator) : "0"(numerator));
            vertical = numerator >> 2;
        }
    } else
        vertical = 0;
    {
        register int32_t angle_delta __asm__("$3") = delta[1];
        __asm__("" : "=r"(angle_delta), "=r"(vertical) : "0"(angle_delta), "1"(vertical));
        vertical >>= vertical_shift;
        if (angle_delta >= vertical)
            result[1] = base[1] + (angle_delta - vertical);
        else if (angle_delta <= -vertical)
            result[1] = base[1] + (angle_delta + vertical);
        else
            result[1] = base[1];
    }

    mode = READ32(camera, 0x134);
    if (mode == 17 || mode == 15)
        goto zero_limits;
    {
        register int32_t mode7 __asm__("$2") = 7;
        __asm__("" : "=r"(mode7) : "0"(mode7));
        if (mode == mode7)
            goto default_limits;
        __asm__("" : : "r"(mode7));
    }
    if (mode == 6) {
        if (camera[0x129a] || camera[0x138])
            goto zero_limits;
        SYMMETRIC_LIMIT(3);
        goto apply_limits;
    }
    if (mode == 3) {
        register int32_t limit __asm__("$4");
        register int32_t rounded __asm__("$2");
        register int32_t negative __asm__("$3");
        TARGET_HAS_UNBLOCKED_ACTION(unblocked, horizontal_default, horizontal_action);
        if (unblocked)
            goto zero_limits;
        settings = READ_PTR(camera, 0xa4);
        if (READ32(settings, 0xa24) == 0)
            smooth[0] = READ32(settings, 0xa5c);
        else
            *(SfOffset4 *)smooth = *(SfOffset4 *)(settings + 0xa5c);
        limit = limits[0];
        BIAS_LIMIT(2);
        negative = -limit;
        __asm__("" : "=r"(negative) : "0"(negative), "r"(rounded));
        maximum = rounded >> 2;
        if (negative < 0) {
            __asm__("" : : "r"(maximum));
            negative += 3;
        }
        __asm__("" : "=r"(negative) : "0"(negative));
        minimum = negative >> 2;
        if (minimum < delta[0]) {
            if (base[0] >= smooth[0]) {
                maximum >>= lower_shift;
                goto apply_lower_limit;
            }
            maximum = minimum;
        }
        goto apply_limits;
    }
    if (mode == 13) {
zero_limits:
        maximum = 0;
        minimum = 0;
        goto apply_limits;
    }
default_limits:
    SYMMETRIC_LIMIT(2);
apply_limits:
    __asm__("" : "=r"(maximum), "=r"(minimum) : "0"(maximum), "1"(minimum));
    maximum >>= lower_shift;
apply_lower_limit:
    minimum >>= upper_shift;
    if (delta[0] >= maximum) {
        register int32_t base_angle __asm__("$2") = base[0];
        register int32_t difference __asm__("$3");
        __asm__("" : "=r"(base_angle) : "0"(base_angle));
        difference = delta[0] - maximum;
        __asm__("" : "=r"(difference) : "0"(difference), "r"(base_angle));
        result[0] = base_angle + difference;
    } else if (delta[0] <= minimum) {
        register int32_t difference __asm__("$3") = delta[0] - minimum;
        __asm__("" : "=r"(difference) : "0"(difference));
        result[0] = base[0] + difference;
    } else
        result[0] = base[0];
    *rotation = *(SfOffset4 *)result;
#undef TARGET_HAS_UNBLOCKED_ACTION
#undef WRAP_DELTA
#undef SYMMETRIC_LIMIT
#undef BIAS_LIMIT
#undef READ_PTR
#undef READ32
}

/* Claude MAIN matcher round 12: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraUpdateTargetCircleAngle: circle camtroller target angle: with a watch gobj, mode 0 takes the scripted angle parameter (+2328, scalar or vector per +2272) with the circle offset (+2604) as yaw and up (1, 1, 0); when lead and watch are the same object, converts its rotation matrix (odd elements negated for the y-down frame) to angles plus the circle offset, up (1, 1, 1); otherwise aims along the direction to the target (ratan2 yaw, XZ-plane pitch) through func_80033410, up (1, 1, 0). Without a watch gobj, mode slots of kind 4 (camera +3684 + mode * 60) take the lead matrix angles and kind 7 the scripted angle raised by 34 with the circle offset; other kinds leave the target unchanged. Sets the target angle, up vector and the mode's circle slot (+2268) through CameraSetTarget. The mode-slot kind is read as an array member of the camera block, which gives retail's address operand order */
void iGameCameraUpdateTargetCircleAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern struct v4 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    extern void EGSGeometry_RotationMatrixToAngleYXZ(Mat *m, struct v4 *a);
    typedef struct { int32_t kind; int32_t pad[14]; } CamSlot;
    typedef struct { uint8_t pad[3684]; CamSlot slots[8]; } CamBlock;
    struct v4 dir;
    struct v4 ang = sf_iGameCameraUpdateTargetOffset_default_8010940c;
    struct v4 up = sf_iGameCameraUpdateTargetOffset_default_8010940c;
    struct v4 off;
    Mat m;
    struct v4 off2;
    Mat m2;
    uint8_t *mode;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    int32_t kind;

    if (watch != 0) {
        if (*(int32_t *)(cam + 308) == 0) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            ang.x = off.x;
        } else if (lead == watch) {
            m.m[0][0] = ((int16_t *)lead)[0];
            m.m[0][1] = -((int16_t *)lead)[1];
            m.m[0][2] = ((int16_t *)lead)[2];
            m.m[1][0] = -((int16_t *)lead)[3];
            m.m[1][1] = ((int16_t *)lead)[4];
            m.m[1][2] = -((int16_t *)lead)[5];
            m.m[2][0] = ((int16_t *)lead)[6];
            m.m[2][1] = -((int16_t *)lead)[7];
            m.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off2.x = *(int32_t *)(mode + 2604);
            else
                off2 = *(struct v4 *)(mode + 2604);
            ang.x += off2.x;
        } else {
            GameCameraGetDirectionToTarget(cam, &dir);
            ang.y = ratan2(dir.x, dir.z);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &ang);
            ang.z = 0;
            func_80033410(cam, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 0;
        }
    } else {
        kind = ((CamBlock *)cam)->slots[*(int32_t *)(cam + 308)].kind;
        if (kind == 4) {
            m2.m[0][0] = ((int16_t *)lead)[0];
            m2.m[0][1] = -((int16_t *)lead)[1];
            m2.m[0][2] = ((int16_t *)lead)[2];
            m2.m[1][0] = -((int16_t *)lead)[3];
            m2.m[1][1] = ((int16_t *)lead)[4];
            m2.m[1][2] = -((int16_t *)lead)[5];
            m2.m[2][0] = ((int16_t *)lead)[6];
            m2.m[2][1] = -((int16_t *)lead)[7];
            m2.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m2, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
        } else if (kind == 7) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            ang.y += 34;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            ang.x = off.x;
        } else
            return;
    }
    *(struct v4 *)(cam + 176) = ang;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 2268, cam + 168);
}

void iGameCameraUpdateTargetOffset(void)
{
    typedef struct SfCameraOffset16 { int word[4]; } SfCameraOffset16;
    extern SfCameraOffset16 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    SfCameraOffset16 offsets[7];
    offsets[1] = sf_iGameCameraUpdateTargetOffset_default_8010940c;
}

/* Bulk sweep round 29: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraUpdateTargetBasePosition: Rotates the camera target offset by the target object orientation and updates the camera target base position. */
static inline void sfRot(int32_t *rr, int16_t *mm) { struct { int16_t x, y, z, pad; } sv, t; extern void RotMatrixYXZ(); memset(&t, 0, 8); t.x = rr[0]; t.y = rr[1]; t.z = rr[2]; sv = t; RotMatrixYXZ(&sv, mm); } static inline void sfAxis(int32_t *rr, int32_t *out) { struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } m; sfRot(rr, &m.m[0][0]); out[0] = m.m[0][2]; out[1] = m.m[1][2]; out[2] = m.m[2][2]; } void iGameCameraUpdateTargetBasePosition(uint8_t *cam)
{
    typedef struct SfGcVec { int32_t x, y, z, pad; } SfGcVec;
    typedef struct SfGcMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcMatrix;
    extern SfGcVec D_8010940C;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSMath_VectorModulus(SfGcVec *v, int32_t *len);
    extern void sfNormal(SfGcVec *in, SfGcVec *out) __asm__("GTEMath_VectorNormal");
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    SfGcVec base;
    SfGcVec rot;
    SfGcVec axis;
    SfGcVec off;
    SfGcVec res;
    SfGcVec up = D_8010940C;
    uint8_t *gobj;
    int32_t zoom;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.x = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(SfGcVec *)(gobj + 2280);
    }
    sfAxis(&rot.x, &axis.x);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 1948) == 0) {
        zoom = *(int32_t *)(gobj + 1956);
    } else {
        *(SfGcVec *)&zoom = *(SfGcVec *)(gobj + 1956);
    }
    off.x = EGSMathFIXMul(axis.x, zoom);
    off.y = EGSMathFIXMul(axis.y, zoom);
    off.z = EGSMathFIXMul(axis.z, zoom);
    base = *(SfGcVec *)(*(uint8_t **)(cam + 156) + 4);
    base.x += *(int32_t *)(cam + 0x129c);
    base.y += *(int32_t *)(cam + 0x12a0);
    base.z += *(int32_t *)(cam + 0x12a4);
    res.x = base.x - off.x;
    res.y = base.y - off.y;
    res.z = base.z - off.z;
    if (*(int32_t *)(cam + 0x134) == 1) {
        SfGcVec tgt;
        SfGcVec diff;
        int32_t len;
        gobj = *(uint8_t **)(cam + 164);
        if (*(int32_t *)(gobj + 328) == 0) {
            tgt.x = *(int32_t *)(gobj + 384);
        } else {
            tgt = *(SfGcVec *)(gobj + 384);
        }
        diff.x = tgt.x - res.x;
        diff.y = tgt.y - res.y;
        diff.z = tgt.z - res.z;
        EGSMath_VectorModulus(&diff, &len);
        if (len > 16) {
            sfNormal(&diff, &diff);
            diff.x = EGSMathFIXMul(diff.x, 16);
            diff.y = EGSMathFIXMul(diff.y, 16);
            diff.z = EGSMathFIXMul(diff.z, 16);
            res.x += diff.x;
            res.y += diff.y;
            res.z += diff.z;
        } else {
            res = tgt;
        }
    }
    up.x = 1;
    up.y = 1;
    up.z = 1;
    *(SfGcVec *)(cam + 176) = res;
    *(SfGcVec *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 324, cam + 168);
}

void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam)
{
    struct v4 { int32_t v[4]; };
    extern struct v4 sf_game_camera_look_at_up_8010941c;
    extern void EGSGeometry_VectorRotateYXZ(struct v4 *in, struct v4 *rot, struct v4 *out);
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 pos;
    struct v4 rot;
    struct v4 off;
    struct v4 sum;
    struct v4 up = sf_game_camera_look_at_up_8010941c;
    uint8_t *gobj;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.v[0] = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(struct v4 *)(gobj + 2280);
    }
    off.v[0] = 0;
    off.v[1] = 0;
    off.v[2] = 704;
    EGSGeometry_VectorRotateYXZ(&off, &rot, &off);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 328) == 0) {
        pos.v[0] = *(int32_t *)(gobj + 384);
    } else {
        pos = *(struct v4 *)(gobj + 384);
    }
    sum.v[0] = pos.v[0] + off.v[0];
    sum.v[1] = pos.v[1] + off.v[1];
    sum.v[2] = pos.v[2] + off.v[2];
    *(struct v4 *)(cam + 176) = sum;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 972, cam + 168);
}

/* Bulk sweep round 37: nineteen MAIN routines with SYPHON.MAP names: fourteen ports of matched SF3
 * (Syphon Filter 3) source re-targeted to SF2 (structure offsets, globals and callee names checked
 * against SF2 retail), plus five routines written fresh from the SF2 disassembly: NPCPointIQ,
 * CAMERAObjDispatch, GTELOSLoop (using the matched SF1 routine as a skeleton), ParticleStart and
 * NPCPutFireOnNPCMove.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. File-scope types, macros and
 * asm-label aliases carry per-routine prefixes so the bodies share one translation unit; each
 * routine's macros are #undef'd after its body. */

/* ===== iGameCameraCut (SF2 0x800344AC) ===== */
/* SF3 MAIN 0x80034FCC (1324 bytes). iGameCameraCut: SF2 prototype SYPHON.MAP name (SF2 0x800340B8).
 * Snaps every camera move channel to its target and rebuilds the target offsets, base position and look-at
 * point. Fresh C from the SF3 disassembly; callees bound by address. Ported to SF2; rebuilds byte-exact against SF2 retail. */
extern void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam); extern void iGameCameraUpdateTargetCircleAngle(uint8_t *cam); extern void iGameCameraUpdateTargetOffset(uint8_t *cam); extern void iGameCameraCalculateWorldRelativeOffset(uint8_t *cam); extern void iGameCameraUpdateTargetBasePosition(uint8_t *cam); extern void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam); void iGameCameraCut(uint8_t *cam)
{
    typedef struct {
        SfCameraMoveChannel channel[9];
    } Info;
    SfOffset4 worldOffset, circle, offset, offsetAngle, lookAt;
    SfOffset4 mask;
    int32_t angle, distance;
    /* authored helper name: the channel target is copied through an inline getter that
     * always copies four words for vector channels, even into scalar destinations. */
    inline void iGetTarget(SfCameraMoveChannel *t, SfOffset4 *p)
    {
        if (t->word_04 == 0) {
            p->word[0] = ((SfOffset4 *)t->unknown_3c)->word[0];
        } else {
            *p = *(SfOffset4 *)t->unknown_3c;
        }
    }
    inline void iReset(uint8_t *c, int k)
    {
        SfCameraMoveChannel *t = &(*(Info **)(c + 0xA4))->channel[k];
        CameraSetMoveValue(&t->value_0c, 0, t->word_04, (SfCameraMoveScratch *)(c + 0xA8));
        t->state_1c.word[0] = 0;
        t->state_1c.word[1] = 0;
        t->state_1c.word[2] = 0;
        t->state_2c.word[0] = 0;
        t->state_2c.word[1] = 0;
        t->state_2c.word[2] = 0;
    }

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[6], (SfOffset4 *)&angle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = angle;
    iReset(cam, 6);
    iGameCameraUpdateTargetOffsetAngle(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[8], &offsetAngle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offsetAngle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 8);
    iGameCameraUpdateTargetCircleAngle(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[7], &offset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 7);
    iGameCameraUpdateTargetOffset(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[2], &circle);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = circle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 2);
    iGameCameraCalculateWorldRelativeOffset(cam);
    iGameCameraUpdateTargetBasePosition(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[1], &worldOffset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = worldOffset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 1);
    iGameCameraUpdateTargetLookAtPoint(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[3], &lookAt);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = lookAt;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 3);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[0], (SfOffset4 *)&distance);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = distance;
    iReset(cam, 0);
}

void iGameCameraNoCut(int camera)
{
    extern void iGameCameraUpdateTargetOffsetAngle(int);
    extern void iGameCameraUpdateTargetCircleAngle(int);
    extern void iGameCameraUpdateTargetOffset(int);
    extern void iGameCameraCalculateWorldRelativeOffset(int);
    extern void iGameCameraUpdateTargetBasePosition(int);
    extern void iGameCameraUpdateTargetLookAtPoint(int);
    iGameCameraUpdateTargetOffsetAngle(camera);
    iGameCameraUpdateTargetCircleAngle(camera);
    iGameCameraUpdateTargetOffset(camera);
    iGameCameraCalculateWorldRelativeOffset(camera);
    iGameCameraUpdateTargetBasePosition(camera);
    iGameCameraUpdateTargetLookAtPoint(camera);
}

int iGameCameraModeUpdateTargets(uint8_t *cam)
{
    typedef struct { int32_t w[4]; } Vec4;
    typedef struct {
        int32_t value;
        int32_t *valuePtr;
        Vec4 vec;
        int32_t *vecPtr;
        Vec4 mask;
    } MoveInfo;
    typedef struct { Vec4 vec; Vec4 mask; } Target;
    Target t;
    extern void iGameCameraCut(uint8_t *cam);
    extern void iGameCameraNoCut(uint8_t *cam);
    extern void iGameCameraUpdateTargetCollisionOffset(uint8_t *cam);
    extern int32_t CameraSetMoveValue(void *value, void *aux, uint32_t word, MoveInfo *move);
    uint8_t *info;
    MoveInfo *move;
    /* authored helper name: the original reads the primary frame's target through an inline helper
     * that fills the caller's Target by pointer (that is what forces the reload of cam+164 below). */
    inline void iGetTarget(uint8_t *c, Target *p)
    {
        uint8_t *f = *(uint8_t **)(c + 164);
        if (*(int32_t *)(f + 1300) == 0) {
            p->vec.w[0] = *(int32_t *)(f + 1356);
        } else {
            p->vec = *(Vec4 *)(f + 1356);
        }
    }

    if (cam[4762] != 0) {
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraCut, cam);
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
        iGetTarget(cam, &t);
        t.mask.w[0] = 1;
        t.mask.w[1] = 1;
        t.mask.w[2] = 1;
        move = (MoveInfo *)(cam + 168);
        move->vec = t.vec;
        move->mask = t.mask;
        info = *(uint8_t **)(cam + 164);
        CameraSetMoveValue(info + 1308, 0, *(uint32_t *)(info + 1300), (MoveInfo *)(cam + 168));
        *(int32_t *)(info + 1324) = 0;
        *(int32_t *)(info + 1328) = 0;
        *(int32_t *)(info + 1332) = 0;
        *(int32_t *)(info + 1340) = 0;
        *(int32_t *)(info + 1344) = 0;
        *(int32_t *)(info + 1348) = 0;
    } else {
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraNoCut, cam);
        SF_SCRATCHPAD_ASM_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
    }
    if (*(int32_t *)(cam + 5276) != 0) {
        if (*(int32_t *)(cam + 5276) > 0)
            *(int32_t *)(cam + 5276) -= 1;
    }
    cam[4763] = cam[4762];
    cam[4762] = 0;
    cam[312] = 0;
    return 1;
}

/* iGameCameraUpdateShake: offsets the camera frame position by the current shake displacement (camera +5260..+5268; the frame stores y negated) - written straight into a root frame (+32 == NULL), else through EGSFrameSetPosition. The position is passed through a pointer local, which gives the retail argument order and register choice */
void iGameCameraUpdateShake(uint8_t *camera)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    SfVector pos;
    uint8_t *frame = **(uint8_t ***)camera;
    SfVector *pp = &pos;

    pos.vx = *(int32_t *)(frame + 20);
    pos.vy = *(int32_t *)(frame + 24);
    pos.vz = *(int32_t *)(frame + 28);
    pos.vy = -pos.vy;
    pos.vx += *(int32_t *)(camera + 5260);
    pos.vy += *(int32_t *)(camera + 5264);
    pos.vz += *(int32_t *)(camera + 5268);
    {
        uint8_t *f = **(uint8_t ***)camera;
        if (*(int32_t *)(f + 32) == 0) {
            *(int32_t *)(f + 20) = pos.vx;
            *(int32_t *)(f + 24) = -pos.vy;
            *(int32_t *)(f + 28) = pos.vz;
        } else {
            EGSFrameSetPosition(f, 0, pp);
        }
    }
}

/* Accumulate active shakes, attenuate by distance and project onto the horizontal camera axes.
 * The frame matrix and pulse vectors occupy the same temporary storage. */
void GameCameraUpdateShakeBeforeDisplay(uint8_t *camera)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        short m[3][3];
        int x, y, z;
    } Frame;
    typedef struct {
        uint8_t active;
        int ticks, kind, x, y, z, pad;
        Frame *source;
    } Shake;
    typedef struct Node {
        Shake *data;
        struct Node *prev, *next;
    } Node;
    extern const Vec shakeZero;
    extern int PlayerGetJoystickFromGameCamera(void *);
    extern int rand(void);
    extern int EGSMath_VectorModulus(int *, int *);
    Vec position, sum = shakeZero, right, forward;
    union {
        Frame mat;
        struct {
            Vec pulse, original;
        } v;
    } scratch;
    Vec origin, delta, distance, original;
    int strength;
    int pad = *(uint8_t *)PlayerGetJoystickFromGameCamera(camera);
    uint8_t vibrate;
    Node *node, *next;
#define mtx scratch.mat.m
#define pulse scratch.v.pulse
#define old scratch.v.original
#define CLAMP_HIGH(v, c)                                                                                   \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) < r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define CLAMP_LOW(v, c)                                                                                    \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) > r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
#define KEEP(x, y)                                                                                         \
    if (!(x))                                                                                              \
    (x) = SIGN(y)
#define SCALE(dst, src, k)                                                                                 \
    dst.x = EGSMathFIXMul(src.x, k);                                                                       \
    dst.y = EGSMathFIXMul(src.y, k);                                                                       \
    dst.z = EGSMathFIXMul(src.z, k)
    {
        Frame *f = **(Frame ***)camera;
        position.x = f->x;
        position.y = f->y;
        position.z = f->z;
        position.y = -position.y;
    }
    {
        Frame *f = **(Frame ***)camera;
        mtx[0][0] = f->m[0][0];
        mtx[0][1] = -f->m[0][1];
        mtx[0][2] = f->m[0][2];
        mtx[1][0] = -f->m[1][0];
        mtx[1][1] = f->m[1][1];
        mtx[1][2] = -f->m[1][2];
        mtx[2][0] = f->m[2][0];
        mtx[2][1] = -f->m[2][1];
        mtx[2][2] = f->m[2][2];
    }
    right.x = mtx[0][0];
    right.y = mtx[1][0];
    right.z = mtx[2][0];
    vibrate = 0;
    if (right.y) {
        right.y = 0;
        GTEMath_VectorNormal((uint32_t *)&right, (uint32_t *)&right);
    }
    forward.x = -right.z;
    forward.y = 0;
    forward.z = right.x;
    for (node = *(Node **)(camera + 4912); node; node = next) {
        Shake *s = node->data;
        next = node->next;
        if (s->kind != 3)
            vibrate = 1;
        if (!s->ticks) {
            int factor = s->kind == 2 ? 0 : 3481;
            SCALE((*s), (*s), factor);
        }
        pulse.x = (int8_t)camera[5256] * s->x * (rand() % 4096);
        pulse.y = (int8_t)camera[5257] * s->y * 4096;
        pulse.z = (int8_t)camera[5258] * s->z * (rand() % 4096);
        old = pulse;
        if (s->source) {
            int d;
            register Frame *f __asm__("$3") = s->source;
            register int px __asm__("$2") = position.x;
            register int py __asm__("$5") = position.y;
            register int ax __asm__("$6");
            int dx;
            origin.x = f->x;
            dx = origin.x - px;
            origin.y = f->y;
            ax = abs(dx);
            distance.x = ax;
            /* Materialize the first magnitude before reading the remaining coordinates. */
            __asm__("" : : "m"(distance.x));
            origin.z = f->z;
            origin.y = -origin.y;
            delta.y = origin.y - py;
            delta.x = dx;
            distance.y = abs(delta.y);
            delta.z = origin.z - position.z;
            distance.z = abs(delta.z);
            if (distance.x < distance.y)
                iCollisionSwap(&distance.x, &distance.y, 4);
            if (distance.x < distance.z)
                iCollisionSwap(&distance.x, &distance.z, 4);
            d = distance.x + ((distance.y + distance.z) >> 2) + 256;
            SCALE(pulse, pulse, 4096 - CLAMP_HIGH(d, 4096));
        }
        KEEP(pulse.x, old.x);
        KEEP(pulse.y, old.y);
        KEEP(pulse.z, old.z);
        sum.x += pulse.x;
        sum.y += pulse.y;
        sum.z += pulse.z;
        if (s->ticks > 0)
            --s->ticks;
        if (!s->ticks && !s->x && !s->y && !s->z) {
            s->active = 0;
            EGSListRemove((SfAddress *)(camera + 4912), (SfListNode *)node);
        }
    }
    SCALE(old, right, sum.x);
    SCALE(delta, forward, sum.z);
    distance.x = old.x + delta.x;
    distance.y = old.y + delta.y;
    distance.z = old.z + delta.z;
    distance.y = sum.y;
    /* Retail copies the fourth word through both vectors without setting it. */
    __asm__("" : "=m"(distance.pad));
    original = distance;
    distance.x /= 2;
    distance.y /= 2;
    distance.z /= 2;
    distance.x /= 4096;
    distance.y /= 4096;
    distance.z /= 4096;
    if (gExeTick & 1) {
        KEEP(distance.x, original.x);
    } else {
        KEEP(distance.z, original.z);
    }
    KEEP(distance.y, original.y);
    *(Vec *)(camera + 5260) = distance;
    sum.x /= 2;
    sum.y /= 2;
    sum.z /= 2;
    if (vibrate) {
        int capped;
        EGSMath_VectorModulus(&sum.x, &strength);
        strength = SquareRoot12(strength);
        strength = EGSMathFIXMul(strength, 53);
        capped = CLAMP_HIGH(strength, 255);
        strength = CLAMP_LOW(capped, 56);
        EGSDeviceControllerVibrate(1, pad | 0x10000, (uint8_t)strength, 1);
    }
    camera[5256] = -camera[5256];
    camera[5257] = -camera[5257];
    camera[5258] = -camera[5258];
#undef mtx
#undef pulse
#undef old
#undef CLAMP_HIGH
#undef CLAMP_LOW
#undef SIGN
#undef KEEP
#undef SCALE
}

int iGameCameraModeUpdateDisplay_ScratchPad(uint8_t *camera)
{
    struct vec4 { int x, y, z, w; };
    extern void EGSCameraSetProjectionAngle(uint8_t *, int);
    extern void GameCameraGetCurrentPosition(uint8_t *, struct vec4 *);
    extern void GameCameraGetCurrentOrientation(uint8_t *, struct vec4 *, int *);
    extern void EGSFrameSetOrientation(uint8_t *, int, struct vec4 *, int);
    extern void iGameCameraUpdateShake(uint8_t *);
    extern void iGameCameraScrimUpdate(uint8_t *);
    extern void EGSLensFlareUpdateCamera(uint8_t *);
    uint8_t *mode = *(uint8_t **)(camera + 164);
    struct vec4 pos;
    struct { struct vec4 v; int pad[2]; int roll; } orientation;
    struct { int x, y; } proj;
    uint8_t *frame;
    if (!*(int *)(mode + 4))
        proj.x = *(int *)(mode + 12);
    else
        *(struct vec4 *)&proj = *(struct vec4 *)(mode + 12);
    EGSCameraSetProjectionAngle(*(uint8_t **)camera, proj.x);
    frame = **(uint8_t ***)camera;
    GameCameraGetCurrentPosition(camera, &pos);
    EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    GameCameraGetCurrentOrientation(camera, &orientation.v, &orientation.roll);
    EGSFrameSetOrientation(frame, 0, &orientation.v, orientation.roll);
    iGameCameraUpdateShake(camera);
    iGameCameraScrimUpdate(camera);
    EGSLensFlareUpdateCamera(*(uint8_t **)camera);
    return 1;
}

int iGameCameraModeUpdateDisplay(uint8_t *camera)
{
    extern int iGameCameraModeUpdateDisplay_ScratchPad(uint8_t *camera);
    SF_SCRATCHPAD_ASM_CALL1(iGameCameraModeUpdateDisplay_ScratchPad, camera);
    return 1;
}

void GameCameraActivate(char *camera, unsigned char on, int target)
{
    extern void GameCameraSetMode(char *, int, int, int, int, int, int, int, int);
    extern void CameraActivate(char *, int);
    if (on) {
        if (!target) {
            if (*(int *)(camera + 0xdc) == 0)
                return;
        } else {
            *(int *)(camera + 0xdc) = target;
        }
        GameCameraSetMode(camera, 0, target, 0, 0, 0, 0, 1, 1);
    }
    CameraActivate(camera, on);
}

void GameCameraDisplay(void *camera, unsigned int flags)
{
    extern void sf_game_camera_display_8002e93c(void *camera, unsigned int flags);
    sf_game_camera_display_8002e93c(camera, flags & 255);
}

void GameCameraActivateAndDisplay(void *camera, unsigned char mode)
{
    extern void GameCameraActivate(void *, int);
    GameCameraActivate(camera, mode);
    GameCameraDisplay(camera, mode);
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
void GameCameraRequestCut(uint8_t *camera)
{
    camera[0x129a] = 1;
}

void GameCameraSetCollision(uint8_t *camera, uint8_t collision)
{
    camera[0x1298] = collision;
}

/* SYPHON.MAP iGameCameraUpdateTargetCollisionOffset (anchor delta 0x3D8, the
 * same delta as GameCameraSetCollision just before it). In multiplayer, when
 * the camera follows a player whose state is 9 or 10 and the target sits
 * below the camera, clear the target collision offset. */
void iGameCameraUpdateTargetCollisionOffset(uint8_t *camera)
{
    extern int16_t gSysInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void GameCameraGetCurrentPosition(uint8_t *camera, int32_t *position);
    extern void GameCameraGetTargetPosition(uint8_t *camera, int32_t *position);
    int32_t current[4];
    int32_t target[4];
    uint8_t *gobj;
    uint8_t *info;

    if (gSysInfo == 3 && *(int32_t *)(camera + 0x134) == 0) {
        gobj = *(uint8_t **)(camera + 0xDC);
        if (gobj != 0 && (gobj == gPlayerInfo || gobj == sf_gPlayer2Info)) {
            info = *(uint8_t **)(gobj + 0xC);
            if (info != 0 && (uint32_t)(*(int32_t *)(*(uint8_t **)(info + 0x158) + 0x38) - 9) < 2) {
                GameCameraGetCurrentPosition(camera, current);
                GameCameraGetTargetPosition(camera, target);
                if (current[1] > target[1]) {
                    *(int32_t *)(*(uint8_t **)(camera + 0xA4) + 0x518) = 0;
                }
            }
        }
    }
}

void iGameCameraUpdateTargetCollisionOffset_80035944(uint8_t *input)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } Matrix;
    extern void CameraAdjustMultiplayerCollision(uint8_t *);
    extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *, uint8_t);
    extern void ApplyTransposeMatrixLV(Matrix *, Vector *, Vector *);
    extern int CameraSetTarget(uint8_t *, void *);
    /* The inline calls use the retail scratchpad frame and its two outgoing stack slots. */
    struct {
        uint8_t collisionStackArgs[8];
        Vector origin, base, target, ray, direction, rotation;
        Matrix matrix;
        union { Vector vector; struct { Angles angles, scratch; } shortForm; } temp;
        uint8_t collision[8];
        Vector previous, next, delta, pivot;
    } frame;
    int32_t threshold;
    uint8_t *settings;
    register uint8_t *follow __asm__("$2");
    int32_t mode;
    register uint8_t *camera __asm__("$16") = input;
    register int32_t hit __asm__("$18");
    register int32_t collisionResult __asm__("$2");
    register Vector *direction __asm__("$17");
    register const Vector *axis __asm__("$4");

#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define VECTOR(p, n) (*(Vector *)((p) + (n)))
#define TIE(value) __asm__("" : "=r"(value) : "0"(value))
#define MAGNITUDE(value) \
    __asm__(".set\tnoreorder\n\tbgez %0,1f\n\tnop\n\tsubu %0,$0,%0\n" \
            "1:\n\t.set\treorder" \
            : "=r"(value) : "0"(value))
#define CLAMP_DELTA(component) \
    do { \
        register int32_t next __asm__("$3") = frame.next.component; \
        register int32_t previous __asm__("$2") = frame.previous.component; \
        __asm__("" : "=r"(next), "=r"(previous) : "0"(next), "1"(previous)); \
        MAGNITUDE(next); \
        MAGNITUDE(previous); \
        next = next < previous; \
        TIE(next); \
        if (next != 0) { \
            register int32_t amount __asm__("$3") = frame.delta.component; \
            register int32_t magnitude __asm__("$2"); \
            __asm__(".set\tnoreorder\n\tbgez %1,1f\n\taddu %0,%1,$0\n\t" \
                    "subu %0,$0,%0\n1:\n\t.set\treorder" \
                    : "=r"(magnitude) : "r"(amount)); \
            if (magnitude > 16) { \
                magnitude = amount > 0 ? 1 : amount >> 31; \
                TIE(magnitude); \
                frame.delta.component = magnitude * 16; \
            } \
        } \
    } while (0)
    __asm__("" : "=r"(camera) : "0"(camera));
    settings = *(uint8_t **)(camera + 164);
    if (WORD(settings, 328) == 0)
        frame.base.x = WORD(settings, 384);
    else
        frame.base = VECTOR(settings, 384);
    frame.target = frame.base;
    camera[4761] = 0;
    WORD(*(uint8_t **)(camera + 164), 1304) = 1;
    CameraAdjustMultiplayerCollision(camera);

    if (camera[4760] != 0) {
        mode = WORD(camera, 308);
        if (mode != 6 && mode != 17 && mode != 5) {
            register uintptr_t modeSlot __asm__("$2") = mode * 60;
            __asm__("addu %0,%2,%0" : "=r"(modeSlot) : "0"(modeSlot), "r"(camera));
            if (WORD((uint8_t *)modeSlot, 3684) == 5) {
                follow = *(uint8_t **)(camera + 156);
                __asm__("" : "=r"(follow) : "0"(follow));
                frame.origin = VECTOR(follow, 144);
            } else {
                follow = *(uint8_t **)(camera + 156);
                __asm__("" : "=r"(follow) : "0"(follow));
                frame.origin = VECTOR(follow, 4);
            }
            frame.origin.y += iGameCameraGetAdditionalYOffsetDuringHang(camera, 1);
            frame.ray.x = frame.target.x - frame.origin.x;
            frame.ray.y = frame.target.y - frame.origin.y;
            frame.ray.z = frame.target.z - frame.origin.z;
            settings = *(uint8_t **)(camera + 164);
            if (WORD(settings, 2272) == 0)
                frame.rotation.x = WORD(settings, 2328);
            else
                frame.rotation = VECTOR(settings, 2328);
            memset(&frame.temp.shortForm.scratch, 0, sizeof(Angles));
            {
                register Angles *angles __asm__("$4");
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t z __asm__("$6");
                __asm__("addiu %0,$sp,152" : "=r"(angles));
                x = frame.rotation.x;
                y = frame.rotation.y;
                z = frame.rotation.z;
                __asm__("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z), "r"(angles));
                frame.temp.shortForm.scratch.x = x;
                frame.temp.shortForm.scratch.y = y;
                frame.temp.shortForm.scratch.z = z;
                frame.temp.shortForm.angles = frame.temp.shortForm.scratch;
                __asm__ volatile(".set\tnoreorder\n\tjal RotMatrixYXZ\n\taddiu $5,$sp,120\n\t.set\treorder"
                        : "=r"(angles)
                        : "0"(angles), "m"(frame.temp.shortForm.angles.x), "m"(frame.matrix.m[0][0])
                        : "$1", "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
                          "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
            }
            {
                register uint8_t *collisionCamera __asm__("$4") = camera;
                register Vector *collisionOrigin __asm__("$5") = &frame.origin;
                register Vector *collisionRay __asm__("$6") = &frame.ray;
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t z __asm__("$7");
                __asm__("" : "=r"(collisionCamera), "=r"(collisionOrigin), "=r"(collisionRay)
                        : "0"(collisionCamera), "1"(collisionOrigin), "2"(collisionRay));
                x = frame.matrix.m[0][2];
                y = frame.matrix.m[1][2];
                z = frame.matrix.m[2][2];
                __asm__("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z));
                direction = &frame.direction;
                __asm__("" : "=r"(direction), "=r"(x) : "0"(direction), "1"(x));
                __asm__("sw %0,%1\n\taddiu %0,$sp,56\n\tsw %5,%2\n\tsw %6,%3"
                        : "=r"(x), "=m"(frame.direction.x), "=m"(frame.direction.y),
                          "=m"(frame.direction.z)
                        : "0"(x), "r"(y), "r"(z));
                __asm__ volatile(".set\tnoreorder\n\tsw %0,16($sp)\n\taddiu %0,$sp,168\n\t"
                                 "move $7,%8\n\tjal GameCameraCollide\n\tsw %0,20($sp)\n\t.set\treorder"
                        : "=r"(collisionResult), "=r"(collisionCamera), "=r"(collisionOrigin), "=r"(collisionRay)
                        : "0"(x), "1"(collisionCamera), "2"(collisionOrigin), "3"(collisionRay), "r"(direction)
                        : "$1", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                          "$24", "$25", "$31", "hi", "lo", "memory");
            }
            /* A zero collision ray uses the camera's forward direction. */
            __asm__(".set\tnoreorder\n\tlw $3,%5\n\tnop\n\tbne $3,$0,1f\n\tmove %0,%2\n\t"
                    "lw $2,%6\n\tnop\n\tbne $2,$0,2f\n\taddiu %1,$sp,72\n\t"
                    "lw $2,%7\n\tnop\n\tbeq $2,$0,2f\n\tmove %1,%4\n"
                    "1:\n\taddiu %1,$sp,72\n2:\n\t.set\treorder"
                    : "=r"(hit), "=r"(axis), "=r"(collisionResult)
                    : "2"(collisionResult), "r"(direction), "m"(frame.ray.x),
                      "m"(frame.ray.y), "m"(frame.ray.z)
                    : "$3");
            {
                __asm__ volatile(".set\tnoreorder\n\tmove $5,$0\n\tjal EGSGeometry_VectorToRotationMatrix\n\t"
                                 "addiu $6,$sp,120\n\t.set\treorder"
                        : "=r"(axis)
                        : "0"(axis), "m"(frame.matrix.m[0][0])
                        : "$1", "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
                          "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
            }
            frame.previous = VECTOR(camera, 4780);
            {
                register int32_t hitMask __asm__("$2") = hit & 255;
                register Matrix *matrix __asm__("$4");
                register Vector *temporary __asm__("$5");
                TIE(hitMask);
                matrix = &frame.matrix;
                if (hitMask == 0)
                    goto clearOffset;
                __asm__("addiu %0,$sp,152" : "=r"(temporary) : "r"(matrix));
                camera[4761] = 1;
                frame.temp.vector.x = frame.target.x - frame.base.x;
                frame.temp.vector.y = frame.target.y - frame.base.y;
                frame.temp.vector.z = frame.target.z - frame.base.z;
                ApplyTransposeMatrixLV(matrix, temporary, &frame.next);
                if (frame.collision[0] != 0) {
                    register int32_t targetY __asm__("$4");
                    register int32_t baseDifference __asm__("$3");
                    register int32_t pivotDifference __asm__("$2");
                    settings = *(uint8_t **)(camera + 164);
                    if (WORD(settings, 1300) == 0)
                        frame.pivot.x = WORD(settings, 1308);
                    else
                        frame.pivot = VECTOR(settings, 1308);
                    targetY = frame.target.y;
                    pivotDifference = frame.base.y;
                    __asm__("subu %0,%1,%2" : "=r"(baseDifference) : "r"(targetY), "r"(pivotDifference));
                    TIE(baseDifference);
                    if (baseDifference < 0)
                        baseDifference += 15;
                    TIE(baseDifference);
                    pivotDifference = targetY - frame.pivot.y;
                    TIE(pivotDifference);
                    if (pivotDifference < 0)
                        pivotDifference += 15;
                    targetY = baseDifference >> 4;
                    TIE(targetY);
                    pivotDifference >>= 4;
                    TIE(pivotDifference);
                    if (pivotDifference != 0) {
                        baseDifference = targetY > 0 ? 1 : baseDifference >> 31;
                        TIE(baseDifference);
                        __asm__(".set\tnoreorder\n\tblez %0,1f\n\tsra %0,%0,31\n\t"
                                "addiu %0,$0,1\n1:\n\t.set\treorder"
                                : "=r"(pivotDifference) : "0"(pivotDifference));
                        if (baseDifference == pivotDifference)
                            WORD(*(uint8_t **)(camera + 164), 1304) = 0;
                    }
                }
                goto applyOffset;
            }
        clearOffset:
            __asm__("sw $0,%0\n\tsw $0,%1\n\tsw $0,%2"
                    : "=m"(frame.next.x), "=m"(frame.next.y), "=m"(frame.next.z));
        applyOffset:
            frame.delta.x = frame.next.x - frame.previous.x;
            frame.delta.y = frame.next.y - frame.previous.y;
            frame.delta.z = frame.next.z - frame.previous.z;
            settings = *(uint8_t **)(camera + 164);
#ifdef SF_PS1_MATCHING
            /* Preserve the retail tagged vector copy, including its overlap with saved registers. */
            if (WORD(settings, 1948) == 0)
                threshold = WORD(settings, 2004);
            else
                *(Vector *)&threshold = VECTOR(settings, 2004);
#else
            threshold = WORD(settings, 2004);
#endif
            if (threshold >= 352 && camera[4762] == 0) {
                CLAMP_DELTA(x);
                CLAMP_DELTA(y);
                CLAMP_DELTA(z);
            }
            VECTOR(camera, 4780).x += frame.delta.x;
            VECTOR(camera, 4780).y += frame.delta.y;
            VECTOR(camera, 4780).z += frame.delta.z;
            ApplyMatrixLV((const uint8_t *)&frame.matrix, (const uint32_t *)(camera + 4780),
                          (uint32_t *)&frame.temp.vector);
            frame.target.x = frame.base.x + frame.temp.vector.x;
            frame.target.y = frame.base.y + frame.temp.vector.y;
            frame.target.z = frame.base.z + frame.temp.vector.z;
        }
    }

    frame.previous.x = 1;
    frame.previous.y = 1;
    frame.previous.z = 1;
    VECTOR(camera, 176) = frame.target;
    VECTOR(camera, 196) = frame.previous;
    camera[212] = 0;
    CameraSetTarget(*(uint8_t **)(camera + 164) + 1296, camera + 168);
#undef CLAMP_DELTA
#undef MAGNITUDE
#undef TIE
#undef VECTOR
#undef WORD
}

void GameCameraModeGetDefaultLeadOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 0), offset);
}

void GameCameraModeGetDefaultWatchOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 1), offset);
}

void GameCameraCurrentModeGetDefaultDistance(uint8_t *camera, uint32_t *output)
{
    uint32_t mode = *(uint32_t *)(camera + 0x134);
    uint8_t *mode_data = camera;
    uint32_t setting;
    mode_data += mode * 60;
    setting = *(uint32_t *)(mode_data + 0xe60);
    camera += setting * 224;
    *output = *(uint32_t *)(camera + 0x164);
}

void GameCameraCurrentModeGetDefaultPitchAngle(uint8_t *camera, uint32_t *output)
{
    uint32_t mode = *(uint32_t *)(camera + 0x134);
    uint8_t *mode_data = camera;
    uint32_t setting;
    mode_data += mode * 60;
    setting = *(uint32_t *)(mode_data + 0xe60);
    camera += setting * 224;
    *output = *(uint32_t *)(camera + 0x154);
}

/* gameCameraSetFollowSpringiness: SYPHON.MAP name (ported from the SF3 main-a match) (before gameCameraSetFollowMaxAcceleration, 656
 * bytes in both games). Writes a follow springiness into the game camera's move channels through the camera's scratch
 * packet (+168): a vector into the first follow channel (+576/+624) and, scaled per positive component by 'scale'
 * (12-bit fixed point), into the second (+1548/+1596); and/or a scalar replicated to x/y/z (mask
 * sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1224/+1272). */
void gameCameraSetFollowSpringiness(uint8_t *cam, SfOffset4 *vec, SfOffset4 *scale, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;
    SfOffset4 v;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 576), (SfOffset4 *)(mode + 624), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        v = *vec;
        if (scale) {
            if ((int32_t)v.word[0] > 0)
                v.word[0] = (int32_t)(v.word[0] * scale->word[0]) / 4096;
            if ((int32_t)v.word[1] > 0)
                v.word[1] = (int32_t)(v.word[1] * scale->word[1]) / 4096;
            if ((int32_t)v.word[2] > 0)
                v.word[2] = (int32_t)(v.word[2] * scale->word[2]) / 4096;
        }
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1548), (SfOffset4 *)(mode + 1596), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 m = sf_camera_xyz_mask_8010941C;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1224), (SfOffset4 *)(mode + 1272), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}

/* gameCameraSetFollowMaxAcceleration: SYPHON.MAP name (ported from the SF3 main-a match) (after gameCameraSetFollowSpringiness, 460 bytes
 * in both games). Writes a follow max-acceleration into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+560/+608, +1532/+1580), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1208/+1256). */
void gameCameraSetFollowMaxAcceleration(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 560), (SfOffset4 *)(mode + 608), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1532), (SfOffset4 *)(mode + 1580), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 v;
        SfOffset4 m = sf_camera_xyz_mask_8010941C;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1208), (SfOffset4 *)(mode + 1256), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}

/* gameCameraSetFollowMaxVelocity: SYPHON.MAP name (ported from the SF3 main-a match) (after gameCameraSetFollowMaxAcceleration, 460 bytes
 * in both games). Writes a follow max-velocity into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+544/+592, +1516/+1564), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010941C = {1,1,1,0}) into the third (+1192/+1240). */
void gameCameraSetFollowMaxVelocity(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010941C;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 544), (SfOffset4 *)(mode + 592), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1516), (SfOffset4 *)(mode + 1564), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 v;
        SfOffset4 m = sf_camera_xyz_mask_8010941C;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1192), (SfOffset4 *)(mode + 1240), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}

void iGameCameraApplyStackValue(uint8_t *cam, int32_t *stack, int32_t value, uint32_t which)
{
    struct v4 { int32_t v[4]; };
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 target;
    struct v4 axis;

    switch (which) {
    case 0:
        stack[5] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
        break;
    case 1:
        stack[9] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 1944, cam + 168);
        break;
    case 2:
        stack[10] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164), cam + 168);
        break;
    case 3:
        stack[1] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 648, cam + 168);
        break;
    case 4:
        break;
    }
}

void GameCameraPushStackValue(uint8_t *camera, int value, int index, unsigned char flag)
{
    struct stack { unsigned int count; int values[4]; };
    extern void iGameCameraApplyStackValue(uint8_t *, uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    struct stack *s = (struct stack *)(camera + (index * 20 + 4796));
    int *values = s->values;
    int i;
    if (s->count >= 4)
        return;
    values[s->count++] = value;
    for (i = 0; i < 15; i++) {
        if (iBitArrayTest(index, (uint32_t *)(camera + i * 224 + 320)))
            iGameCameraApplyStackValue(camera, camera + 320 + i * 224, value, index);
    }
    if (flag)
        camera[4762] = 1;
}
//

void GameCameraPopStackValue(uint8_t *camera, int index, unsigned char flag)
{
    struct stack { unsigned int count; int values[4]; };
    extern void iGameCameraApplyStackValue(uint8_t *, uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    struct stack *s = (struct stack *)(camera + (index * 20 + 4796));
    int *values = s->values;
    int i;
    if (s->count - 2 >= 3)
        return;
    s->count--;
    for (i = 0; i < 15; i++) {
        if (iBitArrayTest(index, (uint32_t *)(camera + i * 224 + 320)))
            iGameCameraApplyStackValue(camera, camera + 320 + i * 224, values[s->count - 1], index);
    }
    if (flag)
        camera[4762] = 1;
}

void GameCameraShakeStart(uint8_t *cam, uint8_t *shake, int32_t magnitude, int32_t duration, int32_t *amplitude, uint8_t *frame, int32_t *position)
{
    typedef struct {
        uint8_t active;
        uint8_t pad1[3];
        int32_t magnitude;
        int32_t duration;
        int32_t amplitude[4];
        uint8_t *frame;
        uint8_t ownFrame[20];
        int32_t pos[3];
        int32_t hasParent;
    } CameraShake;
    typedef struct { int32_t v[4]; } Vec4;
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern int EGSListFind_l(void *list, int key, void *item) __asm__("EGSListFind");
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    CameraShake *s;
    int i;

    if (magnitude == 0 || duration == 0 || amplitude == 0) {
        return;
    }
    if (magnitude < 0 && shake == 0) {
        return;
    }
    s = 0;
    if (shake != 0) {
        s = (CameraShake *)shake;
    } else {
        for (i = 0; i < 5; i++) {
            CameraShake *e = (CameraShake *)(cam + 4916 + i * 68);
            if (!e->active) {
                s = e;
                break;
            }
            if (s == 0 || e->magnitude < s->magnitude) {
                s = e;
            }
        }
    }
    s->active = 1;
    s->magnitude = magnitude;
    s->duration = duration;
    *(Vec4 *)s->amplitude = *(Vec4 *)amplitude;
    if (frame != 0) {
        s->frame = frame;
    } else if (position != 0) {
        s->frame = s->ownFrame;
        if (s->hasParent == 0) {
            s->pos[0] = position[0];
            s->pos[1] = -position[1];
            s->pos[2] = position[2];
        } else {
            EGSFrameSetPosition_l(s->ownFrame, 0, position);
        }
    } else {
        s->frame = 0;
    }
    if (!EGSListFind_l(cam + 4912, 0, s)) {
        *(void **)(cam + 4912) = EGSListAdd_l(cam + 4912, s);
    }
}

/* GameCameraShakeStop: SYPHON.MAP name. Stops a camera shake by clearing the shake's active word (+4). */
void GameCameraShakeStop(uint8_t *shake)
{
    *(int32_t *)(shake + 4) = 0;
}

uint8_t *iGameCameraFindFirstFixedCamWithMatchingCameraMode(const uint8_t *camera,
                                                            uint32_t mode)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(camera + 0x14a0);
    while (node) {
        uint8_t *fixed = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (*(uint32_t *)fixed == mode)
            return fixed;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}

uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted)
{
    register uint8_t *entry __asm__("$9") =
        (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(camera + 0x14a0);
    if (!frame && !wanted) {
        return 0;
    }
    while (entry) {
        SfAddress candidate = *(const SfAddress *)entry;
        if (candidate == wanted) {
            return entry;
        }
        if (!wanted && *(const uint32_t *)(uintptr_t)candidate == mode) {
            register uint32_t same __asm__("$8") =
                *(const uint32_t *)((uintptr_t)candidate + 0x18) ==
                    *(const uint32_t *)(frame + 0x14) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x1c) ==
                    *(const uint32_t *)(frame + 0x18) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x20) ==
                    *(const uint32_t *)(frame + 0x1c);
            register uint32_t comparison __asm__("$2") = same;
            /* Retain the observed equality materialization and delay-slot copies. */
            __asm__("" : "=r"(comparison) : "0"(comparison), "r"(same));
            if (comparison) {
                return entry;
            }
        }
        entry = (uint8_t *)(uintptr_t)*(const SfAddress *)(entry + 8);
    }
    return entry;
}

/* iGameCameraHandleFixedCam: SYPHON.MAP name (port of SF3's match; fixed-camera list at +5280 in SF2). Adds (when
 * active) or removes the fixed camera entry; on success, an inactive camera whose fixed-camera list holds an entry for
 * this id becomes active with that entry. Returns 1 on success. */
uint8_t iGameCameraHandleFixedCam(uint8_t *cam, uint8_t *active, int id, int arg, int32_t **entry)
{
    typedef struct FixedCamNode {
        int32_t *data;
        int32_t pad;
        struct FixedCamNode *next;
    } FixedCamNode;
    extern uint8_t iGameCameraAddFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
    extern uint8_t iGameCameraRemoveFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
    FixedCamNode *n;
    int32_t *data;

    if (*active && iGameCameraAddFixedCam(cam, id, arg, *entry))
        goto found;
    if (*active)
        return 0;
    if (!iGameCameraRemoveFixedCam(cam, id, arg, *entry))
        return 0;
found:
    if (!*active) {
        for (n = *(FixedCamNode **)(cam + 5280); n != 0; n = n->next) {
            data = n->data;
            if (*data == id)
                goto matched;
        }
    }
done:
    return 1;
matched:
    *active = 1;
    *entry = data;
    goto done;
}

int iGameCameraAddFixedCam(uint8_t *camera, int id, int *data, int *entry)
{
    struct fixed { int w[8]; };
    struct slot { int id; struct fixed data; };
    struct slot *e = 0;
    int i;
    if (!data)
        return 0;
    if (entry)
        e = (struct slot *)entry;
    else {
        for (i = 0; i < 4; i++) {
            struct slot *p = (struct slot *)(camera + 5284 + i * 36);
            if (p->id == -1) {
                e = p;
                break;
            }
        }
    }
    if (!e)
        return 0;
    if (iGameCameraFindFixedCamListEntry(camera, id, (uint8_t *)data, (SfAddress)entry))
        return 0;
    e->id = id;
    e->data = *(struct fixed *)data;
    *(SfAddress *)(camera + 5280) = EGSListAdd((SfAddress *)(camera + 5280), (uint32_t)e);
    return 1;
}

int iGameCameraRemoveFixedCam(uint8_t *camera, uint32_t mode, const uint8_t *frame, SfAddress wanted)
{
    uint8_t *entry = iGameCameraFindFixedCamListEntry(camera, mode, frame, wanted);
    if (entry) {
        EGSListRemove((SfAddress *)(camera + 0x14a0), (SfListNode *)entry);
        **(int **)entry = -1;
        return 1;
    }
    return 0;
}
