#include "sf/recovered.h"

/* Volatile stack argument reads retain the observed retail instruction order. */
void EGSDisplayBuildPoly3F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy2;
        *(uint32_t *)(packet + 12) = color | 0x20000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = xy1;
        *(uint32_t *)(packet + 24) = last;
    }
}

void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy1;
        *(uint32_t *)(packet + 12) = color0 | 0x50000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = last;
        *(uint32_t *)(packet + 24) = color1;
    }
}

void EGSDisplayBuildPoly3G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t color1,
                           uint32_t color2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x06000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t middle_color __asm__("$8") =
            *(volatile uint32_t *)&color1;
        register uint32_t last_color __asm__("$9") =
            *(volatile uint32_t *)&color2;
        *(uint32_t *)(packet + 12) = color0 | 0x30000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 24) = xy1;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 20) = middle_color;
        *(uint32_t *)(packet + 28) = last_color;
    }
}
