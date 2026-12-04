#include "sf/recovered.h"

#include "sf/recovered.h"

/* WeaponThrowGrenade: SYPHON.MAP name. Releases the owner's grenade: resets its movement by rotation, copies the
 * launch velocity, picks the flight mode (NPC throws use npcGetGrenadeDestination unless the level is 8), starts
 * its animation and the iWeaponGrenadeCB timer and posts the throw messages. */
void WeaponThrowGrenade(uint8_t *owner, int rotation, int *velocity)
{
    typedef struct { int v[4]; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern uint8_t gCameraArray[];
    extern uint8_t *iWeaponGetGrenadeFromOwner(uint8_t *owner);
    extern void movementExecuteResetFunction_ByRotation(void *fn, uint8_t *gobj, int rotation, int flag);
    extern void MovementGobjReset(void);
    extern uint8_t npcGetGrenadeDestination(uint8_t *gobj, int *dest);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void EGSDisplayAddAnim(uint8_t *camera, int anim);
    extern void iWeaponGrenadeCB(uint8_t *gobj);
    uint8_t *grenade;
    int dest[4];
    int mode;

    grenade = iWeaponGetGrenadeFromOwner(owner);
    if (grenade == 0) {
        grenade[0] = 1;
        return;
    }
    movementExecuteResetFunction_ByRotation(MovementGobjReset, grenade, rotation, 0);
    *(Vec4 *)(*(uint8_t **)(grenade + 12) + 96) = *(Vec4 *)velocity;
    mode = 5;
    if (owner != gPlayerInfo[0] && owner != sf_gPlayer2Info) {
        if (npcGetGrenadeDestination(grenade, dest) && gSysInfo != 8) {
            mode = 2;
            *(int16_t *)(*(uint8_t **)(grenade + 12) + 262) = dest[1];
        } else {
            mode = 5;
        }
    }
    *(*(uint8_t **)(grenade + 12) + 258) = mode;
    MovementAddGobj(grenade);
    grenade[1] = 0;
    EGSDisplayAddAnim(gCameraArray, *(int *)(grenade + 8));
    EGSDisplayQueueInterrupt((SfAddress)iWeaponGrenadeCB, 1, (uint32_t)grenade);
    grenade[0] = 0;
    SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(owner + 2) | 0xf0000, 0, 0, 0);
    if (owner != gPlayerInfo[0] && owner != sf_gPlayer2Info) {
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(owner + 2) | 0xc0000, 0, 0, 0);
    }
}
