#include "sf/recovered.h"

void iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(
    uint8_t *context, int32_t *local, int32_t *world, uint32_t mode)
{
    struct {
        int32_t x[4], y[4], z[4];
        volatile int16_t rotation[9];
        uint8_t pad[14];
    } scratch;
    register int32_t *input __asm__("$18") = local;
    register int32_t *output __asm__("$19") = world;
    register uint32_t direction __asm__("$16") = mode;
    register const volatile uint16_t *matrix __asm__("$2");
    register int32_t xX __asm__("$7");
    register int32_t yX __asm__("$6");
    register int32_t zX __asm__("$10");
    register int32_t xY __asm__("$5");
    register int32_t yY __asm__("$8");
    register int32_t zY __asm__("$9");
    register int32_t xZ __asm__("$4");
    register int32_t yZ __asm__("$3");
    register int32_t zZ __asm__("$2");
    register int32_t *xAxis __asm__("$6");
    register int32_t threshold __asm__("$5");
    register uint32_t finalMode __asm__("$3");

    __asm__ ("" : "=r"(input), "=r"(output), "=r"(direction)
                : "0"(input), "1"(output), "2"(direction));
    if ((uint8_t)direction == 1) {
        if (!input[0] && !input[2]) {
            output[0] = 0;
            output[1] = 0;
            output[2] = 0;
            return;
        }
    }
    if ((uint8_t)direction == 0 && !output[0] && !output[2]) {
        input[0] = 0;
        input[1] = 0;
        input[2] = 0;
        return;
    }

    matrix = **(const volatile uint16_t ***)context;
    __asm__ ("" : "=r"(matrix) : "0"(matrix));
#define SAVE_HALFWORD(v, i) do { \
        scratch.rotation[i] = v; \
        v = (uint32_t)v << 16; \
        __asm__ ("" : "=r"(v) : "0"(v) : "memory"); \
    } while (0)
    xX = matrix[0];
    SAVE_HALFWORD(xX, 0);
    yX = matrix[1];
    xX >>= 16;
    yX = -yX;
    SAVE_HALFWORD(yX, 1);
    zX = matrix[2];
    yX >>= 16;
    SAVE_HALFWORD(zX, 2);
    xY = matrix[3];
    zX >>= 16;
    xY = -xY;
    SAVE_HALFWORD(xY, 3);
    yY = matrix[4];
    xY >>= 16;
    SAVE_HALFWORD(yY, 4);
    zY = matrix[5];
    yY >>= 16;
    zY = -zY;
    SAVE_HALFWORD(zY, 5);
    xZ = matrix[6];
    zY >>= 16;
    SAVE_HALFWORD(xZ, 6);
    yZ = matrix[7];
    xZ >>= 16;
    yZ = -yZ;
    SAVE_HALFWORD(yZ, 7);
    zZ = matrix[8];
    yZ >>= 16;
    __asm__ ("" : "=r"(zZ), "=r"(yZ) : "0"(zZ), "1"(yZ));

    scratch.y[0] = yX;
    xAxis = scratch.x;
    __asm__ ("" : "=r"(xAxis) : "0"(xAxis));
    *(volatile int32_t *)&scratch.x[1] = xY;
    if (xY < 0)
        xY = -xY;
    threshold = xY < 2896;
    __asm__ ("" : "=r"(threshold) : "0"(threshold) : "memory");
    scratch.x[0] = xX;
    scratch.x[2] = xZ;
    scratch.y[1] = yY;
    scratch.y[2] = yZ;
    scratch.z[0] = zX;
    scratch.z[1] = zY;
    __asm__ ("" : : : "memory");
    SAVE_HALFWORD(zZ, 8);
    scratch.z[2] = zZ >> 16;
#undef SAVE_HALFWORD
    if (!threshold) {
        __asm__ ("" : : : "$5");
        if (zY != 0) {
            scratch.z[1] = 0;
            GTEMath_VectorNormal((uint32_t *)scratch.z, (uint32_t *)scratch.z);
        }
        scratch.x[1] = 0;
        scratch.x[0] = scratch.z[2];
        scratch.x[2] = -scratch.z[0];
    } else {
        if (*(volatile int32_t *)&scratch.x[1] != 0) {
            scratch.x[1] = 0;
            GTEMath_VectorNormal((uint32_t *)xAxis, (uint32_t *)xAxis);
        }
        scratch.z[1] = 0;
        scratch.z[0] = -scratch.x[2];
        scratch.z[2] = scratch.x[0];
    }
    finalMode = (uint8_t)direction;
    __asm__ ("" : "=r"(finalMode) : "0"(finalMode));
    if (finalMode == 1) {
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        register int32_t product __asm__("$2");
        product = EGSMathFIXMul(scratch.x[0], input[0]);
        next = scratch.x[1];
        scale = input[0];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.x[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[1] = product;
        product = EGSMathFIXMul(next, input[0]);
        next = scratch.z[0];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[2] = product;
        product = EGSMathFIXMul(next, input[2]);
        next = scratch.z[1];
        scale = input[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.z[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.z[1] = product;
        product = EGSMathFIXMul(next, input[2]);
        scratch.z[2] = product;
        output[0] = scratch.x[0] + scratch.z[0];
        output[1] = scratch.x[1] + scratch.z[1];
        output[2] = scratch.x[2] + scratch.z[2];
    } else {
        register int32_t x __asm__("$16");
        register int32_t y __asm__("$17");
        register int32_t product __asm__("$2");
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        int32_t z;
        product = EGSMathFIXMul(output[0], scratch.x[0]);
        next = output[1];
        scale = scratch.x[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[0] = x;
        input[1] = 0;
        product = EGSMathFIXMul(output[0], scratch.z[0]);
        next = output[1];
        scale = scratch.z[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[2] = x;
    }
}
