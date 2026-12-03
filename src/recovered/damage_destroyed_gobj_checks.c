#include "sf/recovered.h"

/* iDamageDestroyedGobjChecks: SYPHON.MAP name; sneak-fail message, destroyed callback, objective and death-parameter checks (SF2 player record stride 0x55C). Ported from SF3 main-b. gcc-2.7.2-psx. */

void iDamageDestroyedGobjChecks(uint8_t *gobj, int16_t attacker)
{
    extern int16_t gSneakFailObjID_far[] __asm__("gSneakFailObjID");
    extern uint8_t *gameObjectsInfo_far[] __asm__("gameObjectsInfo");
    extern void (*mDamageDestroyedCallback)(int32_t id, int32_t attacker);
    extern uint8_t *gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern void LevelCheckObjectives(uint8_t *gobj, uint32_t kind, int32_t destroyed);
    extern void LevelCheckParametersForDeath(uint8_t *gobj, uint32_t kind, int32_t byPlayer);
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t kind = gameObjectsInfo_far[0][id * 76 + 0x2A];
    int32_t byPlayer;

    if (gSneakFailObjID_far[0] != -1)
        SysPostMessage(12, 5, attacker, gSneakFailObjID_far[0], id, 0, 0, 0);
    if (mDamageDestroyedCallback)
        mDamageDestroyedCallback(*(int16_t *)(gobj + 2), attacker);
    LevelCheckObjectives(gobj, kind, 1);
    if (attacker != *(int16_t *)(gPlayerInfo[0] + 2))
        byPlayer = gMultiPlayerFlag_far[0] && attacker == *(int16_t *)(gPlayerInfo[0x55C / 4] + 2);
    else
        byPlayer = 1;
    LevelCheckParametersForDeath(gobj, kind, byPlayer);
}
