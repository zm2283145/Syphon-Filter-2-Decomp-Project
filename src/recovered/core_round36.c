#include "sf/recovered.h"

uint32_t SaveVerifyData(const uint32_t *data)
{
    register uint32_t sum __asm__("$6") = 0;
    register uint32_t checksum __asm__("$5");
    const uint32_t *end = data + 0xcde;
    register uint32_t expected __asm__("$3");
    register uint32_t result __asm__("$2");
    __asm__("" : "=r"(sum) : "0"(sum));
    checksum = 0;
    while (data < end) {
        uint32_t value = *data++;
        sum += value;
        checksum ^= value;
    }
    expected = *data++;
    result = 0;
    if (expected == checksum) {
        result = *data == sum;
    }
    return result;
}

uint32_t EGSGeometry_GetDistancePoint2Plane(const uint32_t *point,
                                           const uint32_t *plane,
                                           uint32_t *output)
{
    uint32_t delta[3];
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    delta[0] = point[0] - plane[0];
    delta[1] = point[1] - plane[1];
    delta[2] = point[2] - plane[2];
    first = (uint32_t)EGSMathFIXMul((int32_t)delta[0], (int32_t)plane[4]);
    second = (uint32_t)EGSMathFIXMul((int32_t)delta[1], (int32_t)plane[5]);
    third = (uint32_t)EGSMathFIXMul((int32_t)delta[2], (int32_t)plane[6]);
    /* Keep both earlier products live through the third call. */
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    *output = first;
    return 0;
}
