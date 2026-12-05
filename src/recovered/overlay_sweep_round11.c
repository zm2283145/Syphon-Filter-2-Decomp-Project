#include "sf/recovered.h"

/* Bulk sweep round 11: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* menu_06178: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void menu_06178(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern int32_t D_8014B03C;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80114920 + 13672) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014B128[i];
        }
        m[3].c = &MenuSource_8014B128[3];
        m[3].a = 0;
        D_8014B03C = 4;
        m[3].b = &gBriefings[4];
    }
}

/* iInitializeTitle: Resets the title cursors and selection, adds the title sprites and starts the title-screen movie, clearing hard mode and super ammo. */
void iInitializeTitle(void)
{
    extern void iKillCursor(int32_t);
    extern void SysPlayMovie(int32_t);
    extern void sf_func_8014FAE8(void);
    extern int32_t mTitleSelection[];
    extern uint8_t *mData;
    extern uint8_t *gTextCamera_l[] __asm__("gTextCamera");
    extern uint8_t gMovieOpenFlag[];
    extern int32_t mTitleScreenMovie[];
    extern uint8_t gDifficultyHard_l[] __asm__("gDifficultyHard");
    extern uint8_t gSuperAmmo_l[] __asm__("gSuperAmmo");
    int32_t i;

    iKillCursor(0);
    iKillCursor(1);
    InterfaceForceOff(0, 0);
    {
        int32_t *p = mTitleSelection;
        p[1] = 0;
        p[0] = 0;
        mTitleSelection[3] = 0;
        mTitleSelection[2] = 0;
        *(int16_t *)p = 1;
        *(int16_t *)&mTitleSelection[2] = 1;
    }
    if (*(int32_t *)(mData + 0x9C00) == 0) {
        for (i = 0; i < 5; i++)
            EGSDisplayAddSprite(gTextCamera_l[0], mData + 0x9BD8 + i * 44);
    }
    if (!gMovieOpenFlag[0]) {
        SysPlayMovie(mTitleScreenMovie[0]);
        EGSDisplayTextOverMovies(gTextCamera_l[0], 1);
        sf_func_8014FAE8();
        gDifficultyHard_l[0] = 0;
        gSuperAmmo_l[0] = 0;
    }
}

/* init_01D44: Reads a count of level-data entries, skipping 254 padding bytes, and stores each short value into a byte-indexed table. */
void init_01D44(uint8_t *s)
{
    typedef struct { uint16_t a; uint8_t b; } Ent;
    extern void iLevelDatGetShort(uint8_t *, Ent *);
    extern uint8_t D_8012B094[];
    int32_t i;
    int32_t n = *(int16_t *)s;
    Ent e;

    for (i = 0; i < n; i++) {
        while (**(uint8_t **)(s + 4) == 254)
            (*(uint8_t **)(s + 4))++;
        iLevelDatGetShort(s, &e);
        { uint8_t c = **(uint8_t * volatile *)(s + 4); (*(uint8_t **)(s + 4))++; e.b = c; }
        D_8012B094[e.b] = e.a;
    }
}

/* init_09CB0: Clears the texture page map and, for each of the two level texture files found on CD, fills the VRAM map with their sector positions. */
void init_09CB0(void)
{
    extern int16_t D_8011F1E0;
    extern void sf_func_800A3B90(void);
    extern int sprintf(char *, const char *, ...);
    extern SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
    extern int32_t CdPosToInt(const uint8_t *position);
    extern uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint8_t gTexturePageMap[2][32];
    extern uint8_t gVRAMMap[2][33][16];
    extern char D_80136BB4[];
    extern char D_80158BB0[];
    extern char D_80158BC4[];
    extern char D_80158BC8[];
    SfCdFileInfo file;
    int32_t row, i, sector;
    SfCdFileInfo *found;
    char *suffix;

    D_8011F1E0 = 0;
    sf_func_800A3B90();
    for (row = 0; row < 2; row++) {
        for (i = 31; i >= 0; i--)
            gTexturePageMap[row][i] = 0;
        sprintf(D_80136BB4, D_80158BB0, gLevelNames[gSysInfo], row ? D_80158BC4 : D_80158BC8);
        found = EGSFileSearchCD(&file, D_80136BB4);
        if (found) {
            D_8011F1E0++;
            sector = CdPosToInt((const uint8_t *)found) + 1;
            for (i = 0; i < 33; i++) {
                int32_t s = sector + i * 16;
                uint8_t *e = gVRAMMap[row][i];
                *(int32_t *)e = 0;
                CdIntToPos(s, e + 4);
                e[9] = i;
                e[10] = i;
            }
        }
    }
}

/* iSetupLevel: Builds the 21-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_801385D4[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_801582F8[];
    int32_t win;
    int32_t i;
    struct E *t = D_801582F8;

    for (i = 0; i < 21; i++) {
        t->a = 0;
        t->b = &MenuSource_801385D4[i];
        t->c = mData + 0x8020 + i * 4;
        t++;
    }
    win = TextAddWindow(-70, -88, 170, 179);
    TextSetWindowColor(win, 110, 130, 200);
    TextSetWindowJustification(win, -1);
    *(int32_t *)(mData + 0x8004) = win;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
}

/* menu_02214: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void menu_02214(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014AF00[];
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern void func_8014A67C(int32_t);
    struct MenuItem *items = D_8014AF00[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014AC30);
    TextRemoveWindowNow(MenuGlobal_8014AC3C);
    func_8014A67C(cnt);
}
