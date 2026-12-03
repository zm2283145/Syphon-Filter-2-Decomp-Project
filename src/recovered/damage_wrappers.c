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

void DamageShowObjectBulletHole(uint32_t index, uint32_t a, uint32_t b)
{
    extern SfAddress sf_bulletTextureGet_alias(int32_t bullet) __asm__("BulletTextureGet");
    extern uint8_t xDir[];
    extern void sf_eGSDisplayRegisterDamage_alias(uint32_t a, uint32_t b, void *direction, SfAddress texture, uint8_t *gobj) __asm__("EGSDisplayRegisterDamage");
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    SfAddress texture;
    if (object[0x24] & 0x80) {
        texture = sf_bulletTextureGet_alias(*(int16_t *)(*(uint8_t **)(object + 0x18) + 2));
        if (texture && object[0x26] != 2) {
            sf_eGSDisplayRegisterDamage_alias(a, b, xDir, texture, object);
        }
    }
}

void DamageDestroyImmediately(uint32_t attacker, int32_t index)
{
    extern void iDamageDestroyedGobjChecks(uint8_t *gobj, int32_t attacker);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    iDamageDestroyedGobjChecks(object, (int16_t)attacker);
    if (object[0x26] == 2 && *(SfAddress *)(object + 0x1C) == 0) {
        object[0x27] |= 2;
        return;
    }
    SysPostMessage(12, 5, attacker, index, 0, 0, 0, 0);
}

void iDamageShowParticleGlassSpark(SfAddress gobj, uint32_t a, uint32_t b, uint32_t c)
{
    extern void NPCSoundGobj(uint32_t sound, SfAddress gobj, uint32_t position, uint32_t volume);
    extern void ParticleHitWall(uint32_t a, uint32_t b, uint32_t c, uint32_t color);
    NPCSoundGobj(1, gobj, b, 0x1E0);
    ParticleHitWall(a, b, c, 0xC0FFFF);
}

void DamageDeathCAS(uint32_t index)
{
    extern SfAddress sf_gPlayerInfo_alias[] __asm__("gPlayerInfo");
    extern void SniperSetMode(uint8_t *gobj, uint32_t mode);
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    uint8_t *anim;
    if (*(int16_t *)(*(uint8_t **)(object + 0x18) + 8) != -2) {
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    }
    if (object == (uint8_t *)(uintptr_t)sf_gPlayerInfo_alias[0] || object == (uint8_t *)(uintptr_t)sf_gPlayerInfo_alias[0x157]) {
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 6) = 0;
        if (*(int32_t *)(*(uint8_t **)(object + 0x20) + 0x204)) {
            SniperSetMode(object, 0);
        }
    }
    if ((uint32_t)(object[0x26] - 1) >= 2) {
        anim = *(uint8_t **)(object + 8);
        if (anim[10] & 8) {
            EGSAnimShowDetailDef(anim);
        }
    }
}

void DamageGOBJDestroy(gobj, attacker, cause) uint8_t *gobj; uint8_t *attacker; int16_t cause;
{
    typedef struct SfDamageHealthView {
        uint8_t pad_00[4];
        int16_t killer_04;
        uint16_t value_06;
        uint16_t value_08;
        int16_t attacker_0a;
        uint16_t total_0c;
        int16_t cause_0e;
    } SfDamageHealthView;
    typedef struct SfDamageGobjView {
        uint8_t pad_00[2];
        int16_t index_02;
        uint8_t pad_04[0x14];
        SfDamageHealthView *health_18;
    } SfDamageGobjView;
    void DamageGobjCAS();
    SfDamageGobjView *g = (SfDamageGobjView *)gobj;
    SfDamageHealthView *h;
    g->health_18->cause_0e = cause;
    g->health_18->killer_04 = -1;
    h = g->health_18;
    if (attacker) {
        h->attacker_0a = ((SfDamageGobjView *)attacker)->index_02;
    } else {
        h->attacker_0a = -1;
    }
    g->health_18->total_0c = g->health_18->value_06 + g->health_18->value_08;
    DamageGobjCAS(g->index_02, 15);
}
