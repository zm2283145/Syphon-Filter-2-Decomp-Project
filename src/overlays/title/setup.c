#include "sf/recovered.h"

/* TITLE.OVL offset 0x58D8 (no map name; reached by jal from 0x801542CC and
 * through the pointer at 0x801580B8). Sets up the multiplayer menu: three text
 * windows, the multiplayer HOG stream, and character and arena unlocks from
 * gCheatInfo. */
void sf_title_setup_mp_80151228(void) {
    extern uint8_t D_8014C010[];
    extern int32_t D_801565E0;
    extern int32_t D_80156BE8;
    extern int32_t D_80157004;
    extern int32_t D_80157008;
    extern int32_t D_80157020;
    extern int32_t gCheatInfo;
    extern int32_t titleModeWord;
    extern uint8_t *mData;
    extern int32_t mMpArenasUnlocked;
    extern int32_t mMpPositions;
    extern int32_t mTitleMpMode;
    int32_t w0, w1, w2;
    int32_t cheat;

    D_80157004 = 2;
    D_80157008 = 3;
    mTitleMpMode = 0;
    mMpPositions = 1;
    D_80157020 = 1;
    titleModeWord = 0;
    D_80156BE8 = 0;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
    w0 = TextAddWindow(-0x48, -0x1B, 0x90, 0x63);
    TextSetWindowColor(w0, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w0, 0);
    *(int32_t *)(mData + 0x8004) = w0;
    w1 = TextAddWindow(-0xA0, 0x12, 0x96, 0x64);
    TextSetWindowColor(w1, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w1, -1);
    *(int32_t *)(mData + 0x8008) = w1;
    w2 = TextAddWindow(0xA, 0x12, 0x96, 0x64);
    TextSetWindowColor(w2, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w2, 1);
    *(int32_t *)(mData + 0x800C) = w2;
    {
    uint8_t *name = D_8014C010;
    EGSFileOpen((int32_t)name, (int32_t)(mData + 0x1ACC0));
    EGSFileReadHogDirectory(*(int32_t *)(mData + 0x1ACC0), (int32_t)(mData + 0x1A4C0));
    OpenHogForStreaming((int32_t)name, (int32_t)(mData + 0x1A4C0));
    }
    func_801540C0(-1);
    {
    uint8_t *d = mData;
    cheat = gCheatInfo;
    D_801565E0 = 0x06958403;
    *(int32_t *)(d + 0x19CBC) = 0x1000;
    }
    if (cheat & 0x20) D_801565E0 = 0x0EFDC407;
    if (cheat & 0x40) D_801565E0 |= 0x01002B90;
    if (cheat & 0x80) D_801565E0 |= 0x21068;
    mMpArenasUnlocked = 0x4B15E;
    if (cheat & 0x100) mMpArenasUnlocked = 0x4B1DE;
    if (cheat & 0x200) mMpArenasUnlocked |= 1;
    if (cheat & 0x400) mMpArenasUnlocked |= 0x200;
    if (cheat & 0x800) mMpArenasUnlocked |= 0x80000;
    if (cheat & 0x1000) mMpArenasUnlocked |= 0x20;
    if (cheat & 0x2000) mMpArenasUnlocked |= 0x4000;
    if (cheat & 0x4000) mMpArenasUnlocked |= 0x10000;
    if (gCheatInfo & 0x8000) mMpArenasUnlocked |= 0x400;
    if (gCheatInfo & 0x10000) mMpArenasUnlocked |= 0x20000;
    if (gCheatInfo & 0x20000) mMpArenasUnlocked |= 0x800;
}

void iSetupTally(void)
{
    typedef struct {
        uint8_t pad_00[12];
        int32_t round_ticks;
        int32_t pad_10;
        int32_t round_wins, round_deaths, round_kills;
        int32_t pad_20[2];
        int32_t matches, best_ticks, wins, deaths, kills;
        int32_t pad_3c[2];
    } SfTallyPlayer;
    typedef struct {
        uint32_t flags;
        char *text;
        uint32_t pad_08;
    } SfTallyLabel;
    extern uint8_t *mData;
    extern uint8_t tallyArena;
    extern char **tallyArenaNames;
    extern const char titleMpHogName[], tallyTimeFormat[], tallyRoundFormat[], tallyTotalFormat[];
    extern uint32_t tallyElapsedTicks;
    extern char tallyArenaText[], tallyElapsedText[], tallyShortLabels[][4];
    extern char *tallyHeaderText[2];
    extern char *tallyStatsHeading[];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    char buffer[40];
    int32_t window, index, elapsed, seconds;
    register char *heading __asm__("$6");
    register SfTallyPlayer *base __asm__("$22");
    SfTallyLabel *label = tallyLabels;
    SfTallyPlayer *player, *opponent;
    char (*shortLabel)[4];

    InterfaceSetMode(0, 9);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x1acc0));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x1acc0),
                            (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    iTallySpriteLoader((uint32_t)-1);

    strcpy(tallyArenaText, tallyArenaNames[tallyArena]);
    elapsed = tallyElapsedTicks / 20;
    label->flags = 0;
    (label++)->text = (char *)tallyHeaderText;
    sprintf(tallyElapsedText, tallyTimeFormat, elapsed / 60, elapsed % 60);
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
    index = 117;
    shortLabel = tallyShortLabels;
    do {
        label->text = *shortLabel++;
        index++;
        label->flags = 0;
        label++;
    } while (index < 122);

    window = TextAddWindow(-73, -28, 146, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    window = TextAddWindow(-168, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8008) = window;
    window = TextAddWindow(-114, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    *(int32_t *)(mData + 0x800c) = window;
    window = TextAddWindow(72, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8010) = window;
    window = TextAddWindow(126, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    base = tallyPlayers;
    *(int32_t *)(mData + 0x8014) = window;

    for (index = 0, player = base; index < 2; index++, player++) {
        int32_t offset;
        /* Keep the current record as the induction pointer. */
        __asm__("" : "=r"(player) : "0"(player));
        player->wins += player->round_wins;
        player->kills += player->round_kills;
        player->deaths += player->round_deaths;

        opponent = (SfTallyPlayer *)((1 - index) * sizeof(*base) + (uintptr_t)base);
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;

        seconds = opponent->round_ticks / 20;
        heading = tallyStatsHeading[0];
        sprintf(buffer, tallyRoundFormat, heading, player->round_wins,
                player->round_kills, player->round_deaths, seconds / 60, seconds % 60);
        offset = index * 8;
        TextAddString(*(int32_t *)(mData + offset + 0x8008), buffer, -1, 0);

        seconds = opponent->best_ticks / 20;
        heading = tallyStatsHeading[1];
        sprintf(buffer, tallyTotalFormat, heading, player->wins,
                player->kills, player->deaths, seconds / 60, seconds % 60, player->matches);
        TextAddString(*(int32_t *)(mData + offset + 0x800c), buffer, -1, 0);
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

void iInitializeQuery(void)
{
    typedef struct { int32_t kind; int32_t unknown4; SfAddress *sprite; } SfTitleRow;
    typedef struct { int32_t count; SfTitleRow *rows; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem;
    extern uint8_t *mData;
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    SfTitleModeEntry *mode = &mModes[mTitleMode];
    SfTitleRow *row = mode->rows;
    int32_t window;
    int32_t i;

    InterfaceSetMode(0, 9);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TextSetStringIntensity(row->sprite[i], 180, 180, 240);
                else
                    TextSetStringIntensity(row->sprite[i], 110, 130, 200);
            }
        }
    }
}

void iInitializeSave(void)
{
    extern int32_t titleModeWord;
    extern void titleContinueSaveInitialization(void);

    titleModeWord = 1;
    titleContinueSaveInitialization();
}

void iInitializeIntro(void)
{
    struct TitleMovieDescriptor;
    extern int32_t mCurItem;
    extern struct TitleMovieDescriptor *mStartupMovies[];
    extern uint32_t mMovieInterruptTime;
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(struct TitleMovieDescriptor *movie);
    extern void iExecuteIntro(void);

    if (mCurItem == 0) {
        UnpauseTerrainStream();
        SysPlayMovie(mStartupMovies[mCurItem]);
        mMovieInterruptTime = gSystemTick[0] + 40;
    } else {
        iExecuteIntro();
    }
}

void iInitializeChooser(void)
{
    extern int32_t titleModeWord;
    titleModeWord = 1;
}

void iInitializeVideo(void)
{
}

void iInitializeNamer(void)
{
    extern uint8_t *mData;
    extern uint8_t mFilenameLetters[8][4];
    extern SfAddress mNamerEntries;
    extern SfAddress TextReplaceString(SfAddress text, uint8_t *replacement);
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t letter = mData[i + 0x9A44];
        if (letter == 0) {
            break;
        }
        if (letter == ' ') {
            mFilenameLetters[i][1] = '_';
        } else {
            mFilenameLetters[i][1] = letter;
        }
        ((SfAddress *)(uintptr_t)(&mNamerEntries)[5])[i] =
            TextReplaceString(((SfAddress *)(uintptr_t)(&mNamerEntries)[5])[i],
                              mFilenameLetters[i]);
    }
}

void iInitializeCheckCD(void)
{
    extern int32_t mStartLevel;
    extern SfAddress titleCheckCdWindow;
    extern void SwapStart(int, int);
    int show = 0;
    SfAddress window;

    if (mStartLevel >= 8 && mStartLevel != 21)
        show = mStartLevel < 23;
    window = TextAddWindow(-50, -38, 100, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    titleCheckCdWindow = window;
    SwapStart(show, 0);
}

void iInitializeDemo(void)
{
    typedef struct TitleMovieDescriptor {
        uint16_t control_low;
        uint16_t control_high;
        uint16_t width;
        uint16_t height;
        uint16_t offset_x;
        uint16_t offset_y;
        uint32_t reserved[3];
    } TitleMovieDescriptor;
    extern uint32_t titleDemoMovieIndex;
    extern TitleMovieDescriptor *mTitleDemoMovies;
    extern void SysPlayMovie(TitleMovieDescriptor *descriptor);

    titleDemoMovieIndex++;
    if (titleDemoMovieIndex >= 2)
        titleDemoMovieIndex = 0;
    SysPlayMovie(mTitleDemoMovies + titleDemoMovieIndex);
}

/* Claude overlay matcher round co31: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iUpdateTitle: Title-menu update callback: drops the cursor off item 1 while the card state is set; while the title movie is open fades the five menu entries (disabled ones dim by 10 to 0, the current item brightens to 200, the others settle at 70), else calls iTitleMovieDone. */
void iUpdateTitle(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleMenuEntry;
    typedef struct { uint8_t unknown0[0x9A7C]; int32_t state; uint8_t unknown9A80[0x9BEC - 0x9A80]; SfTitleMenuEntry entries[5]; } SfTitleData;
    extern uint8_t movieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern SfTitleData *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t D_80156BE4[];
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (D_80156BE4[0] == 1 && mData->state != 0)
        D_80156BE4[0] = 0;
    if (movieOpenFlag) {
        for (i = 0; i < 5; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b;
            if ((i == 0 && mData->state == 6) || (i == 1 && (mData->state != 0 || !mNumSyphonFiles)) ||
                (i == 2 && mData->state != 6) || i >= 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r > 10)
                    color.r -= 10;
                else
                    color.r = 0;
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            } else {
                if (i == D_80156BE4[0]) {
                    if (color.r == 200)
                        continue;
                    if (color.r >= 190)
                        color.r = 200;
                    else
                        color.r += 10;
                } else {
                    if (color.r == 70)
                        continue;
                    if (color.r > 80)
                        color.r -= 10;
                    else if (color.r < 60)
                        color.r += 10;
                    else
                        color.r = 70;
                }
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            }
        }
    } else {
        iTitleMovieDone();
    }
}

void iUpdateIntro(void)
{
    extern uint8_t movieOpenFlag;
    extern void iExecuteIntro(void);
    if (movieOpenFlag == 0) {
        iExecuteIntro();
    }
}

void iUpdateVideo(void)
{
}

/* TITLE.OVL iUpdateNewGame and iLeaveMpOptions (SYPHON.MAP order); globals
 * decoded from the retail TITLE.OVL bytes. */
void iUpdateNewGame(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleNewGameEntry;
    typedef struct { uint8_t unknown0[0x9BEC]; SfTitleNewGameEntry entries[5]; } SfTitleData;
    extern uint8_t gMovieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (gMovieOpenFlag) {
        for (i = 0; i < 5; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b;
            if (i < 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r < 11)
                    color.r = 0;
                else
                    color.r -= 10;
            } else if (i == mCurItem + 3) {
                if (color.r == 200)
                    continue;
                if (color.r >= 190)
                    color.r = 200;
                else
                    color.r += 10;
            } else {
                if (color.r == 70)
                    continue;
                if (color.r > 80)
                    color.r -= 10;
                else if (color.r < 60)
                    color.r += 10;
                else
                    color.r = 70;
            }
            color.g = color.b = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g = color.g;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b = color.b;
        }
    } else {
        iTitleMovieDone();
    }
}

void iUpdateCheckCD(void)
{
    extern int32_t mStartLevel;
    extern int8_t gCurrentDisc;
    extern int32_t mContinueToNextLevel;
    extern int32_t mTitleMode;
    extern void iTitleStop(void);
    extern void SwapExec(void);
    int disc = 0;

    if (mStartLevel >= 8 && mStartLevel != 21)
        disc = mStartLevel < 23;
    if (gCurrentDisc == disc) {
        iTitleStop();
        if (mContinueToNextLevel)
            mTitleMode = 18;
        else
            mTitleMode = 16;
    } else {
        InterfaceSetMode(0, 9);
        SwapExec();
    }
}

void iUpdateDemo(void)
{
    extern uint8_t movieOpenFlag;
    extern void iTitlePopMode(void);
    if (movieOpenFlag == 0) {
        iTitlePopMode();
    }
}

/* title_06BB0: Fades a row of title sprites: the selected sprite brightens towards 0x40 (0x80 when highlighted, with transparency mode 4) and is added to the display, the others dim by 10 and are removed when they reach 0. */
void title_06BB0(struct TitleSprite { uint8_t pad00[0x14]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[0x11]; int32_t f28; } *s, int32_t n, int32_t sel, int32_t big)
{
    extern int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
    extern void EGSTextureSetSpriteTransparency(struct TitleSprite *s, int32_t mode);
    uint8_t c[3];
    int32_t i, max;

    for (i = 0; i < n; i++) {
        struct TitleSprite *p = &s[i];
        c[0] = p->r;
        c[1] = p->g;
        c[2] = p->b;
        if (i != sel) {
            if (c[0] != 0) {
                if (c[0] > 10) {
                    c[0] -= 10;
                } else {
                    c[0] = 0;
                    if (p->f28 != 0)
                        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)p);
                }
                c[2] = c[0];
                c[1] = c[0];
                EGSTextureSetSpriteTransparency(p, 1);
            }
        } else {
            max = big ? 0x80 : 0x40;
            if (c[0] != max) {
                if (c[0] < max - 10) {
                    c[0] += 10;
                } else {
                    if (big)
                        EGSTextureSetSpriteTransparency(p, 4);
                    c[0] = max;
                }
                c[2] = c[0];
                c[1] = c[0];
                if (p->f28 == 0)
                    EGSDisplayAddSprite((uint8_t *)gTextCamera, (uint8_t *)p);
            }
        }
        p->r = c[0];
        p->g = c[1];
        p->b = c[2];
    }
}

/* title_06D34: Multiplayer title preview update: services stream requests, then (outside the multiplayer sub-mode) shows the selected arena preview if it is loaded - dimmed in title mode 8 unless the arena is unlocked - and shows both selected player previews when their models are loaded (title_06BB0). */
void title_06D34(void)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    extern uint8_t *mData;
    extern int32_t mTitleMpMode;
    extern int32_t mTitleMode;
    extern uint32_t mMpArenasUnlocked[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint8_t D_8012A504;
    extern void CheckStreamRequests(int32_t a);
    extern void func_80152500(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    uint32_t ok;
    int32_t arena;
    int32_t player;

    CheckStreamRequests(0);
    if (mTitleMpMode == 0) {
        /* Register hint (emits no instruction): keeps the mode in v1 and the constant 8 in v0 as in retail. */
        register int32_t mode __asm__("$3") = mTitleMode;
        arena = sf_elevator_door_info_npc;
        if (mode == 8)
            ok = BitArrayTest(mMpArenasUnlocked, arena);
        else
            ok = 1;
        if (BitArrayTest(mMpArenasLoaded, arena))
            func_80152500(mData + 0x1E4C4, 20, arena, ok);
    }
    player = gGameOptionFlagsB;
    if (BitArrayTest(mMpPlayersLoaded, player))
        func_80152500(mData + 0x1E834, 28, player, 1);
    player = D_8012A504;
    if (BitArrayTest(mMpPlayersLoaded, player))
        func_80152500(mData + 0x1ED04, 28, player, 1);
}

void iUpdateLevel(void)
{
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): pops the title mode once the counter reaches its limit. */
void iTitlePopWhenCountReached(void)
{
    extern uint8_t *mData;
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52))) {
        iTitlePopMode();
    }
}
