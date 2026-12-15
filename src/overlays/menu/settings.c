#include "sf/recovered.h"

void iChangeVertCentering(void)
{
}

/* iChangeWeapon: Weapon-select change handler: hides the current item's sprite if shown, runs the generic change step and redraws instructions; unless the direction is 0x7F, re-adds the sprite for the newly selected weapon and either builds/updates the persistent rounds string (weapons whose gWeaponInfo byte +0xD is set) or clears and removes it. */
void iChangeWeapon(int32_t direction)
{
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t mCurItem;
    extern uint32_t gPlayerInfo;
    extern uint8_t gWeaponInfo[][36];
    extern int32_t MenuGlobal_8014B1B4[];
    extern char *D_8014B644;
    extern char D_801423FC[];
    extern void iChangeGeneric(int32_t direction);
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t MenuFunction_01F44(int32_t item);
    extern void WeaponMakeRoundsString(uint32_t player, int32_t weapon, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextRemoveString(int32_t string);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint8_t **base = MenuGlobal_80114920;
    uint8_t *sprites = *base + 0x1cff4;
    uint32_t player = gPlayerInfo;
    int32_t weapon;
    void *font;
    char text[24];

    if (*(int32_t *)(sprites + mCurItem * 44 + 0x28) != 0)
        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    iChangeGeneric(direction);
    iDrawInstructions(0, 4);
    if (direction == 0x7f)
        return;
    weapon = MenuFunction_01F44(mCurItem);
    EGSDisplayAddSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    if (gWeaponInfo[weapon][0xd] != 0) {
        int32_t *handle;
        font = *base + 0x4a58;
        strcpy(text, D_8014B644);
        WeaponMakeRoundsString(player, weapon, text + 6);
        handle = MenuGlobal_8014B1B4;
        if (*handle != -1) {
            *handle = TextReplaceString(*handle, text);
        } else {
            *handle = TextAddPersistentString(text, font, 0x31, -0x54);
            TextSetStringIntensity(*handle, 110, 130, 200);
        }
    } else {
        int32_t *handle = MenuGlobal_8014B1B4;
        if (*handle != -1) {
            int32_t string = *handle;
            *handle = -1;
            TextRemoveString(TextReplaceString(string, D_801423FC));
        }
    }
}

void MenuFunction_030C8(void)
{
    extern SfAddress menuHeap_80114920;
    extern void MenuCallee_80143BA8(void *slot);
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_80114920 + 0x5F9C);
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_80143BA8(slot);
}

void sf_func_80145268(void) {
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; };
    struct MenuBlk {
        uint8_t p0[0x5F68];
        uint8_t polyA[0x18];
        uint8_t polyB[0x1CF9C - 0x5F80];
        struct MenuSpr spr[2];
        uint8_t p1[0x1D2B4 - 0x1CFF4];
        int32_t polyC[8];
        int32_t polyD[8];
        struct MenuPq pq[9];
    };
    extern int32_t D_8014B1D8[];
    extern struct MenuBlk *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC44;
    extern uint8_t D_80142178[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetTargetRect(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80114920;
    cam = gTextCamera;
    if (!(MenuGlobal_8014AC44 & 0x80)) {
        StreamSynchronous();
    }
    for (i = 0; i < 2; i++) {
        if (base->spr[i].active != 0) {
            EGSDisplayDeleteSprite((uint8_t *)cam, (uint8_t *)&base->spr[i]);
        }
    }
    if (base->polyC[0] != 0) {
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyC);
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyD);
        EGSDisplayDeletePoly(cam, base->polyA);
        EGSDisplayDeletePoly(cam, base->polyB);
    }
    for (i = 0; i < 9; i++) {
        if (*(int32_t *)((uint8_t *)base + i * 0x40 + 0x1D2F4) != 0) {
            uint8_t *p = (uint8_t *)base + 0x1D2F4 + i * 0x40;
            EGSDisplayDeletePoly(cam, p);
            EGSDisplayDeletePoly(cam, p + 0x20);
        }
    }
    for (j = 0; j < 6; j++) {
        TextSetStringIntensity(D_8014B1D8[j], 0x6E, 0x82, 0xC8);
    }
    iSetTargetRect(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80142178);
}

/* iLeaveCentering: Leaves the screen-centering menu: deletes the centering poly from the text camera, resets the six centering strings' intensities (the last one highlighted), shifts POSITION by the change between the old and new screen offset, stores the new offset and clears bit 0 of MenuGlobal_80120906. */
void iLeaveCentering(void)
{
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t D_8014B1D8[];
    extern uint16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80120906;
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint32_t i;
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80114920 + 0x1D538);
    for (i = 0; i < 6; i++) {
        if (i == 5)
            TextSetStringIntensity(D_8014B1D8[i], 180, 180, 240);
        else
            TextSetStringIntensity(D_8014B1D8[i], 110, 130, 200);
    }
    POSITION[0] -= gScreenOffset[0] - mCurItem[0];
    POSITION[1] -= gScreenOffset[1] - mCurItem[1];
    gScreenOffset[0] = mCurItem[0];
    gScreenOffset[1] = mCurItem[1];
    MenuGlobal_80120906 &= 0xfffe;
}

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern SfAddress MenuGlobal_8011F9C4;
    extern void MenuCallee_800A40C0(void);
    extern void MenuCallee_8001285C(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014AC44 & 0x40)) {
        MenuCallee_800A40C0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x1CFF4);
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}

int32_t iWhichCheat(int32_t item)
{
    extern uint32_t gCheatInfo;
    if (gCheatInfo & 1) {
        if (item == 0)
            return 0;
        item--;
    }
    if (gCheatInfo & 2) {
        if (item == 0)
            return 1;
        item--;
    }
    if (gCheatInfo & 4) {
        if (item == 0)
            return 2;
        item--;
    }
    if (gCheatInfo & 8) {
        if (item == 0)
            return 3;
        item--;
    }
    if (gCheatInfo & 16) {
        if (item == 0)
            return 4;
    }
    return -1;
}

void iMenuSetCheat(int32_t direction)
{
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[28];
    } mMenuModes[];
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mCheatMenuEntries[];
    extern uint8_t gSuperAmmo;
    extern int32_t iWhichCheat(int32_t item);
    extern void iChangeGeneric(int32_t direction);
    extern void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected);
    extern void iDrawInstructions(int32_t first, int32_t second);
    if (mMenuModes[1].count > 0) {
        if (iWhichCheat(mCurItem) == 2)
            iMenuSetOnOffItem(&mCheatMenuEntries[mCurItem], gSuperAmmo, 0);
        iChangeGeneric(direction);
        if (iWhichCheat(mCurItem) == 2) {
            iMenuSetOnOffItem(&mCheatMenuEntries[mCurItem], gSuperAmmo, 1);
            iDrawInstructions(4, 10);
        } else {
            iDrawInstructions(0, 4);
        }
    } else {
        iDrawInstructions(4, 10);
    }
}

int32_t MenuFunction_03648(void)
{
    extern int32_t menuSelection_8014AC40;
    extern uint8_t menuItems_8014B1F8[];
    extern uint8_t menuEnabled_8011F694;
    extern void MenuCallee_801437B4(uint8_t *item, int32_t state, int32_t mode);
    extern void InitCallee_8008D21C(int32_t sound, int32_t value, int32_t a, int32_t b);
    extern int32_t MenuCallee_801455E0(int32_t selection);
    int32_t selection = menuSelection_8014AC40;
    uint8_t *item = menuItems_8014B1F8 + selection * 12;
    int32_t type = *(int32_t *)item;
    if (type == 2 || type == 3) {
        int32_t status;
        MenuCallee_801437B4(item, 1, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 2) {
            menuEnabled_8011F694 = 1;
        }
        return 1;
    }
    return 0;
}

int32_t MenuFunction_036E4(void)
{
    extern int32_t menuSelection_8014AC40;
    extern uint8_t menuItems_8014B1F8[];
    extern uint8_t menuEnabled_8011F694;
    extern void MenuCallee_801437B4(uint8_t *item, int32_t state, int32_t mode);
    extern void InitCallee_8008D21C(int32_t sound, int32_t value, int32_t a, int32_t b);
    extern int32_t MenuCallee_801455E0(int32_t selection);
    int32_t selection = menuSelection_8014AC40;
    uint8_t *item = menuItems_8014B1F8 + selection * 12;
    int32_t type = *(int32_t *)item;
    if (type == 2 || type == 3) {
        int32_t status;
        MenuCallee_801437B4(item, 0, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 2) {
            menuEnabled_8011F694 = 0;
        }
        return 1;
    }
    return 0;
}

/* iMenuSetOption: Sound options item handler: deselects the current volume slider (restoring the music excite level) or redraws the stereo on/off item, runs the generic item change, shows the matching instruction line, then selects the new slider and plays its preview (sfx, music or XA) or redraws the stereo item. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80114920;
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void MenuFunction_00458(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void iMenuVolumeSfx(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuFunction_03AB4(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80114920 + 0x5f9c;
    }
    struct MenuItem *item = &mOptionMenuEntries[mCurItem];

    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 0);
        if (snd_GetGlobalExcite() < 10)
            SysSetMusicExciteLevel(10);
        MenuFunction_00458();
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 0);
        break;
    }
    iChangeGeneric(button);
    if (button == 127)
        return;
    if (mCurItem < 4 || mCurItem >= 8)
        iDrawInstructions(0, 4);
    else
        iDrawInstructions(4, 10);
    item = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 1);
        switch (mCurItem) {
        case 4:
            iMenuVolumeSfx();
            break;
        case 5:
            MenuFunction_03A6C();
            break;
        case 6:
            MenuFunction_03AB4();
            break;
        }
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

/* iMenuVolumeSfx: Sound-effect volume preview: pauses the sound system, and at most once per weapon fire-rate interval plays effect 0x17 at the player's position; stops any playing XA stream. */
void iMenuVolumeSfx(void)
{
    struct Pos { int32_t vx, vy, vz, pad; };
    extern uint8_t *MenuGlobal_80114920;

    extern uint8_t *gPlayerInfo;
    extern uint32_t gTick __asm__("gSystemTick");
    extern void SysPauseSound(int32_t pause);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern int32_t WeaponGetPlayerFireRate(int32_t player);
    extern void SysStopXA(void);
    uint32_t *next;
    struct Pos pos;

    next = (uint32_t *)(MenuGlobal_80114920 + 0x1D534);
    SysPauseSound(0);
    if (*next <= gTick) {
        pos = **(struct Pos **)(gPlayerInfo + 0xC);
        SysPlaySong(1, 0x17, 0, (int32_t *)&pos);
        *next = gTick + WeaponGetPlayerFireRate(1);
    }
    if ((uint8_t)SysSoundIsXAPlaying())
        SysStopXA();
}

void MenuFunction_03A6C(void)
{
    extern void MenuCallee_8008D7A0(uint32_t mode);
    extern void MenuCallee_8008D4B8(uint32_t mode, uint32_t value);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008DF60(void);
    MenuCallee_8008D7A0(0);
    MenuCallee_8008D4B8(1, 23);
    if (MenuCallee_8008D804())
        MenuCallee_8008DF60();
}

void MenuFunction_03AB4(void)
{
    extern void MenuCallee_8008D7A0(int32_t mode);
    extern void MenuCallee_8008E0A0(int32_t mode);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008D4B8(int32_t a, int32_t b);
    extern int8_t menuFlag_8011F608;
    extern void MenuCallee_8008DBE4(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    int32_t choice;
    MenuCallee_8008D7A0(0);
    MenuCallee_8008E0A0(2);
    if (MenuCallee_8008D804() == 0) {
        MenuCallee_8008D4B8(1, 0x17);
        choice = 0x17B;
        if (menuFlag_8011F608 == 0) {
            choice = 0xB;
        }
        MenuCallee_8008DBE4(choice, 0, 0, 0, 0x50);
    }
}

void iMenuOptionVolumeChange(int32_t delta)
{
    extern int32_t mCurItem;
    extern uint8_t gInterface[];
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void iMenuChangeSlider(uint8_t *widget, int32_t amount);
    extern void iMenuVolumeXA(void);
    int32_t channel = mCurItem - 4;
    int16_t volume = SysSoundGetMasterVolume(channel) + delta;
    uint8_t *sliders;
    if (volume <= 0)
        volume = 1;
    if (volume >= 128)
        volume = 127;
    SysSoundSetMasterVolume(channel, volume);
    sliders = (uint8_t *)(*(SfAddress *)(gInterface + 0x21c) + 0x5f9c);
    iMenuChangeSlider(sliders + channel * 112, volume);
    if (channel == 2 && !(uint8_t)SysSoundIsXAPlaying())
        iMenuVolumeXA();
}

int32_t iMenuOptionChange(int32_t direction)
{
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mOptionMenuEntries[];
    extern void iMenuOptionVolumeChange(int32_t direction);
    extern void iMenuVolumeSfx(void);
    extern void iMenuVolumeMusic(void);
    extern void iMenuVolumeXA(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected);
    struct SF2MenuEntry12 *entry = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeSfx();
        return 1;
    case 5:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeMusic();
        return 1;
    case 6:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeXA();
        return 1;
    case 7:
        SysPlaySong(5, 2, 0, 0);
        direction = direction > 0;
        SysSoundSetStereoFlag(direction);
        iMenuSetOnOffItem(entry, direction, 1);
        return 1;
    }
    return 0;
}

/* iMenuSetController: Controller options page handler: dims the previously selected item (on/off items for vibration, the player's stick setting and D_8012A90D, intensity changes for the button rows), remaps the incoming selection (13 wraps back to 26-current, page wrap between items 5 and 14 when MenuFunction_04014 reports the long list, 4 maps to 8-current), selects it with iChangeGeneric, draws the matching instructions, then highlights the new item. */
void iMenuSetController(int32_t button)
{
    struct MenuText { int32_t string0; int32_t string1; int32_t string2; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t mCurItem;
    extern struct MenuItem D_8014AE0C[];
    extern uint8_t D_8012A90D;
    extern uint8_t **gPlayerInfo;
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int32_t MenuFunction_04014(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    struct MenuItem *item = &D_8014AE0C[mCurItem];
    int32_t which;

    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xdc) + 0x18) & 1, 0);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012A90D, 0);
        break;
    case 14:
        TextSetStringIntensity(item->text->string2, 0x6e, 0x82, 0xc8);
    default:
        TextSetStringIntensity(item->text->string1, 0x6e, 0x82, 0xc8);
        break;
    }
    if (button == 13)
        button = 26 - mCurItem;
    else if (MenuFunction_04014()) {
        if (button < 5)
            button = 14;
        else if (button >= 15)
            button = 5;
    } else if (button == 4)
        button = 8 - mCurItem;
    iChangeGeneric(button);
    if (mCurItem == 14)
        which = 0;
    else if (mCurItem >= 5)
        which = 7;
    else
        which = 4;
    iDrawInstructions(which, 10);
    item = &D_8014AE0C[mCurItem];
    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 1);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xdc) + 0x18) & 1, 1);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012A90D, 1);
        break;
    case 4:
        break;
    case 14:
        TextSetStringIntensity(item->text->string0, 0xf0, 0x8c, 0x8c);
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        TextSetStringIntensity(item->text->string1, 0xb4, 0xb4, 0xf0);
        break;
    }
}

int32_t MenuFunction_03FB0(void)
{
    extern uint8_t menuReference_8014B0E0[];
    extern uint8_t menuCandidates_8014B0EC;
    uint32_t record = 0;
    int32_t width = 9;
    uint8_t *candidate = &menuCandidates_8014B0EC;
    uint8_t *position;
    int32_t i;
    while (record < 2) {
        i = 0;
        position = candidate;
        while (i < 9) {
            if (menuReference_8014B0E0[i] != *position) {
                break;
            }
            i++;
            position++;
        }
        if (i == width) {
            return record;
        }
        record++;
        candidate += 9;
    }
    return record;
}

int32_t MenuFunction_04014(void)
{
    extern uint8_t menuByteTable_8014B0E0[];
    extern uint32_t mainWordTable_801140E4[];
    int32_t index;
    for (index = 0; index < 9; ++index) {
        if (menuByteTable_8014B0E0[index] != mainWordTable_801140E4[index])
            return 1;
    }
    return 0;
}

/* SF2 retail MENU.OVL +0x4058, 2668 bytes. The SF2 prototype MAP names
 * iMenuDoController at 0x8014A544. Its SF3 MENU and MENU2 counterparts have
 * the same opcode pattern; the linker symbols below use SF2 retail addresses.
 * Edits controller options and button mappings, applies a preset, and handles
 * the confirm/cancel/reset selection. Record fields and local names are
 * authored views of the observed offsets. PlayerFlags describes only the
 * first options word. The switch table is already credited as MENU rdata. */
void iMenuDoController(int16_t buttons)
{
    typedef struct MenuItem {
        int32_t unused0;
        int32_t unused4;
        int32_t *text;
    } MenuItem;
    extern int32_t mCurItem;
    extern MenuItem mControllerItems[];
    extern uint8_t mButtonMap[];
    extern uint8_t mDefaultButtonMaps[2][9];
    extern int32_t gJoyMap[9];
    extern char *mButtonNames[];
    extern char *mConfigNames[];
    extern char mEmpty[];
    extern int32_t mChoice;
    typedef struct PlayerFlags {
        uint32_t low : 9;
        uint32_t stick : 1;
        uint32_t vibration : 1;
        uint32_t option : 1;
        uint32_t high : 20;
    } PlayerFlags;
    extern PlayerFlags gPlayerFlags[];
    extern uint8_t *gPlayerInfo;
    extern int8_t D_8012DB4D;
    extern void iMenuPopMenu(void);
    extern void iMenuSetOnOffItem(MenuItem *, int32_t, int32_t);
    extern void JoystickSetFlightControls(uint8_t *, int32_t);
    extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern uint32_t iGetControllerConfig(void);
    extern void iMenuSetController(int32_t);
    extern void iInitializeController(void);
    extern void SysJoystickInit(void);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern uint32_t TextStringRect(uint32_t, void *);
    extern void iSetStandardTargetRect(uint32_t);

    auto inline uint32_t BitArrayTest(uint32_t *bits, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 31);
        return bits[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bits, int32_t index);
    inline void BitArraySet(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 31);
        bits[word] |= mask;
    }
    int32_t selected = -1;
    uint8_t unassigned;
    MenuItem *item = &mControllerItems[mCurItem];

    uint8_t *button;
    int32_t target;
    uint32_t config;
    uint32_t used;

    if (mCurItem < 5 && BitArrayTest((uint32_t *)&buttons, 4)) {
        iMenuPopMenu();
        return;
    }
    switch (mCurItem) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        selected = 0;
        unassigned = 255;
        target = mCurItem - 5;
        for (button = mButtonMap; selected < 8; selected++, button++) {
            if (BitArrayTest((uint32_t *)&buttons, selected)) {
                if (*button != target && *button != unassigned) {
                    int32_t previous=*button+5;
                    mControllerItems[previous].text[1] = TextReplaceString(mControllerItems[previous].text[1], mEmpty);
                }
                {
                    int32_t j;
                    for (j = 0; j < 9; j++) {
                        if (mButtonMap[j] == target)
                            mButtonMap[j] = unassigned;
                    }
                }
                *button = target;
                item->text[1] = TextReplaceString(item->text[1], mButtonNames[selected]);
                mControllerItems[3].text[1] = TextReplaceString(mControllerItems[3].text[1], mConfigNames[iGetControllerConfig()]);
                SysPlaySong(5, 2, 0, 0);
                break;
            }
        }
        mChoice = 0;
        break;
    case 0:
        if (BitArrayTest((uint32_t *)&buttons, 15)) {
            EGSDeviceControllerVibrate(4, 0, 0, 0);
            iMenuSetOnOffItem(item, 0, 1);
            gPlayerFlags[0].vibration = 0;
            SysPlaySong(5, 2, 0, 0);
        } else if (BitArrayTest((uint32_t *)&buttons, 13)) {
            EGSDeviceControllerVibrate(3, 0, 0, 0);
            iMenuSetOnOffItem(item, 1, 1);
            gPlayerFlags[0].vibration = 1;
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 1:
        if (BitArrayTest((uint32_t *)&buttons, 15))
            selected = 0;
        else if (BitArrayTest((uint32_t *)&buttons, 13))
            selected = 1;
        if (selected >= 0) {
            JoystickSetFlightControls(gPlayerInfo, selected);
            gPlayerFlags[0].stick = selected;
            iMenuSetOnOffItem(item, selected, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 2:
        if (BitArrayTest((uint32_t *)&buttons, 15))
            selected = 0;
        else if (BitArrayTest((uint32_t *)&buttons, 13))
            selected = 1;
        if (selected >= 0) {
            D_8012DB4D = selected;
            gPlayerFlags[0].option = selected;
            iMenuSetOnOffItem(item, selected, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 3:
        config = iGetControllerConfig();
        if (BitArrayTest((uint32_t *)&buttons, 13))
            config++;
        if (BitArrayTest((uint32_t *)&buttons, 15))
            config--;
        if (config < 2) {
            for (selected = 0; selected < 9; selected++)
                gJoyMap[selected] = mDefaultButtonMaps[config][selected];
            SysJoystickInit();
            iInitializeController();
            mChoice = 0;
        }
        break;
    case 14:
        if (BitArrayTest((uint32_t *)&buttons, 6)) {
            selected = 0;
            if (mChoice == 1)
                goto confirm_mapping;
            if (mChoice == 0)
                goto choose_preset;
            if (mChoice == 2) {
                for (selected = 0; selected < 9; selected++)
                    gJoyMap[selected] = mDefaultButtonMaps[0][selected];
                iInitializeController();
            }
            break;
        confirm_mapping:
            used = 0;
            for (selected = 0; selected < 9; selected++) {
                if (mButtonMap[selected] != 255)
                    BitArraySet(&used, mButtonMap[selected]);
            }
            for (selected = 0; selected < 9; selected++) {
                if (!BitArrayTest(&used, selected))
                    break;
            }
            if (selected == 9) {
                for (selected = 0; selected < 9; selected++)
                    gJoyMap[selected] = mButtonMap[selected];
                SysJoystickInit();
                iMenuPopMenu();
            } else {
                iMenuSetController(selected + 5);
            }
            break;
        choose_preset:
            iInitializeController();
            iMenuSetController(3);
        } else {
            if (BitArrayTest((uint32_t *)&buttons, 13)) {
                switch (mChoice) {
                case 0:
                    mChoice = 1;
                    TextSetStringIntensity(item->text[0], 110, 130, 200);
                    TextSetStringIntensity(item->text[1], 140, 240, 140);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                case 1:
                    mChoice = 2;
                    TextSetStringIntensity(item->text[1], 110, 130, 200);
                    TextSetStringIntensity(item->text[2], 240, 140, 140);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                }
            } else if (BitArrayTest((uint32_t *)&buttons, 15)) {
                switch (mChoice) {
                case 1:
                    mChoice = 0;
                    TextSetStringIntensity(item->text[0], 240, 140, 140);
                    TextSetStringIntensity(item->text[1], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                case 2:
                    mChoice = 1;
                    TextSetStringIntensity(item->text[1], 140, 240, 140);
                    TextSetStringIntensity(item->text[2], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                }
            }
            iSetStandardTargetRect(TextStringRect(item->text[mChoice], 0));
        }
        break;
    }
}
