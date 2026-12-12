#include "sf/recovered.h"

void OBJ_VEH_10DC(uint8_t *gobj, int32_t path, uint32_t flags, uint8_t *reached, uint8_t *done)
{
    extern uint8_t *gPlayerInfo;
    extern SfAddress mSndBankList[];
    extern uint8_t gPathData_80114010[];
    extern void snd_SetSoundPitchBend(SfAddress bank, int32_t sound, int16_t bend);
    extern int32_t snd_GetSoundPitch(SfAddress bank, int32_t sound, int32_t voice);
    extern void snd_SetSoundPitch(SfAddress bank, int32_t sound, int32_t pitch);
    extern int32_t MovementCalculateApproachSpeed(uint8_t *gobj, uint8_t *target, int32_t mode);
    extern int32_t OBJ_VEH_1358(uint8_t *gobj, int32_t path, uint32_t flags, void *data, int32_t a, int32_t b,
                             int32_t c, int32_t d, uint8_t *reached, uint8_t *done, int32_t e);
    extern void OBJ_VEH_1070(uint8_t *gobj, uint32_t flags);
    uint8_t *player = gPlayerInfo;
    int32_t sound = gobj[1] & 0x7F;
    SfAddress bank = mSndBankList[0];
    register uint32_t driving __asm__("$21");
    register uint32_t state __asm__("$2") =
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 0x20) + 0xDC) + 0x1D8) == 0x12;
    __asm__("" : "=r"(state) : "0"(state));
    driving = state;
    if (sound) {
        int32_t doppler;
        snd_SetSoundPitchBend(bank, sound, (gobj[6] * 0x7FFF) >> 4);
        doppler = snd_GetDopplerPitchMod(GameVelocityToMilesPerHour(MovementCalculateApproachSpeed(gobj, player, driving)));
        snd_SetSoundPitch(bank, sound, snd_GetSoundPitch(bank, sound, -1) + doppler);
    }
    OBJ_VEH_1358(gobj, path, flags, gPathData_80114010, 4, (flags & 4) ? 2 : 0, -1, -1, reached, done, 0);
    if (*done)
        OBJ_VEH_1070(gobj, flags);
}
