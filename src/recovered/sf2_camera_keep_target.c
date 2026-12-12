#include "sf/recovered.h"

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
