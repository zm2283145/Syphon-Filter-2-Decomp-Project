#include "sf/recovered.h"

void iRunWindowBackground(uint8_t *window)
{
    extern int16_t *iTextWindowRect(uint8_t *window);
    int16_t *rect = iTextWindowRect(window);
    uint8_t *poly = *(uint8_t **)(window + 16);
    *(uint32_t *)(poly + 16) = (uint16_t)rect[0] | (rect[1] << 16);
    *(uint32_t *)(poly + 20) = ((rect[0] + rect[2]) & 0xFFFF) | (rect[1] << 16);
    *(uint32_t *)(poly + 24) = (uint16_t)rect[0] | ((rect[1] + rect[3]) << 16);
    *(uint32_t *)(poly + 28) = ((rect[0] + rect[2]) & 0xFFFF) | ((rect[1] + rect[3]) << 16);
    if (*(SfAddress *)poly == 0) {
        EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, poly);
    }
    *(uint32_t *)(poly + 12) = (((window[6] >> 2) << 16) + ((window[5] >> 2) << 8) + (window[4] >> 2)) | 0x28000000;
    poly[15] |= 2;
}
