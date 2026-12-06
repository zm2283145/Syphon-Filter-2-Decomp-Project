#include "sf/recovered.h"

/* Bulk sweep round 13: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* init_0CD00: Creates or reuses one of the two interface slots and builds its camera, display packets, text sprites, weapon sprites and HUD colours. */
uint8_t *init_0CD00(int32_t arg)
{
    extern uint8_t *gInterface[2];
    extern int32_t D_8010A490[4];
    extern uint8_t D_80114918[];
    extern uint8_t D_80158BC8[];
    extern uint8_t D_80158C74[];
    extern uint8_t D_80168944[];
    extern void func_801651E8(void);
    extern void SpriteCreateMulti(uint8_t *, int32_t, uint8_t *);
    extern int32_t TextAddPersistentString(uint8_t *, uint8_t *, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, uint8_t *);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void LoadImage(uint8_t *, uint8_t *);
    uint8_t *iface;
    uint8_t *b1;
    uint8_t *b2;
    uint8_t *b3;
    uint8_t *b4;
    uint8_t *p;
    int32_t i;
    int32_t j;
    uint8_t *q;
    uint8_t *r;
    int32_t c;
    int32_t s;

    iface = (uint8_t *)EGSMemMalloc(0x14C8);
    for (i = 0; i < 2; i++) {
        if (gInterface[i] == 0) {
            iface = (uint8_t *)EGSMemMalloc(0x14C8);
            gInterface[i] = iface;
            break;
        }
        if (*(int32_t *)(gInterface[i] + 0x20) == 0) {
            iface = gInterface[i];
            *(int32_t *)iface = i;
            *(int32_t *)(iface + 0x20) = arg;
            return iface;
        }
    }
    if (i == 1) {
        func_801651E8();
    }
    *(int32_t *)iface = i;
    EGSCameraCreate(0, (const SfOffset4 *)D_80168944, 1, 0, 3, 3, 300, (SfAddress *)(iface + 0x1C));
    *(uint16_t *)(*(uint8_t **)(iface + 0x1C) + 6) &= 0xFFFE;
    *(int32_t *)(iface + 0x20) = arg;
    for (i = 0; i < 12; i++) {
        ((int32_t *)(iface + 0x24))[i] = -1;
    }
    *(int32_t *)(iface + 0x54) = -1;
    *(int32_t *)(iface + 0x5C) = 0x1000;
    *(int32_t *)(iface + 0x64) = 13;
    *(int32_t *)(iface + 0x60) = 0;
    *(int32_t *)(iface + 0x68) = 1;
    *(int32_t *)(iface + 0x6C) = 0;
    b1 = iface + 0x70;
    for (i = 0; i < 4; i++) {
        c = D_8010A490[i];
        p = b1 + i * 32;
        EGSDisplayBuildPoly4F(p, c, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
        *(int16_t *)(p + 4) = 1;
        *(int32_t *)p = 0;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
        if (i < 3) {
            for (j = 0; j < 2; j++) {
                q = b1 + 0x80 + (i * 2 + j) * 24;
                EGSDisplayBuildLineF(q, 0xE77E6B, 0x04000400, 0x04000400);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), q);
                *(int16_t *)(q + 4) = 0;
                *(int32_t *)q = 0;
                q[15] |= 2;
            }
        }
    }
    *(int32_t *)(b1 + 0x110) = -1;
    *(int32_t *)(b1 + 0x114) = -1;
    *(int32_t *)(b1 + 0x118) = -1;
    TextSpriteInitialize(b1 + 0x11C, 19);
    *(int32_t *)(b1 + 0x24C) = -1;
    *(int32_t *)(b1 + 0x250) = 0;
    *(int32_t *)(b1 + 0x270) = 0;
    b2 = iface + 0x2E4;
    *(int32_t *)b2 = 0x04000400;
    for (i = 0; i < 12; i++) {
        p = b2 + 4 + i * 128;
        *(int32_t *)p = 0;
        *(int32_t *)(p + 4) = 0;
        EGSDisplayBuildPoly4F(p + 8, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 12) = 0;
        *(int32_t *)(p + 8) = 0;
        EGSDisplayBuildPoly4G(p + 40, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 44) = 3;
        *(int16_t *)(p + 46) = 1;
        *(int32_t *)(p + 40) = 0;
        p[55] |= 2;
        EGSDisplayBuildPoly4G(p + 84, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 88) = 1;
        *(int32_t *)(p + 84) = 0;
        p[99] |= 2;
    }
    EGSDisplayBuildPoly3G(b2 + 0x604, 0xFEC4C4, 0x04000400, 0x04000400, 0x04000400, 0x75583E, 0x75583E);
    *(int32_t *)(b2 + 0x604) = 0;
    for (i = 0; i < 2; i++) {
        p = b2 + 0x628 + i * 32;
        EGSDisplayBuildPoly4F(p, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 3;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildPoly3G(b2 + 0x668, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
    *(int16_t *)(b2 + 0x66C) = 4;
    *(int32_t *)(b2 + 0x668) = 0;
    b2[0x677] |= 2;
    for (i = 0; i < 5; i++) {
        p = b2 + 0x68C + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildLineG(b2 + 0x704, 0, 0x04000400, 0x04000400, 0);
    *(int32_t *)(b2 + 0x704) = 0;
    EGSDisplayBuildPoly3G(b2 + 0x720, 0, 0x04000400, 0x04000400, 0x04000400, 0, 0);
    *(int32_t *)(b2 + 0x720) = 0;
    b3 = iface + 0xA28;
    *(int32_t *)b3 = 0;
    SpriteInit(iface + 0xA2C, 3);
    for (i = 0; i < 3; i++) {
        r = b3 + 4 + i * 44;
        *(int16_t *)(r + 4) = i << 5;
        *(int16_t *)(r + 6) = 400;
    }
    SpriteCreateMulti(b3 + 0x88, 3, b3 + 4);
    TextSpriteInitialize(b3 + 0x94, 6);
    s = TextReplaceString(TextAddPersistentString(D_80158C74, b3 + 0x94, 400, 400), D_80158BC8);
    TextSetStringIntensity(s, 208, 208, 208);
    *(int32_t *)(b3 + 0xF4) = s;
    *(int32_t *)(b3 + 0xF8) = -5;
    for (i = 0; i < 7; i++) {
        *(int32_t *)(b3 + 0x100 + i * 12) = 0;
    }
    *(int32_t *)(b3 + 0x150) = 6;
    *(int32_t *)(b3 + 0x154) = -1;
    b3[0x158] = 0;
    TextSpriteInitialize(iface + 0xB84, 12);
    *(int32_t *)(iface + 0xC44) = -1;
    *(int32_t *)(iface + 0xC48) = -1;
    *(int32_t *)(iface + 0xC4C) = -1;
    *(int32_t *)(iface + 0xC54) = 0;
    b4 = iface + 0xC5C;
    for (i = 0; i < 4; i++) {
        p = b4 + 12 + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
    }
    for (i = 0; i < 36; i++) {
        p = b4 + 108 + i * 24;
        EGSDisplayBuildLineF(p, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 26; i++) {
        p = b4 + 972 + i * 32;
        EGSDisplayBuildPoly4F(p, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 8; i++) {
        p = b4 + 1804 + i * 28;
        EGSDisplayBuildPoly3F(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 4; i++) {
        p = b4 + 2028 + i * 28;
        EGSDisplayBuildLineG(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    iInterfaceHUDColor(iface, 0x503028, 0xE77E6B, 0xD0D0D0);
    *(int32_t *)(iface + 0x14B8) = 0;
    *(int32_t *)(iface + 0x14BC) = 0;
    *(int32_t *)(iface + 0x14C0) = 0;
    *(int32_t *)(iface + 0x14C4) = 0;
    LoadImage(D_80114918, D_80114918 - 0x200);
    return iface;
}
