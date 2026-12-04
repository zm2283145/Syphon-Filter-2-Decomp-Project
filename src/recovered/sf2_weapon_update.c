#include "sf/recovered.h"

/* WeaponUpdate: SYPHON.MAP name. Per-frame update of the 30 dropped-weapon slots (mWeaponUsed sector ids,
 * mWeaponAnimPool animations, mWeaponFramePool frames): a slot whose sector (gTerrSector record) is active gets its
 * frame attached and its animation registered with the gobj's camera; when the gobj comes within 192 units the
 * weapon is offered as a pickup (PickupSetDataIDs / PickupObjectSet with the weapon's gWeaponInfo byte +14) and, if
 * it is taken, the slot is freed and the animation removed from the main camera. Slots in inactive sectors drop
 * their frame and animation. */
void WeaponUpdate(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    typedef struct { uint8_t pad[36]; } WeaponFrame;
    typedef struct { uint8_t pad00[14]; uint8_t b14; uint8_t pad0f[21]; } WeaponInfo;
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    extern WeaponFrame mWeaponFramePool[];
    extern WeaponInfo gWeaponInfo[];
    extern uint8_t *gTerrSector;
    extern void EGSDisplayAddAnim(void *cam, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(void *cam, uint8_t *anim);
    extern void PickupObjectSet(int32_t id, int32_t a, int32_t type, int32_t data, int32_t b, int32_t c);
    extern uint8_t PickupObjectTake(int32_t id, int32_t mode);
    Vec pos;
    int32_t dist;
    int16_t type;
    int16_t data;
    void **cam = *(void ***)(*(uint8_t **)(gobj + 32) + 224);
    int32_t i;

    for (i = 0; i < 30; i++) {
        int32_t used = mWeaponUsed[i];
        uint8_t *anim = mWeaponAnimPool[i];

        if (used < 0)
            continue;
        if (**(int32_t **)(gTerrSector + used * 64) != 0) {
            if (*(WeaponFrame **)(anim + 12) == 0) {
                *(WeaponFrame **)(anim + 12) = &mWeaponFramePool[i];
                EGSDisplayAddAnim(*cam, anim);
            }
            pos = **(Vec **)(gobj + 12);
            pos.vy = -pos.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.vx, (int32_t *)(*(uint8_t **)(anim + 12) + 20), &dist);
            if (dist < 192) {
                PickupSetDataIDs(anim[22], (uint16_t *)&type, (uint16_t *)&data);
                {
                    int32_t b = data != 0 ? gWeaponInfo[data].b14 : 0;


                    PickupObjectSet(*(int16_t *)(gobj + 2), -1, type, data, b, 0);
                }
                if (PickupObjectTake(*(int16_t *)(gobj + 2), 0)) {
                    mWeaponUsed[i] = -1;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
            }
        } else if (*(WeaponFrame **)(anim + 12) != 0) {
            *(WeaponFrame **)(anim + 12) = 0;
            EGSDisplayDeleteAnim(*cam, anim);
        }
    }
}
