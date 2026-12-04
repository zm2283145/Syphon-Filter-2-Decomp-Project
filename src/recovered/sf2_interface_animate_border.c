#include "sf/recovered.h"

/* InterfaceAnimateBorder: SYPHON.MAP name (ported from the SF3 main-a match) (480 bytes in both games; InterfaceAnimateGrid follows with
 * the same size). Reveals the first total*step/12 segments of an interface border - each segment is one 48-byte
 * frame poly (colour 0x2C808080) and two 24-byte line polys (0x40B4645A), added to the text camera's list if not yet
 * linked - and blanks the rest (0x2C000000 / 0x40000000), unlinking them unless the system state is 1. */
void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame, uint32_t *line)
{
    extern int32_t sysState __asm__("gSystemState");
    int32_t i = 0;
    int32_t n = total * step / 12;

    for (; i < n; i++) {
        if (frame[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)frame);
        frame[3] = 0x2C808080;
        frame += 12;
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40B4645A;
        line += 6;
        if (line[0] == 0)
            EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)line);
        line[3] = 0x40B4645A;
        line += 6;
    }
    for (; i < total; i++) {
        if (sysState != 1 && frame[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)frame);
        frame[3] = 0x2C000000;
        frame += 12;
        if (sysState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
        if (sysState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
}