#include "sf/recovered.h"

int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output)
{
    int32_t current;
    *output = value;
    if (period == 0)
        return 1;
    if (value < 0)
        *output = (int32_t)((uint32_t)value + (uint32_t)period);
    else if (value >= period)
        *output = (int32_t)((uint32_t)value - (uint32_t)period);
    current = *output;
    if (current < 0 || current >= period)
        *output = current % period;
    return 0;
}

uint32_t EGSMath_ValueTan(int32_t value, int32_t *output)
{
    int32_t sine = rsin(value);
    int32_t cosine = rcos(value);

    if (!cosine) {
        *output = 0;
        return 7;
    }
    *output = EGSMathFIXDiv(sine, cosine);
    return 0;
}

uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output)
{
    output[0] = input[0] << 12;
    output[1] = input[1] << 12;
    output[2] = input[2] << 12;
    return 0;
}

uint32_t EGSMath_VectorGetModulusAndNormalize(const SfOffset4 *vector,
                                             uint32_t *normal)
{
    SfOffset4 local;
    volatile uint32_t dot;
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    local = *vector;
    GTEMath_VectorNormal(local.word, normal);
    first = (uint32_t)EGSMathFIXMul((int32_t)local.word[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)local.word[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)local.word[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    dot = first;
    return first & (0u - ((int32_t)first > 0));
}

/* EGSMath_VectorModulus: SYPHON.MAP name. Length of an integer vector into *out: components beyond 1712317 fall back
 * to the fuzzy distance from the origin (EGSGeometry_GetFuzzyDistancePoint2Point); all below 26755 use the exact
 * integer square root of the sum of squares (SquareRoot0); otherwise the squares are taken in 20.12 fixed point
 * (EGSMathFIXMul, zero components skipped) and SquareRoot12 is used. Returns 0. */
int32_t EGSMath_VectorModulus(int32_t *v, int32_t *out)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfModulusVec;
    extern int32_t SquareRoot0(int32_t v);
    extern int32_t SquareRoot12(int32_t v);
    SfModulusVec sq = { 0, 0, 0, 0 };
    SfModulusVec origin = { 0, 0, 0, 0 };
#define EGS_ABS(a) abs(a)
    if (EGS_ABS(v[0]) > 1712317 || EGS_ABS(v[1]) > 1712317 || EGS_ABS(v[2]) > 1712317) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&origin, v, out);
        return 0;
    }
    if (EGS_ABS(v[0]) >= 26755 || EGS_ABS(v[1]) >= 26755 || EGS_ABS(v[2]) >= 26755) {
        if (v[0] != 0)
            sq.vx = EGSMathFIXMul(v[0], v[0]);
        if (v[1] != 0)
            sq.vy = EGSMathFIXMul(v[1], v[1]);
        if (v[2] != 0)
            sq.vz = EGSMathFIXMul(v[2], v[2]);
        *out = SquareRoot12(sq.vx + sq.vy + sq.vz);
    } else {
        *out = SquareRoot0(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    }
    return 0;
}

/* EGSMath_VectorFuzzyModulus: SYPHON.MAP name. Cheap vector length estimate: sorts the absolute components so the
 * largest comes first (generic alignment-aware swap macro, as in the original engine) and returns
 * max + (other two) / 4 in *out. Returns 1. */
int EGSMath_VectorFuzzyModulus(int32_t *v, int32_t *out)
{
#define EGS_SWAP(x, y) \
    { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int w_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) \
            w_ = 1; \
        else if (al_ & 2) \
            w_ = 2; \
        else \
            w_ = 4; \
        n_ /= w_; \
        while (n_--) { \
            switch (w_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += w_; \
            pb_ += w_; \
        } \
    }
    int32_t a[3];
    int32_t y;
    int32_t z;

    a[0] = abs(v[0]);
    y = abs(v[1]);
    z = abs(v[2]);
    a[1] = y;
    a[2] = z;
    if (a[0] < a[1])
        EGS_SWAP(a[0], a[1]);
    if (a[0] < a[2])
        EGS_SWAP(a[0], a[2]);
    *out = a[0] + ((a[1] + a[2]) >> 2);
    return 1;
#undef EGS_SWAP
}

int EGSMathINT_VectorScaleToLength(int *in, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int modulus;
    int m;

    EGSMath_VectorModulus(in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}

int EGSMathFIX_VectorScaleToLength(int *vec, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int v[3];
    int mod;
    int *p = v;
    EGSMath_VectorModulus(vec, &mod);
    if (mod != 0) {
        p[0] = EGSMathFIXDiv(vec[0], mod);
        p[1] = EGSMathFIXDiv(vec[1], mod);
        p[2] = EGSMathFIXDiv(vec[2], mod);
        out[0] = EGSMathFIXMul(v[0], length);
        out[1] = EGSMathFIXMul(v[1], length);
        out[2] = EGSMathFIXMul(v[2], length);
        return 0;
    }
    return 7;
}

int32_t EGSMathFIX_VectorClipToLength(void *v_arg, int32_t max, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    extern void EGSMath_VectorModulus(SfVector *v, int32_t *len);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int abs(int);
    SfVector *v = v_arg;
    SfVector *out = out_arg;
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = EGSMathFIXDiv(v->vx, len);
            out->vy = EGSMathFIXDiv(v->vy, len);
            out->vz = EGSMathFIXDiv(v->vz, len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}

int32_t EGSMathINT_VectorClipToLength(void *v_arg, int32_t max, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    extern void EGSMath_VectorModulus(SfVector *v, int32_t *len);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int abs(int);
    SfVector *v = v_arg;
    SfVector *out = out_arg;
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = EGSMathFIXDiv(v->vx, len);
            out->vy = EGSMathFIXDiv(v->vy, len);
            out->vz = EGSMathFIXDiv(v->vz, len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}

uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixTranslation32View *matrix,
                                          uint32_t *output)
{
    SfMatrixTranslation32View inverse;

    EGSMath_MatrixInvert(matrix, &inverse);
    ApplyMatrixLV((const uint8_t *)&inverse, vector, output);
    output[0] += inverse.translation.word[0];
    output[1] += inverse.translation.word[1];
    output[2] += inverse.translation.word[2];
    return 0;
}

int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output)
{
    int32_t squared[2];
    int32_t first = EGSMathFIXMul((int32_t)input->word[0], (int32_t)input->word[0]);
    int32_t z = (int32_t)input->word[2];
    squared[0] = first;
    squared[1] = EGSMathFIXMul(z, z);
    *output = SquareRoot12((int32_t)((uint32_t)squared[0] + (uint32_t)squared[1]));
    return 0;
}

/* SYPHON.MAP 0x80022D44 (324 bytes); retail +0x5C8 like
 * EGSMath_VectorGetModulusAndNormalize. Re-orthonormalises an int16 3x3
 * rotation matrix about its Y column. */
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(int16_t *m, int16_t *out)
{
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *r);
    int32_t c0[4];
    int32_t c1[4];
    int32_t c2[4];

    c0[0] = m[0];
    c0[1] = m[3];
    c0[2] = m[6];
    c1[0] = m[1];
    c1[1] = m[4];
    c1[2] = m[7];
    c2[0] = m[2];
    c2[1] = m[5];
    c2[2] = m[8];
    GTEMath_VectorNormal((uint32_t *)c1, (uint32_t *)c1);
    OuterProduct12(c0, c1, c2);
    GTEMath_VectorNormal((uint32_t *)c2, (uint32_t *)c2);
    OuterProduct12(c1, c2, c0);
    out[0] = c0[0];
    out[3] = c0[1];
    out[6] = c0[2];
    out[1] = c1[0];
    out[4] = c1[1];
    out[7] = c1[2];
    out[2] = c2[0];
    out[5] = c2[1];
    out[8] = c2[2];
#ifdef SF_PS1_MATCHING
    /* Retail finishes writing the matrix before clearing the return register. */
    __asm__("" ::: "memory", "$2");
#endif
    return 0;
}

uint32_t EGSMath_MatrixInvert(const SfMatrixTranslation32View *input,
                             SfMatrixTranslation32View *output)
{
    SfVector3Words12 translation;

    TransposeMatrix((const uint8_t *)input, (uint8_t *)output);
    output->translation.word[0] = input->translation.word[0];
    output->translation.word[1] = input->translation.word[1];
    output->translation.word[2] = input->translation.word[2];
    translation.word[0] = input->translation.word[0];
    translation.word[1] = input->translation.word[1];
    translation.word[2] = input->translation.word[2];
    translation.word[0] = 0u - translation.word[0];
    translation.word[1] = 0u - translation.word[1];
    translation.word[2] = 0u - translation.word[2];
    ApplyMatrixLV((const uint8_t *)output, translation.word, translation.word);
    output->translation.word[0] = translation.word[0];
    output->translation.word[1] = translation.word[1];
    output->translation.word[2] = translation.word[2];
    return 0;
}

int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,uint32_t *output)
{
    int32_t a=SF_LINEAR_READ(input,0),b=SF_LINEAR_READ(input,1),c=SF_LINEAR_READ(input,2);
    int32_t d=SF_LINEAR_READ(input,3),e=SF_LINEAR_READ(input,4),f=SF_LINEAR_READ(input,5);
    uint32_t determinant=SF_LINEAR_PRODUCT(b,d)-SF_LINEAR_PRODUCT(e,a);
    SF_LINEAR_WRITE(output,2,determinant);
    SF_LINEAR_WRITE(output,0,determinant);
    SF_LINEAR_WRITE(output,1,SF_LINEAR_PRODUCT(f,b)-SF_LINEAR_PRODUCT(c,e));
    SF_LINEAR_WRITE(output,3,SF_LINEAR_PRODUCT(c,d)-SF_LINEAR_PRODUCT(f,a));
    return SF_LINEAR_READ(output,0)==0;
}

int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output)
{
    value = (int32_t)(value < 0 ? -(long long)value : (long long)value);
    if (value <= 0x4000)
        output[0] = 0;
    else if (value <= 0x40000)
        output[0] = 4;
    else if (value <= 0x400000)
        output[0] = 8;
    else if (value <= 0x4000000)
        output[0] = 12;
    else
        output[0] = 17;
    return 0;
}

extern int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output);
int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(const int32_t *input, uint32_t *output)
{
    register const int32_t (*matrix)[4] __asm__("$19") = (const int32_t (*)[4])input;
    register volatile uint32_t *solution __asm__("$23") = output;
    register const int32_t (*row)[4] __asm__("$11");
    register int row_index __asm__("$8");
    register int following __asm__("$7");
    register int pass __asm__("$5");
    register int next __asm__("$4");
    register int other __asm__("$10");
    register int adjacent __asm__("$6");
    register const int32_t (*current)[4] __asm__("$9");
    int pivot;
    register uintptr_t pivot_offset __asm__("$3");
    register int32_t ab_y __asm__("$20");
    register int32_t ab_z __asm__("$22");
    register int32_t ab_rhs __asm__("$21");
    register int32_t ac_y __asm__("$16");
    register int32_t z_den __asm__("$17");
    register int32_t z_rhs __asm__("$18");
    register int32_t max_value __asm__("$4");
    register int32_t divisor __asm__("$2");
    register int32_t c_rhs_product __asm__("$4");
    register int32_t c_rhs_factor __asm__("$3");
    uint32_t shift;

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define CYCLIC(row, output) do {             \
    register int sum __asm__("$3") = (row) + 1; \
    register int mask __asm__("$2");         \
    KEEP_INT(sum);                           \
    mask = sum < 3;                          \
    KEEP_INT(mask);                          \
    mask = -mask;                            \
    KEEP_INT(mask);                          \
    (output) = sum & mask;                   \
} while (0)
#define ABS_IN(result, value) do {          \
    (result) = (value);                     \
    if ((value) < 0) {                     \
        (result) = -(uint32_t)(result);     \
        KEEP_INT(result);                   \
    }                                      \
    KEEP_INT(result);                       \
} while (0)

    KEEP_INT(matrix);
    KEEP_INT(solution);
    row_index = 0;
    KEEP_INT(row_index);
    row = matrix;
    KEEP_INT(row);
    following = 1;
    KEEP_INT(following);
    do {
        {
            register int mask __asm__("$2");
            __asm__("move %0,$0" : "=r"(pass) : "r"(row_index));
            pivot = row_index;
            __asm__("" : "=r"(pivot) : "0"(pivot), "r"(pass));
            __asm__("slti %0,%1,3" : "=r"(mask) : "r"(following), "r"(pivot));
            KEEP_INT(mask);
            adjacent = following & -mask;
            KEEP_INT(adjacent);
            current = row;
            KEEP_INT(current);
        }
        do {
            other = adjacent;
            if (pass == 0) {
                next = adjacent;
                KEEP_INT(next);
                CYCLIC(next, other);
            } else {
                CYCLIC(other, next);
            }
            __asm__("" : "=r"(next), "=r"(other) : "0"(next), "1"(other));
            if ((*current)[0] && matrix[next][1] && matrix[other][2])
                break;
        } while (++pass < 2);
        if (matrix[pivot][0] && matrix[next][1]) {
            int32_t usable = matrix[other][2];
            __asm__("" : "=r"(pivot) : "0"(pivot), "r"(usable));
            pivot_offset = (unsigned)pivot * sizeof(*matrix);
            if (usable)
                goto pivot_found;
        }
        ++row;
        ++row_index;
        ++following;
    } while (row_index < 3);
    pivot_offset = (unsigned)pivot * sizeof(*matrix);
pivot_found:
    KEEP_INT(pivot_offset);
    {
        register const int32_t *a __asm__("$3") = (const int32_t *)(pivot_offset + (uintptr_t)matrix);
        register const int32_t *b __asm__("$4");
        register uintptr_t offset __asm__("$4");
        register int32_t ay __asm__("$9");
        register int32_t bx __asm__("$5");
        register int32_t ax __asm__("$6");
        register int32_t az __asm__("$8");
        register int32_t ar __asm__("$7");
        register int32_t m __asm__("$2");
        register int32_t p __asm__("$16"), q __asm__("$15");
        register int32_t r __asm__("$14"), s __asm__("$13");
        register int32_t t __asm__("$12"), u __asm__("$11");
        register const int32_t *c __asm__("$3");
        register int32_t cx __asm__("$4");
        register int32_t cy_left __asm__("$10");
        register int32_t cy_right __asm__("$9");
        register int32_t cz_left __asm__("$8");
        register int32_t cz_right __asm__("$5");
        KEEP_INT(a);
        offset = (unsigned)next * sizeof(*matrix);
        KEEP_INT(offset);
        b = (const int32_t *)(offset + (uintptr_t)matrix);
        KEEP_INT(b);
        ay = a[1];
        bx = b[0];
        KEEP_INT(ay);
        KEEP_INT(bx);
        p = (uint32_t)ay * bx;
        ax = a[0];
        KEEP_INT(ax);
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[1]), "r"(p));
        q = (uint32_t)ax * m;
        __asm__("lw %0,%1" : "=r"(az) : "m"(a[2]), "r"(q));
        r = (uint32_t)az * bx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[2]), "r"(r));
        s = (uint32_t)ax * m;
        __asm__("lw %0,%1" : "=r"(ar) : "m"(a[3]), "r"(s));
        t = (uint32_t)ar * bx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[3]), "r"(t));
        u = (uint32_t)ax * m;

        {
            register uintptr_t c_offset __asm__("$3") = (unsigned)other * sizeof(*matrix);
            KEEP_INT(c_offset);
            c = (const int32_t *)(c_offset + (uintptr_t)matrix);
        }
        KEEP_INT(c);
        cx = c[0];
        KEEP_INT(cx);
        cy_left = (uint32_t)ay * cx;
        KEEP_INT(cy_left);
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[1]), "r"(cy_left));
        cy_right = (uint32_t)ax * m;
        KEEP_INT(cy_right);
        __asm__("" : "=r"(az) : "0"(az), "r"(cy_right));
        cz_left = (uint32_t)az * cx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[2]), "r"(cz_left));
        cz_right = (uint32_t)ax * m;
        KEEP_INT(cz_right);
        __asm__("" : "=r"(ar) : "0"(ar), "r"(cz_right));
        c_rhs_product = (uint32_t)ar * cx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[3]), "r"(c_rhs_product));
        /* Keep the trailing product in LO while taking the other magnitudes. */
        __asm__("nop\n\tmult %3,%4" : "=r"(c_rhs_product), "=r"(p)
                : "0"(c_rhs_product), "r"(ax), "r"(m), "1"(p));
        __asm__("" : "=r"(r), "=r"(t), "=r"(cy_left), "=r"(cz_left)
                : "0"(r), "1"(t), "2"(cy_left), "3"(cz_left), "r"(p));
        ab_y = (uint32_t)p - q;
        ab_z = (uint32_t)r - s;
        ab_rhs = (uint32_t)t - u;
        ac_y = (uint32_t)cy_left - cy_right;
        __asm__("" : "=r"(cz_right) : "0"(cz_right), "r"(ac_y));
        z_den = (uint32_t)cz_left - cz_right;
    }

    {
        register int32_t azc_y __asm__("$6");
        register int32_t azc_z __asm__("$5");
        register int32_t azc_rhs __asm__("$3");
        register int32_t azb_y __asm__("$4");
        register int32_t azb_z __asm__("$8");
        register int32_t azb_rhs __asm__("$7");
        ABS_IN(azc_z, z_den);
        ABS_IN(azb_z, ab_z);
        ABS_IN(azb_rhs, ab_rhs);
        ABS_IN(azc_y, ac_y);
        __asm__("mflo %0" : "=r"(c_rhs_factor) : "r"(c_rhs_product), "r"(azc_y));
        z_rhs = (uint32_t)c_rhs_product - c_rhs_factor;
        KEEP_INT(z_rhs);
        ABS_IN(azb_y, ab_y);
        ABS_IN(azc_rhs, z_rhs);
        if (azc_z < azc_rhs)
            azc_z = azc_rhs;
        azc_rhs = azc_y;
        if (azc_y < azc_z)
            azc_rhs = azc_z;
        azc_z = azb_rhs;
        if (azb_rhs < azc_rhs)
            azc_z = azc_rhs;
        azc_rhs = azb_z;
        if (azb_z < azc_z)
            azc_rhs = azc_z;
        max_value = azb_y;
        if (azb_y < azc_rhs)
            max_value = azc_rhs;
    }
    EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
    if (shift) {
        divisor = 1U << shift;
        KEEP_INT(divisor);
        ab_y /= divisor;
        ab_z /= divisor;
        ab_rhs /= divisor;
        ac_y /= divisor;
        z_den /= divisor;
        z_rhs /= divisor;
    }

    {
        register int32_t rhs_product __asm__("$3");
        register int32_t rhs_factor __asm__("$6");
        register int32_t rhs_abs __asm__("$3");
        register int32_t den_product __asm__("$4");
        register int32_t den_factor __asm__("$2");
        den_product = (uint32_t)ab_z * ac_y;
        KEEP_INT(den_product);
        den_factor = (uint32_t)ab_y * z_den;
        KEEP_INT(den_factor);
        rhs_product = (uint32_t)ab_rhs * ac_y;
        KEEP_INT(rhs_product);
        __asm__("nop\n\tnop\n\tmult %2,%3" : "=r"(rhs_product)
                : "0"(rhs_product), "r"(ab_y), "r"(z_rhs));
        __asm__("" : "=r"(den_product) : "0"(den_product), "r"(rhs_product));
        z_den = (uint32_t)den_product - den_factor;
        ABS_IN(max_value, z_den);
        __asm__("mflo %0" : "=r"(rhs_factor) : "r"(rhs_product), "r"(max_value));
        z_rhs = (uint32_t)rhs_product - rhs_factor;
        ABS_IN(rhs_abs, z_rhs);
        if (max_value < rhs_abs)
            max_value = rhs_abs;
    }
    EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
    if (shift) {
        divisor = 1U << shift;
        KEEP_INT(divisor);
        z_den /= divisor;
        z_rhs /= divisor;
    }

    {
        register int32_t y_den __asm__("$16") = (uint32_t)ab_y * z_den;
        register int32_t y_rhs __asm__("$20");
        register int32_t z_in_y_units __asm__("$21");
        int32_t y_cross;
        register const int32_t *first __asm__("$3");
        register uint32_t x_den __asm__("$3");
        register int32_t x_value __asm__("$2");
        register int32_t left __asm__("$2");
        register int32_t right __asm__("$3");
        register int32_t y_abs __asm__("$3");
        register int32_t z_abs __asm__("$5");
        KEEP_INT(y_den);
        left = (uint32_t)ab_rhs * z_den;
        KEEP_INT(left);
        right = (uint32_t)ab_z * z_rhs;
        KEEP_INT(right);
        __asm__("nop\n\tnop\n\tmult %2,%3" : "=r"(right)
                : "0"(right), "r"(ab_y), "r"(z_rhs));
        ABS_IN(max_value, y_den);
        y_cross = (uint32_t)left - right;
        y_rhs = y_cross;
        ABS_IN(y_abs, y_rhs);
        __asm__("mflo %0" : "=r"(z_in_y_units) : "r"(y_abs));
        ABS_IN(z_abs, z_in_y_units);
        if (y_abs < z_abs)
            y_abs = z_abs;
        if (max_value < y_abs)
            max_value = y_abs;
        EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
        if (shift) {
            divisor = 1U << shift;
            KEEP_INT(divisor);
            y_den /= divisor;
            y_rhs /= divisor;
            z_in_y_units /= divisor;
        }
        KEEP_INT(pivot);
        {
            register uintptr_t offset __asm__("$3") = (unsigned)pivot * sizeof(*matrix);
            KEEP_INT(offset);
            first = (const int32_t *)(offset + (uintptr_t)matrix);
        }
        KEEP_INT(first);
        {
            register int32_t coefficient __asm__("$2") = first[0];
            register int32_t first_product __asm__("$6");
            register int32_t constant_product __asm__("$5");
            register int32_t z_product __asm__("$6");
            register int32_t y_product __asm__("$4");
            KEEP_INT(coefficient);
            first_product = (uint32_t)coefficient * y_den;
            KEEP_INT(first_product);
            solution[0] = first_product;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[3]), "m"(solution[0]));
            constant_product = (uint32_t)coefficient * y_den;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[2]), "r"(constant_product));
            z_product = (uint32_t)coefficient * z_in_y_units;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[1]), "r"(z_product));
            y_product = (uint32_t)coefficient * y_rhs;
            x_den = solution[0];
            solution[2] = y_den;
            solution[3] = y_rhs;
            solution[4] = z_den;
            solution[5] = z_rhs;
            __asm__("" : "=r"(constant_product) : "0"(constant_product), "m"(solution[5]));
            x_value = (uint32_t)constant_product - z_product - y_product;
        }
        ((uint32_t *)solution)[1] = x_value;
        __asm__("" : : : "$30");
        if (x_den) {
            if (!solution[2])
                return 1;
            if (solution[4])
                return 0;
        }
    }
    return 1;
#undef ABS_IN
#undef CYCLIC
#undef KEEP_INT
}

/* Claude MAIN matcher round 20: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSMathINT_SolveLinear2VectorEquationForParameters: solves v2 = s*v0 + t*v1 for two parameters: takes the cross product of the first two vectors (OuterProduct0), drops the coordinate of its largest absolute component (z, else x, else y) and passes the remaining two rows of the three vectors as a 2x3 coefficient block to EGSMathINT_Solve2LinearEquationsIn2Unknowns. Fresh C; the input pointer is not const-qualified (a const pointer lets the scheduler hoist the second load above the first store) */
int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *input, uint32_t *output)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    int32_t n[4];
    int32_t c[2][3];
    int32_t i;
    int32_t t;
    int32_t m;

    OuterProduct0(input, input + 4, n);
    n[0] = __builtin_abs(n[0]);
    n[1] = __builtin_abs(n[1]);
    n[2] = __builtin_abs(n[2]);
    t = n[1];
    if (t < n[2])
        t = n[2];
    m = n[0];
    if (m < t)
        m = t;
    if (m == n[2]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4];
            c[1][i] = input[i * 4 + 1];
        }
    } else if (m == n[0]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 1];
            c[1][i] = input[i * 4 + 2];
        }
    } else {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 2];
            c[1][i] = input[i * 4];
        }
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(&c[0][0], output);
}

extern int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(
    const int32_t *input, uint32_t *output);
int32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const int32_t *input, uint32_t *output)
{
    int32_t coefficients[12];
    int32_t vector;
    for (vector = 0; vector < 4; ++vector) {
        coefficients[vector] = input[vector * 4];
        coefficients[vector + 4] = input[vector * 4 + 1];
        coefficients[vector + 8] = input[vector * 4 + 2];
    }
    return EGSMathINT_Solve3LinearEquationsIn3Unknowns(coefficients, output);
}

int32_t EGSMath_ValueLimitMagnitude(int32_t value, int32_t limit)
{
    int32_t result;
    int32_t *p = &result;

    if (value > limit || value < (limit = -limit)) {
        *p = limit;
    } else {
        *p = value;
    }
    return result;
}
