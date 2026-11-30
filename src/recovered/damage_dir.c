#include "sf/recovered.h"

/* Partial views of the observed damage source and position fields. */
void iDamageGetDir(const int32_t *source, const uint8_t *object, int32_t *output)
{
    const uint8_t *part = (const uint8_t *)(uintptr_t)*(const uint32_t *)(object + 8);
    const uint8_t *position = (const uint8_t *)(uintptr_t)*(const uint32_t *)(part + 12);
    int32_t point[3];
    point[0] = *(const int32_t *)(position + 20);
    point[1] = *(const int32_t *)(position + 24);
    point[2] = *(const int32_t *)(position + 28);
    point[1] = -point[1];
    output[0] = source[0] - point[0];
    output[1] = source[1] - point[1];
    output[2] = source[2] - point[2];
}
