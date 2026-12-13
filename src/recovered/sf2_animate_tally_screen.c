#include "sf/recovered.h"

/* TITLE +0xD70. Build the tally grid, then animate the two line pairs. */
uint8_t AnimateTallyScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BBD8[];
    extern uint8_t D_8014BC38[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern int32_t D_80157A58;
    extern int32_t D_80157AEC;
    extern int32_t D_801575B8;
    extern int32_t D_801575A8;
    extern int32_t D_80157738;
    extern int32_t D_80157740;
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    register uint8_t *frame __asm__("$17");
    int32_t dx, top, bottom;
    uint8_t *line = gInterface + 3272;
    register uint8_t *packets __asm__("$16");
    int32_t i;
    int32_t x;
    int32_t y;
    int32_t x0;
    int32_t x1;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_80157388;
            packets = mData + 0x19CB4;
            /* Keep the border-frame address live through packet setup. */
            __asm__ ("" : "=r"(frame) : "0"(frame));
            line = (uint8_t *)D_801578F8;
            TitleCallee_800621C4(11, D_8014BBD8, (uint32_t *)frame, (uint32_t *)line, packets);
            D_80157A58 = 0xFFA60058;
            D_80157AEC = 0xFFA6FFA8;
            TitleCallee_800621C4(9, D_8014BC38, (uint32_t *)(frame + 528), (uint32_t *)(line + 528), packets);
            D_801575B8 = 0xFFA6FFAC;
            D_801575A8 = 0xFFB0FFAC;
            D_80157738 = 0xFFA60054;
            D_80157740 = 0xFFB00054;
            line = (uint8_t *)D_80157E68;
            for (x = -163, i = 0; i < 28; i++, x += 12) {
                if (i < 8)
                    y = -81;
                else if (i < 20)
                    y = -100;
                else
                    y = -81;
                EGSDisplayBuildLineF(line, 0, (x & 0xFFFF) | ((uint32_t)y << 16), (x & 0xFFFF) | 0x5F0000);
                {
                    register int32_t depth __asm__("$2") = 5;
                    *(int16_t *)(line + 4) = depth;
                }
                line += 24;
            }
            for (x = -94, i = 0; i < 19; i++, x += 10) {
                x0 = i < 2 ? -76 : -168;
                x1 = i < 2 ? 76 : 168;
                EGSDisplayBuildLineF(line, 0, (x0 & 0xFFFF) | ((uint32_t)x << 16), x1 | ((uint32_t)x << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            line = gInterface + 3272;
            for (i = 0; i < 4; ++i) {
                EGSDisplayBuildLineF(line + i * 24, 0xB4645A, 0x04000400, 0x04000400);
                EGSDisplayAddPoly((uint8_t *)gTextCamera, line + i * 24);
            }
        } else {
            uint8_t *p;
            for (i = 0, p = line; i < 4; i++, p += 24) {
                if (*(int32_t *)p != 0)
                    EGSDisplayDeletePoly(gTextCamera, p);
            }
        }
    }

    InterfaceAnimateBorder(step, 20, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 28, 19, D_80157E68);
    top = 16 - step * 10 / 12;
    dx = step * 40 / 12;
    bottom = 16 + step * 42 / 12;
    *(int32_t *)(line + 16) = ((-120 - dx) & 0xFFFF) | 0x100000;
    *(int32_t *)(line + 20) = ((-120 + dx) & 0xFFFF) | 0x100000;
    *(int32_t *)(line + 40) = 0xFF88 | ((uint32_t)top << 16);
    *(int32_t *)(line + 44) = 0xFF88 | ((uint32_t)bottom << 16);
    *(int32_t *)(line + 64) = ((120 - dx) & 0xFFFF) | 0x100000;
    *(int32_t *)(line + 68) = ((120 + dx) & 0xFFFF) | 0x100000;
    *(int32_t *)(line + 88) = 120 | ((uint32_t)top << 16);
    *(int32_t *)(line + 92) = 120 | ((uint32_t)bottom << 16);
    return 1;
}
