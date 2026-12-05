#include "sf/recovered.h"

/* Bulk sweep round 10: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iMenuSetMenu: Switches the active menu: calls the leave and enter hooks, rebuilds the menu text window and strings, and updates the interface mode and menu music. */
void iMenuSetMenu(int32_t mode) {
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014AEDC;
    extern uint8_t mPrevMenuDepth;
    extern int32_t MenuGlobal_8014B1B4[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern uint8_t D_8014AEEC[];
    extern struct SF2MenuStack2 { uint8_t item; uint8_t mode; } D_8014B388[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern char D_801423FC[];
    int32_t old = mMenuMode;
    struct SF2MenuMode32 *cur = &mMenuModes[old];
    struct SF2MenuMode32 *dst = &mMenuModes[mode];

    InterfaceSetMode(0, 7);
    MenuGlobal_80114920[0x1D958] = 0x96;
    if (cur->leave != 0 && (mode != 0 || old != D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]))
        cur->leave(mode);
    if (old == 0) {
        uint8_t next = D_8014AEEC[mCurItem];
        if (mMenuModes[next].leave != 0 && mode != next)
            mMenuModes[next].leave(mode);
    } else if (MenuGlobal_8014B1B4[0] != -1 && old != 5 && mode != 5) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014B1B4[0], D_801423FC));
        MenuGlobal_8014B1B4[0] = -1;
    }
    if (mode == 0 && old == D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]) {
        if (cur->enter != 0)
            cur->enter(0x7F);
        mMenuMode = 0;
    } else if (old == 0 && mode == D_8014AEEC[mCurItem]) {
        mCurItem = 0;
        mMenuMode = mode;
        if (dst->enter != 0)
            dst->enter(0);
    } else {
        TextRemoveWindow(MenuGlobal_8014AC30);
        TextRemoveWindow(MenuGlobal_8014AC3C);
        mCurItem = 0;
        mMenuMode = mode;
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    TextSetWindowColor(MenuGlobal_8014AC30, 0x6E, 0x82, 0xC8);
    if (mode == 5 && MenuGlobal_8014AEDC != 1)
        TextSetWindowJustification(MenuGlobal_8014AC30, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014AC30, -1);
    SysPlaySong(5, 1, 0, 0);
}

/* EGSAnimHMDCreate: Allocates and initialises an animated HMD record: links it to its master animation, clears its state bitfields and creates its frame. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        uint32_t half20 : 16;
        uint32_t byte22 : 8;
        uint32_t bit24 : 1;
        uint32_t bits25 : 7;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner hmdMin;
    extern SfHmdBoxCorner hmdMax;
    extern SfHmdMaster *FindMasterAnim(void *model, SfHmdAnim *anim, int32_t flags);
    extern void EGSAnimHMDLink(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = hmdMin;
    master->max = hmdMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 128;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->byte22 = 0;
    anim->bit24 = 0;
    anim->bits25 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->pad0a = 0;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    EGSAnimHMDLink(anim, model, animations, link);
    *out = anim;
    return 0;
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
