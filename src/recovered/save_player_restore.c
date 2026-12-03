#include "sf/recovered.h"

int32_t SavePlayerRestore(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[34]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern uint8_t gWeaponInfo[];
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void PlayerCASInit(uint8_t *, int32_t);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8) = save->health;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6) = mPlayerData.armor;
    state = (SfPlayerState *)(info + 0x3C);
    *(int32_t *)(info + 0x3C) = mPlayerData.a;
    *(int32_t *)(info + 0x40) = mPlayerData.b;
    for (i = 0; i < 34; i++)
        state->items[i] = save->items[i];
    WeaponSelect(player, save->weapon, 0);
    WeaponReplace(player);
    PlayerCASInit(player, (*(uint32_t *)(gWeaponInfo + *(int32_t *)((uint8_t *)state + 0x90) * 0x24 + 0xC) >> 27) & 7);
    mLevelData[0] = gSysInfo[0];
    return 1;
}
