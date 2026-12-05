#include "sf/recovered.h"

/* Bulk-sweep round 2: m2c drafts refined from ranked near misses into exact C. */

/* No SYPHON.MAP entry (the SysPlayXA..SysStopXA gap grew in retail). Posts a
 * stop message for any queued XA track, then resets the XA state words. */
void sf_xa_reset_state_8008DB48(void)
{
    extern int16_t D_80134D30;
    extern int16_t D_80134D32;
    extern int16_t D_80134D34;
    extern uint8_t D_80134D38;
    extern int8_t D_80134D39;
    if (D_80134D34 != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (D_80134D34 & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    D_80134D34 = -1;
    D_80134D30 = -1;
    D_80134D32 = -1;
    D_80134D38 = 0xFF;
    sf_xa_queue_word = -1;
    D_80134D39 = 0x50;
}

/* SYPHON.MAP ParachuteCAS (anchor delta 0x1258, 96 bytes in both builds). */
void ParachuteCAS(int16_t gobjId, int32_t event)
{
    extern int32_t D_8011F6EC;
    if (event == 0x72) {
        SysPostMessage(0x10, 5, gobjId, D_8011F6EC, 0, 0, 0, 0);
    } else if (event == 0x73) {
        SysPostMessage(0x11, 5, gobjId, D_8011F6EC, 0, 0, 0, 0);
    }
}

/* SYPHON.MAP WeaponGetTip (anchor delta 0x26D4). Transforms the weapon's tip
 * offset by the holder's Y-flipped matrix. */
int32_t WeaponGetTip(uint8_t *gobj, uint8_t *tip)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[];
    extern uint16_t D_8012F080;
    extern int16_t D_8012F082;
    extern uint16_t D_8012F084;
    extern int16_t D_8012F086;
    extern uint16_t D_8012F088;
    extern int16_t D_8012F08A;
    extern uint16_t D_8012F08C;
    extern int16_t D_8012F08E;
    extern uint16_t D_8012F090;
    extern int32_t D_8012F094;
    extern int32_t D_8012F098;
    extern int32_t D_8012F09C;
    int32_t weapon;
    uint8_t *info;
    uint8_t *matrix;

    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    } else {
        weapon = *(uint16_t *)(*(int16_t *)(gobj + 2) * 0x4C + gameObjectsInfo + 0x24) & 0x3F;
    }
    info = gWeaponInfo + weapon * 36;
    *(int32_t *)(tip + 0) = 0;
    *(int32_t *)(tip + 4) = (int8_t)info[0x1E];
    *(int32_t *)(tip + 8) = (int8_t)info[0x1F];
    matrix = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
    D_8012F080 = *(uint16_t *)(matrix + 0x00);
    D_8012F082 = -(int16_t)*(uint16_t *)(matrix + 0x02);
    D_8012F084 = *(uint16_t *)(matrix + 0x04);
    D_8012F086 = -(int16_t)*(uint16_t *)(matrix + 0x06);
    D_8012F088 = *(uint16_t *)(matrix + 0x08);
    D_8012F08A = -(int16_t)*(uint16_t *)(matrix + 0x0A);
    D_8012F08C = *(uint16_t *)(matrix + 0x0C);
    D_8012F08E = -(int16_t)*(uint16_t *)(matrix + 0x0E);
    D_8012F090 = *(uint16_t *)(matrix + 0x10);
    D_8012F094 = *(int32_t *)(matrix + 0x14);
    D_8012F098 = -*(int32_t *)(matrix + 0x18);
    D_8012F09C = *(int32_t *)(matrix + 0x1C);
    ApplyMatrixLV((uint8_t *)&D_8012F080, (uint32_t *)tip, (uint32_t *)tip);
    *(int32_t *)(tip + 0) += D_8012F094;
    *(int32_t *)(tip + 4) += D_8012F098;
    *(int32_t *)(tip + 8) += D_8012F09C;
    return 1;
}

/* SYPHON.MAP iGameCameraUpdateTargetCollisionOffset (anchor delta 0x3D8, the
 * same delta as GameCameraSetCollision just before it). In multiplayer, when
 * the camera follows a player whose state is 9 or 10 and the target sits
 * below the camera, clear the target collision offset. */
void iGameCameraUpdateTargetCollisionOffset(uint8_t *camera)
{
    extern int16_t gSysInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void GameCameraGetCurrentPosition(uint8_t *camera, int32_t *position);
    extern void GameCameraGetTargetPosition(uint8_t *camera, int32_t *position);
    int32_t current[4];
    int32_t target[4];
    uint8_t *gobj;
    uint8_t *info;

    if (gSysInfo == 3 && *(int32_t *)(camera + 0x134) == 0) {
        gobj = *(uint8_t **)(camera + 0xDC);
        if (gobj != 0 && (gobj == gPlayerInfo || gobj == sf_gPlayer2Info)) {
            info = *(uint8_t **)(gobj + 0xC);
            if (info != 0 && (uint32_t)(*(int32_t *)(*(uint8_t **)(info + 0x158) + 0x38) - 9) < 2) {
                GameCameraGetCurrentPosition(camera, current);
                GameCameraGetTargetPosition(camera, target);
                if (current[1] > target[1]) {
                    *(int32_t *)(*(uint8_t **)(camera + 0xA4) + 0x518) = 0;
                }
            }
        }
    }
}

/* SYPHON.MAP iMovementGobjUpdateCollisionAndTranslation: first updates a
 * riding object, then runs the collision update chosen by the movement mode
 * (or the plain velocity/position update) and marks the movement as done. */
void iMovementGobjUpdateCollisionAndTranslation(uint8_t *gobj, uint8_t *movement)
{
    extern void func_8006739C(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_LOS(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_Path(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_Floor(uint8_t *gobj);
    extern void CollisionGobjUpdate(uint8_t *gobj);
    extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    int32_t kind;
    int32_t mode;
    uint8_t *rider;
    uint8_t *riderMovement;

    rider = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184);
    if (rider != 0) {
        riderMovement = *(uint8_t **)(rider + 0xC);
        if (*(int32_t *)(riderMovement + 0x104) & 0x1000) {
            iMovementGobjUpdateCollisionAndTranslation(rider, riderMovement);
        }
        func_8006739C(gobj);
    }
    if (!(*(int32_t *)(movement + 0x104) & 0x400)) {
        mode = movement[0x102];
        if (!(imovementGobjIsFrozen(gobj, movement) & 0xFF)) {
            if (mode != 0) {
                if (*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184) == 0) {
                    uint8_t *link = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x20);
                    int32_t attached = 0;
                    if (link != 0) {
                        attached = *(int32_t *)(link + 0x20);
                    }
                    if (attached != 0) {
                        goto simple;
                    }
                }
                kind = mode & 0xFF;
                if (kind != 1) {
                    if (kind == 5) {
                        CollisionGobjBasicUpdate_LOS(gobj);
                    } else if ((uint32_t)(mode - 3) < 2U) {
                        if ((uint32_t)(gobj[0x26] - 1) < 2U) {
                            CollisionGobjBasicUpdate_PathHuman(gobj);
                        } else {
                            CollisionGobjBasicUpdate_Path(gobj);
                        }
                    } else {
                        CollisionGobjBasicUpdate_Floor(gobj);
                    }
                } else {
                    CollisionGobjUpdate(gobj);
                }
            } else {
simple:
                MovementGobjUpdateVelocity(gobj, 1, 0);
                MovementGobjUpdatePosition(gobj, 1, 0);
            }
            *(int32_t *)(movement + 0x104) |= 0x400;
        } else {
            MovementBasicInfoReset((uint32_t *)movement, 0);
            EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(gobj + 8) + 0xC), 0,
                                *(const uint32_t **)(gobj + 0xC));
            *(int32_t *)(movement + 0x154) = 0;
            *(int32_t *)(movement + 0x104) &= ~0x400;
        }
    }
}

/* SYPHON.MAP WeaponReplace: finds (or allocates) the display anim for the
 * object's held weapon, then either attaches the weapon model to it or
 * releases the slot and the anim when the weapon has no model. */
void WeaponReplace(uint8_t *gobj)
{
    extern uint8_t *gPlayer1Gobj[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj[] __asm__("sf_gPlayer2Info");
    extern uint8_t *gObjectsInfoBase[] __asm__("gameObjectsInfo");
    extern uint8_t gWeaponInfo[];
    extern uint8_t *mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    extern uint8_t *gUseMsgs[][4];
    extern int32_t D_8011F154;
    extern char weaponNameFormat_8010A75C[];
    extern uint8_t *func_80063900(uint8_t *gobj, int32_t flags);
    extern void EGSDisplayAddAnim(uint8_t *list, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *list, uint8_t *anim);
    char name[80];
    int32_t weapon;
    uint8_t *info;
    int32_t i;
    uint8_t *anim;

    if (gobj == gPlayer1Gobj[0] || gobj == gPlayer2Gobj[0]) {
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    } else {
        weapon = *(uint16_t *)(gObjectsInfoBase[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    }
    info = gWeaponInfo + weapon * 0x24;
    if (weapon == 0) {
        return;
    }
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == gobj) {
            break;
        }
    }
    if (i < 30) {
        anim = mWeaponAnimPool[i];
    } else {
        anim = func_80063900(gobj, 0);
        i = D_8011F154;
    }
    if (*(int32_t *)(info + 4) != 0) {
        *(uint8_t **)(anim + 0x18) = 0;
        anim[9] = 0x11;
        *(uint8_t **)(anim + 0x18) = *(uint8_t **)(gobj + 8);
        *(int32_t *)(anim + 0xC) = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
        *(int32_t *)(anim + 0x10) = *(int32_t *)(info + 4);
        if (gobj == gPlayer1Gobj[0] || gobj == gPlayer2Gobj[0]) {
            *(int16_t *)(anim + 0x16) = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            *(int16_t *)(anim + 0x16) = *(uint16_t *)(gObjectsInfoBase[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        EGSDisplayAddAnim(gCameraArray, anim);
        return;
    }
    *(int32_t *)(anim + 0xC) = 0;
    mWeaponUsed[i] = (uint8_t *)-1;
    sprintf(name, weaponNameFormat_8010A75C, gUseMsgs[gWeaponInfo[weapon * 0x24 + 0x1C]][0]);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}

/* SYPHON.MAP CASGetHipMotion: returns the hip-motion entry for a gobj's
 * current animation, lazily building the procedural fallback table when the
 * animation is the hip-motion source itself. */
uint8_t *CASGetHipMotion(int32_t index)
{
    extern uint8_t **sf_gobjs[] __asm__("gGobjArray");
    extern uint8_t D_8011F0EC;
    extern uint8_t D_8012C110[];
    extern int8_t sf_hip_rows[][4] __asm__("D_8012C110+4");
    uint8_t *gobj;
    uint8_t *ha;
    int32_t motion;
    uint8_t *hip;
    uint8_t *anim;
    uint8_t *display;
    int32_t i;
    int32_t angle;

    gobj = sf_gobjs[0][index];
    ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0x4000);
    if (ha == 0) {
        ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0);
        if (ha == 0) {
            return 0;
        }
    }
    motion = *(int32_t *)(ha + 0x14);
    hip = EGSDisplayHAGetHipMotionArray(ha);
    if (hip != 0) {
        display = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10);
        if (*(int32_t *)(display + 0x28) & 0x02000000) {
            anim = *(uint8_t **)(display + 0x2C);
        } else {
            anim = *(uint8_t **)(*(uint8_t **)(display + 0x2C) + 0x188);
        }
        if (anim[0] == 0xEA) {
            anim += anim[1] + (anim[2] << 8);
        }
        if (*(uint8_t **)(ha + 0xC) == anim) {
            if (D_8011F0EC != 0) {
                for (i = 0; i < 14; i++) {
                    sf_hip_rows[i][0] = 0;
                    angle = ((i + 1) << 12) / 7;
                    sf_hip_rows[i][1] = 99 - rcos(angle) * 3 / 4096;
                    sf_hip_rows[i][2] = 24 - rcos(angle) / 1024;
                }
                D_8011F0EC = 0;
            }
            return D_8012C110 + motion * 4;
        }
        if (motion == 1 && *(int32_t *)(ha + 0x2C) == 0) {
            return hip + 4;
        }
        return hip + (motion * 4 - 4);
    }
    return 0;
}

/* Between iMovementUpdateLoop3_0 and iMovementUpdateLoop3_1: when any
 * movement-list gobj uses mode 5, re-run collision and translation for those
 * gobjs with the friendly face lists reverted. */
void sf_movement_friendly_update_80068F28(void)
{
    extern uint8_t *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(uint8_t *node, uint8_t *gobj);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t mode);
    uint8_t *p;
    uint8_t *scan;
    uint8_t found;
    uint8_t *gobj;
    uint8_t *next;

    scan = mMovementList;
    found = 0;
    while (scan != 0 && !found) {
        scan = *(uint8_t **)(scan + 0xC);
        if (scan[0x102] == 5) {
            found = 1;
        }
        scan = *(uint8_t **)(scan + 0x18C);
    }
    if (found) {
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        p = mMovementList;
        while (p != 0) {
            gobj = *(uint8_t **)(p + 0xC);
            next = *(uint8_t **)(gobj + 0x18C);
            if (*(int32_t *)(gobj + 0x160) == 0 && gobj[0x102] == 5) {
                iMovementGobjUpdateCollisionAndTranslation(p, gobj);
            }
            p = next;
        }
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    }
}
