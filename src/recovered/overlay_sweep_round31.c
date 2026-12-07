#include "sf/recovered.h"

/* Bulk sweep round 31: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* AnimateTwoPlayerScreen: Two-player title screen transition: on the first step builds the two border frames, the 28 vertical and 19 horizontal grid lines and the three header lines (or deletes the header lines when closing), then animates the border and grid, slides the header line and shows the trailing poly from step 10. */
uint8_t AnimateTwoPlayerScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BAE0[];
    extern uint8_t D_8014BB48[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern int32_t D_80157A70;
    extern int32_t D_80157A74;
    extern int32_t D_80157B30;
    extern int32_t D_80157B34;
    extern int32_t D_801575D8;
    extern int32_t D_801575E8;
    extern int32_t D_801578E0;
    extern int32_t D_801578F0;
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    register uint8_t *frame __asm__("$17"); /* register hint: retail keeps the border-frame pointer (later the second header line) in s1; emits no code */
    uint8_t *iface;
    uint8_t *line = gInterface + 3272;
    uint8_t *packets;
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
            line = (uint8_t *)D_801578F8;
            TitleCallee_800621C4(12, D_8014BAE0, (uint32_t *)frame, (uint32_t *)line, packets);
            D_80157B34 = 0x04000400;
            D_80157B30 = 0x04000400;
            D_80157A74 = 0x04000400;
            D_80157A70 = 0x04000400;
            TitleCallee_800621C4(17, D_8014BB48, (uint32_t *)(frame + 576), (uint32_t *)(line + 576), packets);
            D_801575E8 = 0xFFBCFFA5;
            D_801575D8 = 0xFFA7FFA5;
            D_801578F0 = 0xFFC9004F;
            D_801578E0 = 0xFFB0004F;
            line = (uint8_t *)D_80157E68;
            for (x = -163, i = 0; i < 28; i++, x += 12) {
                if (i < 7)
                    y = -68;
                else if (i < 19)
                    y = -100;
                else if (i == 19)
                    y = -90;
                else
                    y = -68;
                EGSDisplayBuildLineF(line, 0, (x & 0xFFFF) | (y << 16), (x & 0xFFFF) | 0x5F0000);
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            for (x = -94, i = 0; i < 19; i++, x += 10) {
                x0 = i < 3 ? -82 : -168;
                if (i == 0)
                    x1 = 62;
                else
                    x1 = i < 3 ? 72 : 168;
                EGSDisplayBuildLineF(line, 0, (x0 & 0xFFFF) | (x << 16), x1 | (x << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            iface = gInterface;
            line = iface + 3272;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x190004, 0x1D0000);
            EGSDisplayAddPoly(gTextCamera, line);
            frame = iface + 3296;
            EGSDisplayBuildLineF(frame, 0xB4645A, 0x1D0000, 0x1D0000);
            EGSDisplayAddPoly(gTextCamera, frame);
            EGSDisplayBuildLineF(iface + 3320, 0xB4645A, 0x510000, 0x55FFFC);
        } else {
            uint8_t *p;
            for (i = 0, p = line; i < 3; i++, p += 24) {
                if (*(int32_t *)p != 0)
                    EGSDisplayDeletePoly(gTextCamera, p);
            }
        }
    }
    InterfaceAnimateBorder(step, 29, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 28, 19, D_80157E68);
    *(int32_t *)(line + 44) = (step * 52 / 12 + 29) << 16;
    if (step >= 10) {
        if (*(int32_t *)(line + 48) == 0)
            EGSDisplayAddPoly(gTextCamera, line + 48);
    } else {
        if (*(int32_t *)(line + 48) != 0)
            EGSDisplayDeletePoly(gTextCamera, line + 48);
    }
    return 1;
}
