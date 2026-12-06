#include "sf/recovered.h"

/* Claude overlay matcher round co5: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iChangeGeneric: Generic menu item change: shows the generic instructions when this is the mode's change handler, dims the current item once the change delay has passed, wraps the new index, plays the move sound on a change, then highlights the new item and targets its rectangle (or hands an item without a string to menu_02214). */
void iChangeGeneric(int32_t item)
{
    typedef struct {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } MenuEntry12;
    typedef struct {
        int32_t count;
        MenuEntry12 *entries;
        uint8_t unknown_08[16];
        void (*change)(int32_t item);
        uint8_t unknown_1C[4];
    } MenuMode32;
    extern int32_t mMenuMode;
    extern MenuMode32 mMenuModes[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern uint32_t SysTick[] __asm__("gSystemTick");
    extern void iDrawInstructions(int32_t first, int32_t second);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void MenuFunction_00EEC(SfAddress rect);
    extern void menu_02214(int32_t item);
    extern void iChangeGeneric(int32_t item);
    MenuMode32 *mode = &mMenuModes[mMenuMode];
    MenuEntry12 *entry;

    if (mode->change == iChangeGeneric) {
        iDrawInstructions(0, 4);
    }
    if (SysTick[0] >= mMenuChangeTime && mCurItem < mode->count) {
        MenuEntry12 *cur = &mode->entries[mCurItem];
        if (cur->strings[0] != (SfAddress)-1) {
            TextSetStringIntensity(cur->strings[0], 110, 130, 200);
        }
    }
    if (item == 127) {
        return;
    }
    if (item < 0) {
        item = mode->count - 1;
    } else if (item >= mode->count) {
        item = 0;
    }
    if (mCurItem != item) {
        SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
    if (SysTick[0] >= mMenuChangeTime) {
        entry = &mode->entries[item];
        if (entry->strings[0] != (SfAddress)-1) {
            MenuFunction_00EEC(TextStringRect(entry->strings[0], 0));
            TextSetStringIntensity(entry->strings[0], 180, 180, 240);
        } else {
            menu_02214(item);
        }
    }
}

/* iDrawInstructions: Instruction line: when the requested pair differs from the one shown, records it, removes the instruction window's string (slowly for 10 = none, else at once), and unless 10 builds the line (text[which] or text[which] / text[detail] through D_801423F0), sets justification and colour, adds it with noise and moves line 9 to (0x60, 0x58). The constant 10 in the window-removal test takes $v1 in retail; a local register hint (register ... __asm__("$3")) reproduces that allocation and emits no extra code (same documented technique as SF3's iDrawInstructions, da2116a). */
void iDrawInstructions(int32_t which, int32_t detail)
{
    extern int32_t MenuGlobal_8014B0D8[];
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014AC38;
    extern uint8_t *MenuGlobal_80114920;
    extern char *D_8014B5CC[];
    extern char D_801423F0[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, void *font);
    extern void TextStringMakeNoise(int32_t string, int32_t noise);
    extern int32_t TextStringLength(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    int32_t *last = MenuGlobal_8014B0D8;
    char text[40];
    int32_t string;
    void *font;
    char *name;

    if (*last == which && MenuGlobal_8014B0DC == detail)
        return;
    *last = which;
    MenuGlobal_8014B0DC = detail;
    if (MenuGlobal_8014AC38 != -1) {
        register int32_t none __asm__("$3") = 10;
        if (which == none)
            TextRemoveWindow(MenuGlobal_8014AC38);
        else
            TextRemoveWindowNow(MenuGlobal_8014AC38);
    }
    if (which == 10)
        return;
    name = D_8014B5CC[which];
    if (detail != 10)
        sprintf(text, D_801423F0, name, D_8014B5CC[detail]);
    else
        strcpy(text, name);
    font = MenuGlobal_80114920 + 0x4b48;
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    TextSetWindowColor(MenuGlobal_8014AC38, 130, 160, 200);
    string = TextAddString(MenuGlobal_8014AC38, text, -1, font);
    TextStringMakeNoise(string, 1);
    TextStringLength(string, 1);
    if (which == 9)
        TextMoveString(string, 0x60, 0x58);
}

/* title_078FC: Multiplayer title controller handler for one player: picks the player's mode (shared mode 0 until the player moves to his own column), moves the cursor up/down with wrap-around and column hand-over (mode 0 to the player's own mode when the arena list allows it, modes 2-3 back to the shared column when the other player is there), sends left/right to the mode's adjust handler, passes modes 4-5 to iProgramMpController, and handles the back button (leave or pop the title mode) and the select / last-item buttons. */
void title_078FC(int32_t player, uint32_t pressed)
{
    struct MpMode { int32_t count; void *entries; void (*execute)(); void (*change)(); void (*adjust)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern int32_t mMpPositions[];
    extern struct MpMode mMpModes[];
    extern uint32_t mMpArenasUnlocked[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint32_t mNewMenu;
    extern uint8_t *mData;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iProgramMpController(int32_t player, uint32_t pressed);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    extern void iLeaveMpOptions(int32_t player);
    extern void iTitlePopMode(void);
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
    int32_t pos = mMpPositions[player];
    uint32_t mode;
    struct MpMode *m;
    int32_t item;

    if (pos == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    m = &mMpModes[mode];
    if (pressed & 0xF000) {
        item = 1000;
        if (BitArrayTest(&pressed, 12))
            item = TitleCurItem[player] - 1;
        else if (BitArrayTest(&pressed, 14))
            item = TitleCurItem[player] + 1;
        if (item != 1000) {
        if (item < 0) {
            switch (mode) {
            case 0:
                m->change(player, 1000);
                if (TitleCurItem[player] == 0 && !BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc))
                    return;
                mMpPositions[player] = 1;
                m = &mMpModes[mTitleMpMode[player + 1]];
                break;
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = m->count - 1;
        } else if (item >= m->count) {
            if (mode == 0) {
                mMpPositions[player] = 1;
                m->change(player, 1000);
                m = &mMpModes[mTitleMpMode[player + 1]];
            } else switch (mode) {
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = 0;
        }
        m->change(player, item);
        } else if (m->adjust) {
            if (BitArrayTest(&pressed, 15))
                m->adjust(player, -1);
            else if (BitArrayTest(&pressed, 13))
                m->adjust(player, 1);
        }
        return;
    }
    if (mode - 4 < 2) {
        iProgramMpController(player, pressed);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        SysPlaySong(5, 0, 0, 0);
        if (BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc)) {
            if (pos == 0) {
                if (mode == 0) {
                    mMpPositions[player] = 1;
                    iChangeMpGeneric(player, 0, 0);
                } else {
                    iLeaveMpOptions(player);
                    mTitleMpMode[0] = 0;
                    TitleCurItem[player] = 2;
                    mNewMenu |= 1;
                }
            } else if (mode - 2 < 2) {
                iTitlePopMode();
                EGSFileClose((SfAddress *)(mData + 0x1ACC0));
            } else {
                mTitleMpMode[player + 1] = player + 2;
                TitleCurItem[player] = 4;
                mNewMenu |= 1 << (player + 1);
            }
        }
        return;
    }
    if (BitArrayTest(&pressed, 6)) {
        m->execute(player);
    } else if (BitArrayTest(&pressed, 11)) {
        if (mode - 2 < 2) {
            m->change(player, m->count - 1);
            m->execute(player);
        }
    }
}

/* InitFunction_037B0: Level model lookup: registers the infrared model when one is named, then for every game-object model entry tries the primary and secondary model names in the permanent hog with three extensions in turn, falling back to a 0xBADBAD00-marked placeholder and a default extension; finally posts a 'create' message for every game object, first those of type 0x6C and then the rest. */
void InitFunction_037B0(void)
{
    struct ModelInfo { int32_t unk0; char *name; void *model; char *name2; void *model2; };
    extern char *InitGlobal_80168AE4;
    extern SfAddress sf_level_permanent_hog_word;
    extern int32_t D_8011F560;
    extern struct ModelInfo *gameObjectsModelInfo;
    extern int32_t gLevelGameObjCount;
    extern char D_80158B08[];
    extern char D_80158B10[];
    extern char D_80158B18[];
    extern char D_80158B20[];
    extern int32_t EGSHogGetBlockByName();
    extern char *strcat(char *a, const char *b);
    SfAddress model;
    int16_t i;
    struct Marker { uint32_t magic; } *mem;
    struct Marker *mem2;
    struct ModelInfo *p;

    if (InitGlobal_80168AE4 && !EGSHogGetBlockByName(sf_level_permanent_hog_word, InitGlobal_80168AE4, &model))
        EGSDisplayRegisterInfraredModel(model);
    for (i = 0; i < D_8011F560; i++) {
        if (gameObjectsModelInfo[i].name[0]) {
            gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name, D_80158B08);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name, D_80158B10);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                    gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name, D_80158B18);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                        mem = (struct Marker *)EGSMemMalloc(0x28);
                        mem->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                        if (strcmp(gameObjectsModelInfo[i].name, D_80158B20) == 0)
                            strcat(gameObjectsModelInfo[i].name, D_80158B08);
                        else
                            strcat(gameObjectsModelInfo[i].name, D_80158B10);
                        gameObjectsModelInfo[i].model = mem;
                    }
                }
            }
        }
        if (gameObjectsModelInfo[i].name2[0]) {
            gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name2, D_80158B08);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name2, D_80158B10);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                    gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name2, D_80158B18);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                        mem2 = (struct Marker *)EGSMemMalloc(0x28);
                        mem2->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                        strcat(gameObjectsModelInfo[i].name2, D_80158B10);
                        gameObjectsModelInfo[i].model2 = mem2;
                    }
                }
            }
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] == 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] != 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
}
