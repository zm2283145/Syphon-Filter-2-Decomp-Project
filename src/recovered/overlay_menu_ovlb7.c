#include "sf/recovered.h"

/* MENU overlay routines (agent ovl-b), round 7. Names are SYPHON.MAP names;
 * struct tags/fields are authored. */

/* SYPHON.MAP name: iChangeQuery (MENU.OVL); suffixed because TITLE.OVL has its own iChangeQuery. */
void iChangeQuery_menu(int32_t item)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mQueryMenuEntries[];
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    SfAddress *strings;
    if ((uint32_t)mQueryType < 2) {
        iSetTargetRect(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    strings = (SfAddress *)mQueryMenuEntries[1].string;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TextSetStringIntensity(strings[mCurItem], 110, 130, 200);
    mCurItem = item;
    TextSetStringIntensity(strings[item], 180, 180, 240);
    iSetStandardTargetRect(TextStringRect(strings[mCurItem], 0));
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
void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected)
{
    struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } *entry = item;
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    if (selected) {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 140, 240, 140);
            iSetStandardTargetRect(TextStringRect(entry->strings[2], 0));
        } else {
            TextSetStringIntensity(entry->strings[1], 240, 140, 140);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
            iSetStandardTargetRect(TextStringRect(entry->strings[1], 0));
        }
    } else {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 100, 60, 60);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
        } else {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 60, 100, 60);
        }
    }
}


void iChangeBriefing(int32_t item)
{
    extern int32_t *gBriefings;
    extern uint32_t mMenuChangeTime;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[28];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void iMenuPopMenu(void);
    extern void TextRemoveString(SfAddress string);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t next = item + 1;
    if (next >= gBriefings[3]) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    if (mMenuChangeTime < gSystemTick[0]) {
        struct SF2MenuMode32 *mode;
        if (next <= 0)
            iMenuPopMenu();
        else
            mCurItem = item;
        mode = &mMenuModes[10];
        TextRemoveString(mGenericMenuEntries[mode->count - 1].strings[0]);
        mode->count = 1;
        mGenericMenuEntries[0].text = (SfAddress)&gBriefings[next + 4];
        mMenuChangeTime = gSystemTick[0] + 10;
        SysPlaySong(5, 2, 0, 0);
    }
    if (next == gBriefings[3] - 1)
        iDrawInstructions(4, 10);
    else if (next <= 0)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(1, 4);
}

void iMenuTextFinallyHere(void)
{
    struct SF2Font16 {
        uint32_t word[4];
    };
    extern uint8_t gInterface[];
    extern char *mMenuStringTable[];
    extern int32_t mMainMenuWindow;
    extern struct SF2MenuEntry12 {
        int32_t value;
        char **text;
        int32_t *string;
    } mMainMenuEntries[];
    extern uint8_t gMultiPlayerFlag;
    extern int32_t mMenuMode;
    extern uint32_t mMenuChangeTime;
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    extern void iMenuSetupTextPointers(int32_t count, char **table, uint8_t *base);
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern void iMenuStop(void);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void iMenuAbortGame(void);
    extern void iChangeMain(int32_t item);
    extern int32_t TextStringLength(int32_t string, int32_t on);
    uint8_t *base = (uint8_t *)*(SfAddress *)(gInterface + 0x21c);
    struct SF2Font16 *font = (struct SF2Font16 *)(base + 0x3288);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + 0x5f9c, 700);
    iMenuSetupTextPointers(118, mMenuStringTable, base);
    entry = mMainMenuEntries;
    for (i = 0; i < 6; i++, entry++) {
        *entry->string = TextAddString(mMainMenuWindow, *entry->text, -1, font);
        if (*entry->string == -1) {
            iMenuStop();
            break;
        }
        TextSetStringSpeed(*entry->string, 2048);
        font += TextStringLength(*entry->string, 1);
    }
    if (gMultiPlayerFlag) {
        mMenuMode = 5;
        iMenuQuery(75, 2, 0, iMenuAbortGame);
    } else {
        mSelectionRect.current[0] = 4160;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

int32_t iAirbasexGetMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x;
    int32_t y;
    if (input[0] >= 2201 && input[0] < 5600
        && (uint32_t)(input[2] + 3599) < 3599) {
        x = input[0] / 107 - 88;
        y = input[2] / -147 + 56;
    } else {
        x = input[0] / 105 - 3;
        y = input[2] / -126 - 16;
    }
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}
void iChangeVertCentering(void)
{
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