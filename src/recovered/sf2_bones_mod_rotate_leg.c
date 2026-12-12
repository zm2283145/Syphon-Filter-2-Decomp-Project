#include "sf/recovered.h"

void iBonesModRotateLeg(uint8_t *input_skeleton, int32_t side, const int32_t *axis,
                       int32_t tilt_amount, int32_t bend_amount, int32_t alternate_tilt,
                       int32_t alternate_bend, const uint8_t *input_flags)
{
    typedef struct LegMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } LegMatrix;
    typedef struct LegBone {
        LegMatrix matrix;
        uint8_t *frame;
    } LegBone;
    typedef union LegRotationScratch {
        LegMatrix matrix;
        struct {
            int32_t angle[4];
            uint32_t normal[4];
        } tilt;
    } LegRotationScratch;
    extern void EGSQuatFromAngleAxis(int32_t *angle_axis, int32_t *quat);
    extern void EGSQuatToMatrixRot(int32_t *quat, uint16_t *rotation);
    extern void MulMatrix0(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    extern void CompMatrixLV(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    struct {
        LegMatrix upper;
        LegMatrix lower;
        int32_t knee[4];
        int32_t hip[4];
        int32_t foot[4];
        LegMatrix combined;
        int32_t tilt_axis[4];
        int32_t shared_axis[4];
        LegRotationScratch rotation;
        int32_t final_origin[4];
        int32_t final_angle[4];
        uint32_t final_normal[4];
    } scratch;
    register uint8_t *skeleton __asm__("$8");
    register const uint8_t *flags __asm__("$7");
    register int32_t alt_tilt __asm__("$10");
    register int32_t alt_bend __asm__("$9");
    register uint8_t *bones __asm__("$5");
    register LegBone *upper_bone __asm__("$17");
    register LegBone *lower_bone __asm__("$18");
    register LegBone *foot_bone __asm__("$20");
    register const int32_t *bend_axis __asm__("$23");
    register int32_t tilt_scale __asm__("$19");
    register int32_t bend_scale __asm__("$21");
    register int32_t sign __asm__("$22");
    register uint8_t tilt;
    register int32_t *normalized_axis __asm__("$16");
    register int32_t upper_index __asm__("$2");
    register int32_t lower_index __asm__("$4");
    register int32_t foot_index __asm__("$3");
    int32_t magnitude;
    register int32_t mirror_x __asm__("$6");
    register int32_t mirror_y __asm__("$5");
    register int32_t mirror_z __asm__("$4");

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define READ_WORD(value, field) __asm__ volatile ("lw %0,%1" : "=r"(value) : "m"(field))
#define STORE_WORD(field, value) __asm__ volatile ("sw %1,%0" : "=m"(field) : "r"(value))
#define COPY_MIRRORED_ROT(dst, src) do {                       \
    (dst).rotation[0] = (src).rotation[0];                    \
    (dst).rotation[1] = -(src).rotation[1];                   \
    (dst).rotation[2] = (src).rotation[2];                    \
    (dst).rotation[3] = -(src).rotation[3];                   \
    (dst).rotation[4] = (src).rotation[4];                    \
    (dst).rotation[5] = -(src).rotation[5];                   \
    (dst).rotation[6] = (src).rotation[6];                    \
    (dst).rotation[7] = -(src).rotation[7];                   \
    (dst).rotation[8] = (src).rotation[8];                    \
} while (0)
#define COPY_MIRRORED_POS(dst, src) do {                      \
    register int32_t y __asm__("$2");                          \
    register int32_t z __asm__("$3");                          \
    READ_WORD(y, (src)[0]);                                    \
    STORE_WORD((dst)[0], y);                                   \
    READ_WORD(y, (src)[1]);                                    \
    STORE_WORD((dst)[1], y);                                   \
    READ_WORD(z, (src)[2]);                                    \
    y = -y;                                                   \
    STORE_WORD((dst)[1], y);                                   \
    STORE_WORD((dst)[2], z);                                   \
} while (0)
    tilt_scale = tilt_amount;
    KEEP_INT(tilt_scale);
    flags = input_flags;
    KEEP_INT(flags);
    bend_scale = bend_amount;
    alt_tilt = alternate_tilt;
    __asm__("" : "=r"(bend_scale), "=r"(alt_tilt) : "0"(bend_scale), "1"(alt_tilt));
    skeleton = input_skeleton;
    KEEP_INT(skeleton);
    bend_axis = axis;
    KEEP_INT(bend_axis);
    __asm__("" : : : "$30");
    {
        register unsigned bits __asm__("$2");
        __asm__ volatile ("lbu %0,%2\n\tlw %1,%3" : "=r"(bits), "=r"(alt_bend)
                          : "m"(flags[1]), "m"(alternate_bend));
        if (bits & 0x80) {
            bits = flags[0] & 4;
            KEEP_INT(bits);
            bits = bits == 0;
            KEEP_INT(bits);
            tilt = bits;
        } else {
            tilt = 0;
        }
    }
    __asm__("" : "=r"(tilt), "=r"(alt_bend) : "0"(tilt), "1"(alt_bend));
    if (side == 1) {
        upper_index = 12;
        lower_index = 10;
        foot_index = 7;
        sign = 1;
    } else {
        upper_index = 6;
        lower_index = 4;
        foot_index = 1;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    __asm__("" : "=r"(upper_index), "=r"(lower_index), "=r"(sign)
            : "0"(upper_index), "1"(lower_index), "2"(sign));
    bones = *(uint8_t **)(skeleton + 24);
    KEEP_INT(bones);
    foot_index <<= 2;
    __asm__("addu %0,%0,%3\n\taddu %1,%1,%3\n\taddu %2,%2,%3"
            : "=r"(upper_index), "=r"(lower_index), "=r"(foot_index)
            : "r"(bones), "0"(upper_index), "1"(lower_index), "2"(foot_index));
    upper_bone = *(LegBone **)(uintptr_t)upper_index;
    lower_bone = *(LegBone **)(uintptr_t)lower_index;
    foot_bone = *(LegBone **)(uintptr_t)foot_index;
    __asm__("" : "=r"(upper_bone), "=r"(lower_bone), "=r"(foot_bone)
            : "0"(upper_bone), "1"(lower_bone), "2"(foot_bone));
    scratch.upper.rotation[0] = upper_bone->matrix.rotation[0];
    {
        register int32_t half __asm__("$2") = upper_bone->matrix.rotation[1];
        KEEP_INT(half);
        mirror_x = -half;
    }
    KEEP_INT(mirror_x);
    scratch.upper.rotation[1] = mirror_x;
    scratch.upper.rotation[2] = upper_bone->matrix.rotation[2];
    scratch.upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirror_y = upper_bone->matrix.rotation[4];
    KEEP_INT(mirror_y);
    scratch.upper.rotation[4] = mirror_y;
    scratch.upper.rotation[5] = -upper_bone->matrix.rotation[5];
    scratch.upper.rotation[6] = upper_bone->matrix.rotation[6];
    {
        register int32_t half __asm__("$2") = upper_bone->matrix.rotation[7];
        KEEP_INT(half);
        mirror_z = -half;
    }
    KEEP_INT(mirror_z);
    scratch.upper.rotation[7] = mirror_z;
    scratch.upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(scratch.lower, lower_bone->matrix);
    scratch.lower.position[0] = lower_bone->matrix.position[0];
    scratch.lower.position[1] = -lower_bone->matrix.position[1];
    scratch.lower.position[2] = lower_bone->matrix.position[2];
    COPY_MIRRORED_POS(scratch.knee, upper_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.hip, lower_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.foot, foot_bone->matrix.position);
    if (flags[2] & 2) {
        register int32_t x __asm__("$2") = (int16_t)mirror_x;
        register int32_t y __asm__("$3") = (int16_t)mirror_y;
        register int32_t z __asm__("$4") = (int16_t)mirror_z;
        KEEP_INT(x);
        KEEP_INT(y);
        KEEP_INT(z);
        ((volatile int32_t *)scratch.tilt_axis)[0] = x;
        x = -x;
        KEEP_INT(x);
        ((volatile int32_t *)scratch.tilt_axis)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)scratch.tilt_axis)[2] = z;
        z = -z;
        KEEP_INT(z);
        ((volatile int32_t *)scratch.tilt_axis)[0] = x;
        STORE_WORD(scratch.tilt_axis[1], y);
        scratch.tilt_axis[2] = z;
        if (y > 0) {
            bend_scale = -alt_bend;
            tilt_scale = -alt_tilt;
        }
    }
    if (tilt) {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19");
        tilt_scale *= sign;
        /* Keep the multiply in the tilt branch's delay slot. */
        KEEP_INT(sign);
        normalized_axis = scratch.tilt_axis;
        KEEP_INT(normalized_axis);
        scratch.tilt_axis[0] = scratch.hip[0] - scratch.knee[0];
        scratch.tilt_axis[1] = scratch.hip[1] - scratch.knee[1];
        scratch.tilt_axis[2] = scratch.hip[2] - scratch.knee[2];
        GTEMath_VectorNormal((const uint32_t *)normalized_axis, (uint32_t *)normalized_axis);
        scratch.tilt_axis[0] = EGSMathFIXMul(scratch.tilt_axis[0], tilt_scale);
        scratch.tilt_axis[1] = EGSMathFIXMul(scratch.tilt_axis[1], tilt_scale);
        scratch.tilt_axis[2] = EGSMathFIXMul(scratch.tilt_axis[2], tilt_scale);
        magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)normalized_axis, scratch.rotation.tilt.normal);
        quat_data = scratch.shared_axis;
        KEEP_INT(quat_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.rotation.tilt.angle;
        KEEP_INT(angle_data);
        scratch.rotation.tilt.angle[0] = magnitude >> 12;
        scratch.rotation.tilt.angle[1] = scratch.rotation.tilt.normal[0];
        scratch.rotation.tilt.angle[2] = scratch.rotation.tilt.normal[1];
        scratch.rotation.tilt.angle[3] = scratch.rotation.tilt.normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.combined.rotation);
    }
    {
        register int32_t negative_sign __asm__("$2") = -sign;
        KEEP_INT(negative_sign);
        bend_scale *= negative_sign;
    }
    scratch.shared_axis[0] = EGSMathFIXMul(bend_axis[0], bend_scale);
    {
        register int32_t result __asm__("$2") = EGSMathFIXMul(bend_axis[1], bend_scale);
        STORE_WORD(scratch.shared_axis[1], result);
    }
    {
        register int32_t component __asm__("$4") = bend_axis[2];
        KEEP_INT(component);
        scratch.shared_axis[2] = EGSMathFIXMul(component, bend_scale);
    }
    magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scratch.shared_axis, scratch.final_normal);
    {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19") = scratch.final_origin;
        KEEP_INT(quat_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.final_angle;
        KEEP_INT(angle_data);
        scratch.final_angle[0] = magnitude >> 12;
        scratch.final_angle[1] = scratch.final_normal[0];
        scratch.final_angle[2] = scratch.final_normal[1];
        scratch.final_angle[3] = scratch.final_normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.rotation.matrix.rotation);
    }
    KEEP_INT(tilt);
    {
        register unsigned use_tilt __asm__("$2") = tilt;
        register LegMatrix *rotation_src __asm__("$4");
        register uint8_t *frame __asm__("$29");
        KEEP_INT(use_tilt);
        __asm__("" : "=r"(frame) : "r"(use_tilt));
        /* The rotation scratch starts at sp+192 in the retail frame. */
        rotation_src = (LegMatrix *)(frame + 192);
        if (use_tilt) {
            MulMatrix0(rotation_src, &scratch.combined, &scratch.combined);
        } else {
            scratch.combined = scratch.rotation.matrix;
        }
    }

    scratch.final_origin[0] = -scratch.knee[0];
    scratch.final_origin[1] = -scratch.knee[1];
    scratch.final_origin[2] = -scratch.knee[2];
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.final_origin,
                  (uint32_t *)scratch.final_origin);
    {
        register int32_t x __asm__("$7");
        register int32_t z __asm__("$2");
        register int32_t y __asm__("$3");
        register int32_t delta_x __asm__("$2");
        register int32_t delta_y __asm__("$8");
        register int32_t delta_z __asm__("$9");
        register LegMatrix *multiply_left __asm__("$4") = &scratch.combined;
        register LegMatrix *multiply_right __asm__("$5") = &scratch.upper;
        register LegMatrix *multiply_out __asm__("$6");
        KEEP_INT(multiply_right);
        multiply_out = multiply_right;
        __asm__("" : "=r"(multiply_left), "=r"(multiply_right), "=r"(multiply_out)
                : "0"(multiply_left), "1"(multiply_right), "2"(multiply_out));
        __asm__ volatile ("lw %0,%5\n\tlw %1,%6\n\tlw %2,%7\n\tlw %3,%8\n\tlw %4,%9"
                          : "=r"(x), "=r"(delta_x), "=r"(y), "=r"(delta_y), "=r"(delta_z)
                          : "m"(scratch.knee[0]), "m"(scratch.final_origin[0]), "m"(scratch.knee[1]),
                            "m"(scratch.final_origin[1]), "m"(scratch.final_origin[2]));
        x += delta_x;
        KEEP_INT(x);
        READ_WORD(z, scratch.knee[2]);
        y += delta_y;
        scratch.final_origin[0] = x;
        scratch.final_origin[1] = y;
        scratch.combined.position[0] = x;
        STORE_WORD(scratch.combined.position[1], y);
        z += delta_z;
        scratch.final_origin[2] = z;
        scratch.combined.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
    }
    CompMatrixLV(&scratch.combined, &scratch.lower, &scratch.lower);
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.foot,
                  (uint32_t *)scratch.foot);
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) __asm__ volatile ("lhu %0,%1" : "=r"(value) : "m"(field))
        __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                          : "=r"(second), "=r"(tx), "=r"(y), "=r"(ty)
                          : "m"(scratch.foot[0]), "m"(scratch.combined.position[0]),
                            "m"(scratch.foot[1]), "m"(scratch.combined.position[1]));
        second += tx;
        y += ty;
        ((volatile int32_t *)scratch.foot)[0] = second;
        __asm__ volatile ("lw %0,%2\n\tlw %1,%3" : "=r"(second), "=r"(tz)
                          : "m"(scratch.foot[2]), "m"(scratch.combined.position[2]));
        READ_HALF(first, scratch.upper.rotation[1]);
        ((volatile int32_t *)scratch.foot)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)scratch.foot)[1] = y;
        __asm__ volatile("" : "=m"(scratch.foot[1]) : "m"(scratch.foot[1]), "r"(second), "r"(tz));
        ((volatile int32_t *)scratch.foot)[2] = second + tz;
        READ_HALF(second, scratch.upper.rotation[3]);
        first = -first;
        scratch.upper.rotation[1] = first;
        READ_HALF(first, scratch.upper.rotation[5]);
        second = -second;
        scratch.upper.rotation[3] = second;
        READ_HALF(second, scratch.upper.rotation[7]);
        first = -first;
        scratch.upper.rotation[5] = first;
        READ_HALF(first, scratch.lower.rotation[1]);
        second = -second;
        scratch.upper.rotation[7] = second;
        READ_HALF(second, scratch.lower.rotation[3]);
        first = -first;
        scratch.lower.rotation[1] = first;
        READ_HALF(first, scratch.lower.rotation[5]);
        second = -second;
        scratch.lower.rotation[3] = second;
        READ_HALF(second, scratch.lower.rotation[7]);
        first = -first;
        scratch.lower.rotation[5] = first;
        first = scratch.lower.position[1];
        KEEP_INT(first);
        second = -second;
        scratch.lower.rotation[7] = second;
        READ_HALF(second, scratch.upper.rotation[0]);
        scratch.lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = scratch.upper.rotation[1];
    upper_bone->matrix.rotation[2] = scratch.upper.rotation[2];
    upper_bone->matrix.rotation[3] = scratch.upper.rotation[3];
    upper_bone->matrix.rotation[4] = scratch.upper.rotation[4];
    upper_bone->matrix.rotation[5] = scratch.upper.rotation[5];
    upper_bone->matrix.rotation[6] = scratch.upper.rotation[6];
    upper_bone->matrix.rotation[7] = scratch.upper.rotation[7];
    upper_bone->matrix.rotation[8] = scratch.upper.rotation[8];
    lower_bone->matrix = scratch.lower;
    foot_bone->matrix.position[0] = scratch.foot[0];
    foot_bone->matrix.position[1] = scratch.foot[1];
    foot_bone->matrix.position[2] = scratch.foot[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    foot_bone->frame[44] = 1;
#undef COPY_MIRRORED_POS
#undef COPY_MIRRORED_ROT
#undef STORE_WORD
#undef READ_WORD
#undef KEEP_INT
}
