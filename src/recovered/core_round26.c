#include "sf/recovered.h"

/* Operand constraints retain full-width intermediates and retail ordering. */
void iGameCameraScriptedCamGetMidPoint(const int16_t *left,
                                       const int16_t *right, int16_t *output)
{
    int32_t middle[3];
    register int32_t x __asm__("$7") = right[0];
    register int32_t left_x __asm__("$2") = left[0];
    x += left_x;
    __asm__ volatile ("" : "+r" (x) : "r" (left_x));
    middle[0] = x;
    middle[1] = right[1] + left[1];
    middle[2] = right[2] + left[2];
    x /= 2;
    middle[0] = x;
    middle[1] /= 2;
    middle[2] /= 2;
    __asm__ volatile ("" : "+r" (x));
    output[0] = x;
    {
        register int32_t y __asm__("$2") = middle[1];
        __asm__ volatile ("" : "+r" (y));
        output[1] = y;
    }
    {
        register int32_t z __asm__("$2") = middle[2];
        __asm__ volatile ("" : "+r" (z));
        output[2] = z;
    }
}
