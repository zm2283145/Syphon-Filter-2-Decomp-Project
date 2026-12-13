#include "sf/recovered.h"

void snd_MakeVolumes(int32_t bank_volume, int32_t volume, int32_t pan,
                     int32_t program_volume, int32_t program_pan,
                     int32_t tone_volume, int32_t tone_pan, int16_t *out)
{
    extern int16_t gStereoOrMono;
    extern const int16_t sndPanCoefficients[180][2];
    register int32_t amplitude __asm__("$8");
    register int16_t *output __asm__("$9");
    register int32_t left __asm__("$6");
    register int32_t right __asm__("$7");
    register int32_t old_right __asm__("$3");
    register int32_t left_abs __asm__("$5");
    register int32_t right_abs __asm__("$4");
    register int32_t polarity __asm__("$2");
    register uintptr_t table_high __asm__("$2");
    register int32_t first_half __asm__("$2");
#define KEEP_INT(n) __asm__("" : "=r"(n) : "0"(n))
#define MIX_PAIR(first_out, second_out, old_sample) do {                     \
    register const int16_t *base __asm__("$2");                              \
    register const int16_t *pair __asm__("$3");                              \
    register int32_t first __asm__("$4");                                     \
    register int32_t second __asm__("$3");                                    \
    register int32_t reciprocal __asm__("$2");                                \
    register int32_t hi_first __asm__("$8");                                  \
    register int32_t hi_second __asm__("$5");                                 \
    register int32_t q __asm__("$2");                                         \
    __asm__("addiu %0,%1,%%lo(sndPanCoefficients)"                             \
            : "=r"(base) : "r"(table_high));                                  \
    {                                                                        \
        register int32_t offset __asm__("$3") = pan * 4;                    \
        KEEP_INT(offset);                                                    \
        pair = (const int16_t *)(offset + (uintptr_t)base);                  \
    }                                                                        \
    KEEP_INT(pair);                                                          \
    __asm__("lh %0,0(%2)\n\tnop\n\tmult %3,%0\n\tmflo %0\n\tlh %1,2(%2)\n\tnop\n\tmult %3,%1\n\tmflo %1" \
            : "=&r"(first), "=r"(second) : "r"(pair), "r"(amplitude));         \
    __asm__("lui %0,0x8002\n\tori %0,%0,9\n\tmult %2,%0\n\tmfhi %1\n\tnop\n\tnop\n\tmult %3,%0" \
            : "=&r"(reciprocal), "=r"(hi_first) : "r"(first), "r"(second));    \
    q = (hi_first + first) >> 13;                                            \
    KEEP_INT(q);                                                             \
    first >>= 31;                                                           \
    (first_out) = q - first;                                                 \
    __asm__("lh %0,0(%2)\n\tmfhi %1" : "=r"(old_sample), "=r"(hi_second)       \
            : "r"(output), "r"(first_out));                                  \
    q = (hi_second + second) >> 13;                                          \
    KEEP_INT(q);                                                             \
    second >>= 31;                                                          \
    (second_out) = q - second;                                               \
} while (0)
    {
        register int32_t scaled __asm__("$3") = volume << 7;
        register int32_t tone __asm__("$2");
        register int32_t reciprocal __asm__("$5");
        register int32_t product __asm__("$2");
        register int32_t quotient __asm__("$3");
        register int32_t program __asm__("$7") = program_volume;
        register int32_t bank __asm__("$4") = bank_volume;
        KEEP_INT(scaled);
        tone = tone_volume;
        KEEP_INT(tone);
        amplitude = scaled + volume;
        __asm__("mult %0,%3\n\tmflo %1\n\tlui %2,0x8102\n\tori %2,%2,0x409"
                : "=r"(amplitude), "=r"(product), "=r"(reciprocal)
                : "r"(tone), "0"(amplitude));
        __asm__("mult %2,%3\n\tmfhi %0\n\taddu %0,%0,%2\n\tsra %0,%0,6\n\tsra %1,%2,31"
                : "=&r"(quotient), "=r"(product) : "1"(product), "r"(reciprocal));
        amplitude = quotient - product;
        __asm__("mult %2,%0\n\tmflo %0\n\tnop\n\tnop\n\tmult %0,%3\n\tmfhi %1"
                : "=r"(program), "=r"(product)
                : "r"(amplitude), "r"(reciprocal), "0"(program));
        product = (product + program) >> 6;
        KEEP_INT(product);
        program >>= 31;
        amplitude = product - program;
        __asm__("mult %2,%0\n\tmflo %0\n\tnop\n\tnop\n\tmult %0,%3"
                : "=r"(bank), "=r"(reciprocal) : "r"(amplitude), "1"(reciprocal), "0"(bank));
        /* In the leaf ABI, out is at 28(sp); its load can overlap the last multiply. */
        __asm__("lw %0,28($sp)\n\tmfhi %1" : "=r"(output), "=r"(product) : "r"(reciprocal));
        product = (product + bank) >> 6;
        KEEP_INT(product);
        bank >>= 31;
        amplitude = product - bank;
    }
    KEEP_INT(output);
    if (amplitude == 0) {
        output[0] = 0;
        output[1] = 0;
        return;
    }
    if (gStereoOrMono == 1) {
        output[0] = amplitude;
        output[1] = amplitude;
        return;
    }
    pan += tone_pan + program_pan;
    if (pan >= 360)
        pan -= 360;
    if (pan < 270)
        pan += 90;
    else
        pan -= 270;

    first_half = pan < 180;
    KEEP_INT(first_half);
    if (first_half) {
        register int32_t first_sample __asm__("$4");
        register int32_t sign_sample __asm__("$2");
        table_high = 0x80120000u;
        MIX_PAIR(left, right, first_sample);
        if (first_sample < 0) {
            sign_sample = output[1];
            KEEP_INT(sign_sample);
            if (sign_sample < 0) {
                left = -left;
                right = -right;
            }
            KEEP_INT(sign_sample);
            if (sign_sample >= 0)
                goto adjust_phase;
        }
        if (output[0] >= 0 && output[1] < 0) {
adjust_phase:
            amplitude = output[0];
            old_right = output[1];
            left_abs = amplitude;
            if (amplitude < 0) {
                left_abs = -left_abs;
                KEEP_INT(left_abs);
            }
            right_abs = old_right;
            if (old_right < 0) {
                right_abs = -right_abs;
                KEEP_INT(right_abs);
            }
            KEEP_INT(right_abs);
            if (right_abs < left_abs) {
                polarity = amplitude / left_abs;
                KEEP_INT(polarity);
            } else {
                polarity = old_right / right_abs;
                KEEP_INT(polarity);
            }
            left *= polarity;
            right *= polarity;
        }
    } else {
        register int32_t first_sample __asm__("$4");
        table_high = 0x80120000u;
        pan -= 180;
        KEEP_INT(pan);
        MIX_PAIR(right, left, first_sample);
        if (first_sample >= 0 && output[1] >= 0) {
            polarity = right < left;
            goto phase_test;
        }
        if (output[0] >= 0)
            goto reverse_right;
        if (output[1] < 0) {
            polarity = left < right;
phase_test:
            if (polarity)
                goto reverse_right;
        }
        left = -left;
        goto save;
reverse_right:
        right = -right;
    }
save:
    output[0] = left;
    output[1] = right;
#undef MIX_PAIR
#undef KEEP_INT
}
