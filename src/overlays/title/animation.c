#include "sf/recovered.h"

/* TITLE.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */
void iReinitMpInfo(void)
{
    typedef struct { uint8_t unknown_00[40]; int32_t word[7]; } SfMpGameInfo68;
    extern SfMpGameInfo68 gMpGameInfo[];
    SfMpGameInfo68 *info;
    int32_t i;
    for (i = 0; i < 2; i++) {
        info = &gMpGameInfo[i];
        info->word[0] = 0;
        info->word[1] = 0;
        info->word[2] = 0;
        info->word[3] = 0;
        info->word[4] = 0;
        info->word[5] = 0;
        info->word[6] = 0;
    }
}

/* TITLE.OVL iInitializeMpMain (SYPHON.MAP), ported from the SF3 TITLE2 match;
 * SF2 relocations decoded from the retail TITLE.OVL bytes. */
uint8_t AnimateMemCardScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BA70[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void TitleCallee_800623B8(uint32_t *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    uint8_t *iface = gInterface;
    uint8_t *line = iface + 3272;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_800621C4(13, D_8014BA70, D_80157388, D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8(D_80157E68, 20, 10, -124, 120, -42, 58, 5, 6);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x440080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + 3296;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x370080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + 3296;
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(uint32_t *)(iface + 3288) = ((128 - step * 139 / 12) & 0xFFFF) | 0x440000;
    }
    InterfaceAnimateBorder(step, 13, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 20, 10, D_80157E68);
    return 1;
}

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

/* AnimateLevel: Title level-select panel animation: builds or deletes the two frame lines and animates the border and grid. */
int32_t AnimateLevel(int32_t arg0, int32_t arg1) {
    extern uint8_t D_8014BC88[];
    extern uint8_t D_80157388[];
    extern uint8_t D_801578F8[];
    extern uint8_t D_80157E68[];
    extern uint8_t *gInterface[];
    extern int32_t mData;
    uint8_t *line = gInterface[0] + 0xCC8;
    uint8_t *iface = line - 0xCC8;
    if (arg1 < 0) {
        return arg0 & 0xFF;
    }
    if (arg1 == 0) {
        if (arg0 & 0xFF) {
            TitleCallee_800621C4(0xE, (int32_t) D_8014BC88, (int32_t) D_80157388, (int32_t) D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8((int32_t) D_80157E68, 0x10, 0x12, -0x5A, 0x66, -0x5F, 0x58, 5, 6);
            iface = gInterface[0];
            line = iface + 0xCC8;
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x61FF99, 0x61FF99);
            EGSDisplayAddPoly(gTextCamera, (int32_t) line);
            line = iface + 0xCE0;
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x58FF99, 0x61FF99);
            EGSDisplayAddPoly(gTextCamera, (int32_t) line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, (int32_t) line);
            line = iface + 0xCE0;
            EGSDisplayDeletePoly(gTextCamera, (int32_t) line);
        }
    } else {
        *(int32_t *)(iface + 0xCD8) = (((-0x67 - (-(arg1 * 0x74) / 12)) & 0xFFFF) | 0x610000);
    }
    InterfaceAnimateBorder(arg1, 0xE, (int32_t) D_80157388, (int32_t) D_801578F8);
    InterfaceAnimateGrid(arg1, 0x10, 0x12, (int32_t) D_80157E68);
    return 1;
}

uint8_t AnimateTitleMode(uint8_t phase)
{
    extern int32_t mTitleMode;
    extern uint8_t AnimateTwoPlayerScreen(uint8_t phase);
    extern uint8_t AnimateLevel(uint8_t phase);
    extern uint8_t AnimateMemCardScreen(uint8_t phase);
    extern uint8_t AnimateTallyScreen(uint8_t phase);

    if (mTitleMode == 8)
        return AnimateTwoPlayerScreen(phase);
    if (mTitleMode == 9)
        return AnimateLevel(phase);
    if (mTitleMode == 13)
        return AnimateTallyScreen(phase);
    return AnimateMemCardScreen(phase);
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */
void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h)
{
    typedef struct { int16_t x, y, w, h; } SfRect16;
    extern SfRect16 mTitleSelection[6];
    SfRect16 *current = &mTitleSelection[index];
    SfRect16 *target = &mTitleSelection[index + 2];
    SfRect16 *step = &mTitleSelection[index + 4];
    ((int32_t *)target)[0] = ((x << 6) & 0xFFFF) | (y << 22);
    ((int32_t *)target)[1] = ((w << 6) & 0xFFFF) | (h << 22);
    step->x = (target->x - current->x) / 8;
    step->y = (target->y - current->y) / 8;
    step->w = (target->w - current->w) / 8;
    step->h = (target->h - current->h) / 8;
}

/* iRunSelection: Steps each selection-rectangle edge towards its target and writes the four corner coordinates. */
void iRunSelection(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelCorners {
        uint8_t unknown_00[16];
        int32_t xy[4];
    } SfTitleSelCorners;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern SfTitleSelCorners mTitleSelectionCorners[];
#define SF_ABS(v) ((v) < 0 ? -(v) : (v))
    SfTitleSelRect *current = &mTitleSelection.current[index];
    SfTitleSelRect *target = &mTitleSelection.target[index];
    SfTitleSelRect *step = &mTitleSelection.step[index];
    SfTitleSelCorners *corners;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;

    if (SF_ABS(step->c[0]) > SF_ABS(current->c[0] - target->c[0])) {
        current->c[0] = target->c[0];
        step->c[0] = 0;
    } else {
        current->c[0] += step->c[0];
    }
    if (SF_ABS(step->c[1]) > SF_ABS(current->c[1] - target->c[1])) {
        current->c[1] = target->c[1];
        step->c[1] = 0;
    } else {
        current->c[1] += step->c[1];
    }
    if (SF_ABS(step->c[2]) > SF_ABS(current->c[2] - target->c[2])) {
        current->c[2] = target->c[2];
        step->c[2] = 0;
    } else {
        current->c[2] += step->c[2];
    }
    if (SF_ABS(step->c[3]) > SF_ABS(current->c[3] - target->c[3])) {
        current->c[3] = target->c[3];
        step->c[3] = 0;
    } else {
        current->c[3] += step->c[3];
    }
    x = current->c[0] >> 6;
    y = current->c[1] >> 6;
    w = current->c[2] >> 6;
    h = current->c[3] >> 6;
    corners = &mTitleSelectionCorners[index];
    corners->xy[0] = (x & 0xffff) | (y << 16);
    corners->xy[1] = ((x + w) & 0xffff) | (y << 16);
    corners->xy[2] = (x & 0xffff) | ((y + h) << 16);
    corners->xy[3] = ((x + w) & 0xffff) | ((y + h) << 16);
#undef SF_ABS
}
