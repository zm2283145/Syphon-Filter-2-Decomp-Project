#include "sf/recovered.h"

int32_t iAnimateMenu(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) EGSDisplayAddPoly((uint8_t *)gTextCamera, (p))
#define ACTIVE(p) WORD((p), 0)
#define ENABLE(n) do { if (!ACTIVE(base + (n))) ADD(base + (n)); } while (0)
#define DISABLE(n) do { if (ACTIVE(base + (n))) EGSDisplayDeletePoly(gTextCamera, base + (n)); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void InterfaceSetupBorder(int32_t, const uint8_t *, uint8_t *, uint8_t *, const uint8_t *);
    extern void InterfaceSetupGrid(uint8_t *, int, int, int, int, int, int, int, int);
    extern void InterfaceAnimateGrid(int, int, int, uint32_t *);
    extern void InterfaceAnimateBorder(int, int, uint32_t *, uint32_t *);
    extern void iInterfaceUpdateRadar(uint8_t *);
    extern uint8_t *MenuGlobal_80114920;
    extern const uint8_t D_8010A4D0[];
    uint8_t *base = iface + 3164;
    uint8_t *menu, *line;
    int32_t i, step, phase, old_count, count;

    if (!MenuGlobal_80114920)
        return show;
    if (WORD(iface, 64) < 0) {
        uint8_t active = WORD(iface, 96) == 7;
        for (i = 0; i < 6; i++) {
            if (WORD(base + i * 24, 108))
                return active;
        }
    }
    step = WORD(iface, 64);
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 64)))
        return 0;
    old_count = step > 0 ? step * 2 : 0;
    step = WORD(iface, 64);
    phase = step * 30 / 12;
    count = step * 2;
    menu = MenuGlobal_80114920;
    if (step <= 0) {
        if (show) {
            InterfaceSetupBorder(30, D_8010A4D0, menu + 19672, menu + 21112, menu + 0x1d958);
            WORD(menu, 19688) = XY(40, -80);
            WORD(menu, 19704) = XY(44, -86);
            InterfaceSetupGrid(menu + 22552, 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + 23368, 10, 8, 39, 160, -89, -3, 5, 8);
            EGSDisplayBuildLineF(base + 108, 0xf060f0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; i++)
                EGSDisplayBuildLineF(base + (108 + i * 24), 0xb4645a, 0x04000400, 0x04000400);
            ENABLE(108);
            return 1;
        }
        if (step < 0)
            return 0;
    }
    if (WORD(iface, 2316))
        iInterfaceUpdateRadar(iface);
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + 19672), (uint32_t *)(menu + 21112));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + 22552));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + 23368));
    line = menu + 21784;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + 21904;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    if (show) {
        /* Each new phase also extends the lines started in the earlier phases. */
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            ENABLE(132);
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + (phase - 26) * -56 / 4, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            ENABLE(180);
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + (phase - 10) * -115 / 20, 97);
            /* fall through */
        case 8: case 9:
            ENABLE(204);
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + (phase - 8) * 8 / 22);
            /* fall through */
        case 6: case 7:
            ENABLE(228);
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + (phase - 6) * -81 / 24);
        }
        ENABLE(156);
        WORD(base, 172) = XY(35, -95);
        WORD(base, 176) = XY(35 + phase * 78 / 30, -95);
        line = menu + 23800;
        for (i = old_count; i < count; i++)
            ADD(line + i * 24);
        if (i < 12) {
            WORD(base, 124) = WORD(line + i * 24, 16);
            WORD(base, 128) = WORD(line + i * 24, 20);
        } else {
            EGSDisplayDeletePoly(gTextCamera, base + 108);
        }
    } else {
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            i = (phase - 25) * -56 / 5;
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + i, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            i = (phase - 9) * -115 / 21;
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + i, 97);
            /* fall through */
        case 8: case 9:
            i = (phase - 8) * 8 / 22;
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + i);
            /* fall through */
        case 6: case 7:
            i = (phase - 5) * -81 / 25;
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + i);
            break;
        default:
            DISABLE(132);
            DISABLE(180);
            DISABLE(204);
            DISABLE(228);
        }
        if (step <= 0) {
            DISABLE(156);
        } else {
            i = phase * 78 / 30;
            WORD(base, 172) = XY(35, -95);
            WORD(base, 176) = XY(35 + i, -95);
        }
        {
            uint8_t *lines = menu + 23800;
            for (i = count; i < old_count; i++)
                EGSDisplayDeletePoly(gTextCamera, lines + i * 24);
        }
        DISABLE(108);
    }
    return 1;
#undef DISABLE
#undef ENABLE
#undef ACTIVE
#undef ADD
#undef XY
#undef WORD
}
