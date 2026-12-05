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
