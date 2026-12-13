#include "sf/recovered.h"

/* Build vertical lines at 12-pixel intervals and horizontal lines every 10 pixels. */
void InterfaceSetupGrid(uint8_t *primitives, int32_t columns, int32_t rows, int32_t left, int32_t right,
                        int32_t inputTop, int32_t bottom, int32_t dx, int32_t dy)
{
    register uint8_t *buffer __asm__("$17") = primitives;
    int32_t i;
    int32_t pos;
    int32_t top = *(volatile int32_t *)&inputTop;

    pos = left + dx;
    for (i = 0; i < columns; i++) {
        EGSDisplayBuildLineF(buffer, 0, (uint16_t)pos | ((uint32_t)top << 16),
                             (uint16_t)pos | ((uint32_t)bottom << 16));
        {
            register int32_t type __asm__("$2") = 5;
            *(int16_t *)(buffer + 4) = type;
        }
        buffer += 24;
        pos += 12;
    }
    pos = top + dy;
    /* Preserve the original X coordinate across the row loop. */
    {
        register int32_t originX __asm__("$23") = left;
        __asm__("" : "=r"(originX) : "0"(left));
        left = originX;
    }
    for (i = 0; i < rows; i++) {
        EGSDisplayBuildLineF(buffer, 0, (left & 0xffff) | ((uint32_t)pos << 16),
                             (right & 0xffff) | ((uint32_t)pos << 16));
        *(int16_t *)(buffer + 4) = 5;
        buffer += 24;
        pos += 10;
    }
    __asm__ volatile("" : : "r"(left));
}
