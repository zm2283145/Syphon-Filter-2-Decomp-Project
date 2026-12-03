#include "sf/recovered.h"

void DamageShowFlakJacketMsg(int32_t index)
{
    extern uint8_t gPlayerInfo[];
    extern SfAddress gUseMsgs[];
    extern void InterfaceAddMarker(SfAddress a, SfAddress b, SfAddress c, uint32_t d);
    if (!gMultiPlayerFlag) {
        InterfaceAddMarker(*(SfAddress *)(gPlayerInfo + 0xD8), gGobjArray[index], gUseMsgs[0x78], 40);
    }
}

void DamageShowTerrainBulletHole(uint32_t a, uint32_t b, uint32_t c, uint32_t bullet)
{
    extern SfAddress BulletTextureGet(uint32_t bullet);
    extern void EGSDisplayRegisterDamage(uint32_t a, uint32_t b, uint32_t c, SfAddress texture, uint32_t d);
    SfAddress texture = BulletTextureGet(bullet);
    if (texture) {
        EGSDisplayRegisterDamage(a, b, c, texture, 0);
    }
}
