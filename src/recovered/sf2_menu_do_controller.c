#include "sf/recovered.h"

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
