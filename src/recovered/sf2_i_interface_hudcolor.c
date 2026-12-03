#include "sf/recovered.h"

/* iInterfaceHUDColor: SYPHON.MAP name (port of SF3 main-a's match; SF2 interface offsets are 4 lower). Stores the
 * dark / light / text HUD colours and re-tints every HUD primitive (semi-transparent), the three text strings, the
 * weapon sprites and the weapon name string, then requests a redraw (+3160 = 3). */
void iInterfaceHUDColor(uint8_t *iface, uint32_t dark, uint32_t light, uint32_t text)
{
#define W(p, o) (*(uint32_t *)((uint8_t *)(p) + (o)))
#define SEMI(p, o) (((uint8_t *)(p))[(o) + 3] |= 2)
    extern void TextSetStringIntensity(int handle, int r, int g, int b);
    uint8_t *col = iface + 3164;
    uint8_t *ln = iface + 112;
    uint8_t *rec = iface + 2604;
    uint8_t *hud = iface + 740;
    int r, g, b;
    int i;

    dark &= 0xFFFFFF;
    light &= 0xFFFFFF;
    text &= 0xFFFFFF;
    W(iface, 3168) = dark;
    W(iface, 3164) = light;
    W(iface, 3172) = text;
    for (i = 0; i < 2; i++) {
        W(hud, 1588 + i * 32) = dark | 0x28000000;
        SEMI(hud, 1588 + i * 32);
    }
    W(hud, 1652) = 0x30000000;
    SEMI(hud, 1652);
    W(hud, 1660) = dark;
    W(hud, 1668) = dark;
    for (i = 0; i < 5; i++) {
        W(hud, 1688 + i * 24) = light | 0x40000000;
        SEMI(hud, 1688 + i * 24);
    }
    for (i = 0; i < 4; i++) {
        W(col, 24 + i * 24) = light | 0x40000000;
        SEMI(col, 24 + i * 24);
    }
    for (i = 0; i < 6; i++) {
        W(ln, 140 + i * 24) = light | 0x40000000;
        SEMI(ln, 140 + i * 24);
    }
    W(hud, 1816) = light;
    W(hud, 1836) = light | 0x30000000;
    W(hud, 1844) = dark;
    W(hud, 1852) = dark;
    W(hud, 1808) = text | 0x50000000;
    r = ((uint8_t *)&text)[0];
    g = ((uint8_t *)&text)[1];
    b = ((uint8_t *)&text)[2];
    if (W(ln, 272) != -1)
        TextSetStringIntensity(W(ln, 272), r, g, b);
    if (W(ln, 276) != -1)
        TextSetStringIntensity(W(ln, 276), r, g, b);
    if (W(ln, 280) != -1)
        TextSetStringIntensity(W(ln, 280), r, g, b);
    for (i = 0; i < 3; i++) {
        rec[i * 44 + 20] = r;
        rec[i * 44 + 21] = g;
        rec[i * 44 + 22] = b;
    }
    TextSetStringIntensity(W(iface, 2844), r, g, b);
    W(iface, 3160) = 3;
}

