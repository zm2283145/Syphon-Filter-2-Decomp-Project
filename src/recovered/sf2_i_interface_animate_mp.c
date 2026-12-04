#include "sf/recovered.h"

/* iInterfaceAnimateMP: SYPHON.MAP name. Multiplayer interface reveal animation: scales the split-screen frame line
 * vertices (static tables after gInterface; sf_mp_* are authored names, split direction gSplitVertical) by step/12 along the split axis - frame lines (6 x 3),
 * boxes (4 x 4), dividers (2 x 2) and ticks (12 x 2); a non-positive step hides them (0x04000400). At step 12 the
 * two score strings are refreshed from the players' score records (capped at 999), otherwise blanked.
 * sf_str_* are authored names for the unnamed small string constants "%d" and " " in .sdata. */
void iInterfaceAnimateMP(int step)
{
    typedef struct { uint8_t pad[1324]; uint8_t *score; uint8_t pad2[44]; } PlayerRec;
    extern uint8_t gSplitVertical;
    extern uint8_t *sf_mp_interface_80114a74;
    extern int16_t sf_mp_boxes_80114a78[2][4][4][2];
    extern int16_t sf_mp_frame_80114af8[2][6][3][2];
    extern int16_t sf_mp_dividers_80114b88[2][2][2][2];
    extern int16_t sf_mp_ticks_80114ba8[2][12][2][2];
    extern PlayerRec gPlayerRecs[] __asm__("gPlayerInfo");
    extern char sf_str_percent_d_8011f150[3];
    extern char sf_str_space_8011f148[2];
    extern int32_t TextReplaceString(int32_t handle, char *text);
    extern int TextIsStringShowing(int32_t handle);
    int flag = gSplitVertical != 0;
    uint8_t *mp = sf_mp_interface_80114a74;
    int i;
    int j;
    uint32_t v;
    int16_t *e;
    uint8_t *prim;
    char buf[8];

    if (mp == 0)
        return;
    for (i = 0; i < 6; i++) {
        prim = mp + 336 + i * 36;
        for (j = 0; j < 3; j++) {
            if (step > 0) {
                e = sf_mp_frame_80114af8[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 24) = v;
                break;
            case 2:
                *(uint32_t *)(prim + 32) = v;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        prim = mp + 552 + i * 44;
        for (j = 0; j < 4; j++) {
            if (step > 0) {
                e = sf_mp_boxes_80114a78[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 24) = v;
                break;
            case 2:
                *(uint32_t *)(prim + 32) = v;
                break;
            case 3:
                *(uint32_t *)(prim + 40) = v;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        prim = mp + i * 24;
        for (j = 0; j < 2; j++) {
            if (step > 0) {
                e = sf_mp_dividers_80114b88[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 20) = v;
                break;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        prim = mp + 48 + i * 24;
        for (j = 0; j < 2; j++) {
            if (step > 0) {
                e = sf_mp_ticks_80114ba8[flag][i][j];
                if (flag)
                    v = (uint16_t)(e[0] * step / 12) | (*(uint16_t *)&e[1] << 16);
                else
                    v = *(uint16_t *)&e[0] | ((e[1] * step / 12) << 16);
            } else {
                v = 0x04000400;
            }
            switch (j) {
            case 0:
                *(uint32_t *)(prim + 16) = v;
                break;
            case 1:
                *(uint32_t *)(prim + 20) = v;
                break;
            }
        }
    }
    if (step == 12) {
        for (i = 0; i < 2; i++) {
            int n = *(int32_t *)(gPlayerRecs[i].score + 20);

            if (n >= 1000)
                n = 999;
            sprintf(buf, sf_str_percent_d_8011f150, n);
            ((int32_t *)(mp + 728))[i] = TextReplaceString(((int32_t *)(mp + 728))[i], buf);
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (TextIsStringShowing(((int32_t *)(mp + 728))[i]))
                ((int32_t *)(mp + 728))[i] = TextReplaceString(((int32_t *)(mp + 728))[i], sf_str_space_8011f148);
        }
    }
}
