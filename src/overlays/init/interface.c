#include "sf/recovered.h"

void InitFunction_0C930(void)
{
    extern uint32_t initBlock_80114704[];
    EGSMiscMemset(initBlock_80114704, 0, 0x374);
    initBlock_80114704[3] = (uint32_t)-1;
    initBlock_80114704[4] = (uint32_t)-1;
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/*
 * iInterfaceCreateMultiplayer - INIT.OVL offset 0xC970 (nominal 0x801651E8), 912 bytes.
 * Whole allocation: the previous routine ends with jr ra/nop at the entry and
 * the next prologue starts directly at the end. Named by the January SYPHON.MAP
 * (same 0x390-byte span, between InterfaceInit and InterfaceCreate as in
 * retail). Ported from the SF3 INIT match InitFunction_0CBEC (SF3 INIT.OVL
 * +0xCBEC): same instruction stream once relocations are masked. Builds the
 * multiplayer split-screen interface block read by iInterfaceAnimateMP: frame
 * triangles, boxes, divider and tick lines, the text sprites and the score
 * strings, positioned by gSplitVertical. The constant-false flag keeps the
 * third-string path that retail still carries; with it off, the unused
 * frame, box and tick primitives are deleted again.
 */
void iInterfaceCreateMultiplayer(void)
{
    extern uint8_t *sf_mp_interface_80114a74;
    extern uint8_t gSplitVertical;
    extern char D_80158C64[];
    extern char D_80158C68[];
    extern char D_80158BC8[];
    typedef struct SfMpInterface {
        uint8_t prims[0x2D8];
        uint8_t *strings[3];
        uint8_t sprites[14][16];
    } SfMpInterface;
    extern uint8_t *TextAddPersistentString();
    extern void TextSetStringJustification();
    extern uint8_t *TextReplaceString();
    uint8_t *iface;
    uint8_t *s;
    int32_t i;
    int32_t flag = 0;

    iface = (uint8_t *)EGSMemMalloc(0x3C4);
    sf_mp_interface_80114a74 = iface;
    for (i = 0; i < 6; i++) {
        uint8_t *p = iface + 0x150 + i * 0x24;
        EGSDisplayBuildPoly3G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 4; i++) {
        uint8_t *p = iface + 0x228 + i * 0x2C;
        EGSDisplayBuildPoly4G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400, 0, 0x503028, 0x503028);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 2; i++) {
        uint8_t *p = iface + i * 0x18;
        EGSDisplayBuildLineF(p, 0x503028, 0x04000400, 0x04000400);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 2;
    }
    for (i = 0; i < 12; i++) {
        uint8_t *p = iface + 0x30 + i * 0x18;
        EGSDisplayBuildLineF(p, 0x78463C, 0x04000400, 0x04000400);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 2;
    }
    TextSpriteInitialize(iface + 0x2E4, 14);
    if (gSplitVertical)
        s = TextAddPersistentString(D_80158C64, iface + 0x2E4, -9, -0x69);
    else
        s = TextAddPersistentString(D_80158C64, iface + 0x2E4, -0x93, -8);
    TextSetStringJustification(s, 1);
    ((SfMpInterface *)iface)->strings[0] = TextReplaceString(s, D_80158BC8);
    if (gSplitVertical)
        s = TextAddPersistentString(D_80158C64, iface + 0x314, 8, 0x61);
    else
        s = TextAddPersistentString(D_80158C64, iface + 0x314, 0x93, 0);
    ((SfMpInterface *)iface)->strings[1] = TextReplaceString(s, D_80158BC8);
    if (flag) {
        ((SfMpInterface *)iface)->strings[2] = TextReplaceString(TextAddPersistentString(D_80158C68, iface + 0x344, 0, -4), D_80158BC8);
        TextSetStringJustification(((SfMpInterface *)iface)->strings[2], 0);
    } else {
        for (i = 2; i < 6; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x150 + i * 0x24);
        for (i = 2; i < 4; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x228 + i * 0x2C);
        for (i = 6; i < 12; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x30 + i * 0x18);
        ((SfMpInterface *)iface)->strings[2] = (uint8_t *)-1;
    }
}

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

void InterfaceHealthMeterTexture(uint8_t *texture)
{
    typedef struct {
        uint8_t unknown_000[20];
        int16_t clut[256];
        int16_t rect[4];
    } SfInterfaceMeterView;
    extern SfInterfaceMeterView gInterface;
    extern void memcpy(void *dest, SfAddress source, int32_t size);
    int16_t *clut;
    int32_t i;
    gInterface.rect[0] = *(int16_t *)(texture + 28);
    gInterface.rect[1] = *(int16_t *)(texture + 30);
    gInterface.rect[2] = *(int16_t *)(texture + 32);
    gInterface.rect[3] = *(int16_t *)(texture + 34);
    memcpy(gInterface.clut, *(SfAddress *)(texture + 36), gInterface.rect[2] * 2);
    clut = gInterface.clut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF) {
            *clut |= 0x8000;
        }
    }
}

int32_t SpriteInitTextureRam(void *texture, int32_t index, void *buffer)
{
    extern int32_t InitCallee_80026E00(void *texture, int32_t index, void *buffer);
    extern int32_t InitCallee_80025708(void *buffer);
    uint8_t result = !InitCallee_80026E00(texture, index, buffer);
    if (result == 1 && InitCallee_80025708(buffer)) {
        result = 0;
    }
    return result;
}

/* More INIT.OVL routines recovered by agent ovl-a (SYPHON.MAP names). */
void SpriteCreateMap(uint8_t *tim, int32_t index)
{
    typedef struct {
        uint32_t mode;
        uint16_t tpage;
        uint8_t u, v;
        uint16_t w, h;
        uint16_t clutX, clutY;
    } SfSpriteMap;
    extern SfSpriteMap gMapList[];
    SfSpriteMap *map = &gMapList[index];
    int32_t mode = *(uint32_t *)(tim + 12) & 3;
    uint32_t y = *(uint16_t *)(tim + 18);
    uint32_t x = *(uint16_t *)(tim + 16);
    int32_t tpage;
    int32_t shift;
    map->mode = mode << 24;
    tpage = (mode << 7) | ((y >> 4) & 0x10) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    map->tpage = tpage & 0x1F;
    shift = 2 - mode;
    map->u = (*(int16_t *)(tim + 16) - ((tpage & 0xF) << 6)) << shift;
    map->v = *(uint16_t *)(tim + 18);
    map->w = *(uint16_t *)(tim + 20) << shift;
    map->h = *(uint16_t *)(tim + 22);
    map->clutX = *(uint16_t *)(tim + 28);
    map->clutY = *(uint16_t *)(tim + 30);
}

int32_t SpriteSetupInterface(uint8_t *object)
{
    extern SfAddress spriteInterfaceTable_80168954[];
    extern int32_t InitCallee_80165DE8(uint8_t *object, SfAddress image, void *out);
    extern int32_t InitCallee_8002576C(void *out);
    extern void InitCallee_80165E48(void *out, int32_t index);
    extern void InitCallee_80165D48(void *out);
    uint8_t scratch[0x30];
    int32_t index;
    SfAddress *table;
    int32_t status = 0;
    index = 0;
    table = spriteInterfaceTable_80168954;
    for (; index < 0x43; index++) {
        status = InitCallee_80165DE8(object, *table, scratch);
        if ((uint8_t)status) {
            if (InitCallee_8002576C(scratch)) {
                status = 0;
            }
            InitCallee_80165E48(scratch, index);
            if (index == 0) {
                InitCallee_80165D48(scratch);
            }
        }
        ++table;
    }
    return (uint8_t)status;
}

/* SetupMultiTextures: Loads the bullet, particle and lens-flare multi-texture sets into texture RAM and records their sprite records. */
uint8_t SetupMultiTextures(void *archive, int16_t count, void *list)
{
    typedef struct SfSpriteRecord44 { uint8_t bytes[44]; } SfSpriteRecord44;
    typedef struct TextureSet { int16_t count; int16_t pad; uint8_t **names; SfSpriteRecord44 *sprites; } TextureSet;
    extern TextureSet gMultiTextures[];
    extern int32_t SpriteInitTextureRam(uint32_t archive, uint32_t name, SfSpriteRecord44 *sprite);
    extern int32_t EGSTextureLoad(uint8_t *sprite);
    extern uint8_t *gBulletTextureFnames[];
    extern uint8_t *gParticleTextureFnames[];
    extern uint8_t *gLensFlareTextureFnames[];
    TextureSet *set = (TextureSet *)list;
    uint8_t ok = 1;
    int32_t i, j, n;

    gMultiTextures[0].names = gBulletTextureFnames;
    gMultiTextures[1].names = gParticleTextureFnames;
    gMultiTextures[2].names = gLensFlareTextureFnames;
    for (j = 0; j < count; j++) {
        n = set[j].count;
        for (i = 0; i < n; i++) {
            TextureSet *entry = &set[j];
            if (*entry->names[i] != 0) {
                ok = (uint8_t)SpriteInitTextureRam((uint32_t)(uintptr_t)archive, (uint32_t)(uintptr_t)entry->names[i], &entry->sprites[i]);
                if (ok) {
                    if (EGSTextureLoad((uint8_t *)&entry->sprites[i]))
                        ok = 0;
                }
            }
        }
    }
    return ok;
}
