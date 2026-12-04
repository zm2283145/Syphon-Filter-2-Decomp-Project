#include "sf/recovered.h"

/* WeaponReplace: SYPHON.MAP name. Shows the weapon held by 'gobj' (players: current weapon at +32 -> +204, others:
 * the low 6 bits of the object record +36): finds the gobj's slot in mWeaponUsed (or allocates one with
 * iWeaponAllocateAnim), and if the weapon has a model (gWeaponInfo +4) sets up the animation (type 17, parented to
 * the gobj's model hand frame, weapon id at +22) and registers it with the main camera; otherwise frees the slot,
 * formats the "has no model" debug message (sprintf into a local buffer, never shown) and removes the animation. */
void WeaponReplace(uint8_t *gobj)
{
    typedef struct { uint8_t pad00[4]; int32_t model; uint8_t pad08[20]; uint8_t msg; uint8_t pad1d[7]; } WInfo;
    typedef struct { char *text; uint8_t pad[12]; } UseMsg;
    typedef struct { uint8_t pad00[36]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad26[38]; } ObjInfo;
    extern uint8_t *sPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sPlayer2 __asm__("sf_gPlayer2Info");
    extern ObjInfo *sObjInfo __asm__("gameObjectsInfo");
    extern WInfo gWeaponInfo[];
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    extern int32_t mCurWeaponAnimIdx;
    extern UseMsg gUseMsgs[];
    extern uint8_t *iWeaponAllocateAnim(uint8_t *owner, int32_t *index);
    extern void EGSDisplayAddAnim(void *cam, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(void *cam, uint8_t *anim);
    int32_t w;
    WInfo *wi;
    int32_t i;
    uint8_t *anim;
    char buf[80];

    if (gobj == sPlayer1 || gobj == sPlayer2)
        w = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        w = sObjInfo[*(int16_t *)(gobj + 2)].weapon;
    wi = &gWeaponInfo[w];
    if (w == 0)
        return;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == (int32_t)gobj)
            break;
    }
    if (i < 30) {
        anim = mWeaponAnimPool[i];
    } else {
        anim = iWeaponAllocateAnim(gobj, 0);
        i = mCurWeaponAnimIdx;
    }
    if (wi->model != 0) {
        *(int32_t *)(anim + 24) = 0;
        anim[9] = 17;
        *(uint8_t **)(anim + 24) = *(uint8_t **)(gobj + 8);
        *(int32_t *)(anim + 12) = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
        *(int32_t *)(anim + 16) = wi->model;
        if (gobj == sPlayer1 || gobj == sPlayer2)
            *(int16_t *)(anim + 22) = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        else
            *(int16_t *)(anim + 22) = sObjInfo[*(int16_t *)(gobj + 2)].weapon;
        EGSDisplayAddAnim(gCameraArray, anim);
    } else {
        *(int32_t *)(anim + 12) = 0;
        mWeaponUsed[i] = -1;
        sprintf(buf, "%s doesn't have a model for the player to hold?", gUseMsgs[gWeaponInfo[w].msg].text);
        EGSDisplayDeleteAnim(gCameraArray, anim);
    }
}
