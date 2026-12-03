#include "sf/recovered.h"

/* SavePlayerPreserve: SYPHON.MAP name; counterpart of SavePlayerRestore (SF2: 34 items, weapon at +0xCC); ported from SF3 main-b. gcc-2.7.2-psx. */

int32_t SavePlayerPreserve(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern uint8_t SaveIsPlayerVirginal(void);
    extern void SaveSOLState(void);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    state = (SfPlayerState *)(info + 0x3C);
    if (*(int16_t *)(*(uint8_t **)(player + 0x18) + 8) < 10)
        *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) = 10;
    save->health = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8);
    mPlayerData.armor = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6);
    mPlayerData.weapon = *(int32_t *)(info + 0xCC);
    mPlayerData.a = *(int32_t *)(info + 0x3C);
    mPlayerData.b = *(int32_t *)(info + 0x40);
    for (i = 0; i < 34; i++)
        save->items[i] = state->items[i];
    mLevelData[0] = gSysInfo[0];
    if (SaveIsPlayerVirginal())
        SaveSOLState();
    return 1;
}
