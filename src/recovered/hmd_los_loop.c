/* HMDLOSLoop (SYPHON.MAP): tests the LOS ray against every HMD box of a game object
 * (InitBxv2/LOSSetupGTE/LOSRotBoxV); for the top box of a player it uses the weapon hit box
 * from gWeaponInfo. Returns a bit mask of hit boxes and stores the hit point/normal in
 * losBlocker. Ported from SF3 main-b (gcc-2.7.2-psx); SF2 MAP names losEndPointZ / losRay,
 * player weapon at +0xCC, second player record = gPlayerInfo + 0x55C. SfLosBox layout is a guess. */
#include "sf/recovered.h"

uint32_t HMDLOSLoop(uint8_t *gobj)
{
    typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
    typedef struct SfLosBox {
        uint8_t pad_00[0x48];
        uint8_t out_48[0x10];
        SfLosVec4 normal_58;
        SfLosVec4 point_68;
        uint8_t pad_78[0x18];
        uint8_t *sub_90;
        uint8_t pad_94[4];
        uint8_t sub_98[0x0C];
        SfAddress frame_a4;
        uint8_t pad_a8[0x10];
    } SfLosBox;
    typedef struct SfLosHitRec {
        uint8_t pad_00[0x10];
        SfLosVec4 normal_10;
        SfLosVec4 point_20;
    } SfLosHitRec;
    typedef struct SfWeaponInfoRec {
        uint8_t *box;
        uint8_t pad_04[0x20];
    } SfWeaponInfoRec;
    extern int16_t losEndPointZ;
    extern SfLosHitRec *losBlocker;
    extern int32_t losAnimFaceMode[] __asm__("losAnimFace+0x14");
    extern uint8_t losRay[];
    extern SfAddress gPlayerInfoGobj[] __asm__("gPlayerInfo");
    extern SfAddress gPlayer2InfoGobj[] __asm__("gPlayerInfo+0x55C");
    extern SfWeaponInfoRec gWeaponInfoBoxes[] __asm__("gWeaponInfo+4");
    extern void InitBxv2(SfLosBox *box, uint8_t *faces, int32_t damage, uint32_t flags);
    extern void LOSSetupGTE(SfAddress frame);
    extern int32_t LOSRotBoxV(SfLosBox *box, int32_t dist, void *out, void *result);
    SfLosBox box;
    int32_t last;
    int32_t i;
    uint32_t mask;

    last = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 32) + 4);
    box.sub_90 = box.sub_98;
    losAnimFaceMode[0] = 3;
    mask = 0;
    for (i = last; i >= 0; i--) {
        SfAddress frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[i];
        uint8_t *hmd = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 32);
        uint8_t *faces = hmd + *(int32_t *)(hmd + 20) + i * 32;
        if (i == last) {
            SfAddress g = gGobjArray[*(uint16_t *)(gobj + 20) & 0x3FF];
            int32_t idx;
            if (g == gPlayerInfoGobj[0] || g == gPlayer2InfoGobj[0]) {
                idx = *(int32_t *)(*(uint8_t **)(g + 32) + 204);
            } else {
                idx = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(g + 2) * 76 + 36) & 0x3F;
            }
            faces = gWeaponInfoBoxes[idx].box;
            if (faces == 0) {
                mask <<= 1;
                continue;
            }
            frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[8];
        }
        box.frame_a4 = frame;
        InitBxv2(&box, faces, 0, 0);
        LOSSetupGTE(frame);
        mask <<= 1;
        if (LOSRotBoxV(&box, losEndPointZ, box.out_48, losRay)) {
            losBlocker->point_20 = box.point_68;
            mask |= 1;
            losBlocker->normal_10 = box.normal_58;
        }
    }
    return mask;
}
