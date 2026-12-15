#include "sf/recovered.h"

void iBridgeDamageDestroyedCallback(int16_t index)
{
    extern SF2PlayerInfoView gPlayerInfo;
    extern void InterfaceCountdownAbort(SfAddress value);
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 1
        && ((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 1)
        InterfaceCountdownAbort(gPlayerInfo.countdown_d8);
}

void BridgeInit(void)
{
    DamageSetDestroyedCallback((uint32_t)iBridgeDamageDestroyedCallback);
}
