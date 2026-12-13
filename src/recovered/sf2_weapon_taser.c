#include "sf/recovered.h"

/* WeaponTaser (SF2 0x80064A74, 3692 bytes; SYPHON.MAP name, prototype 0x80064298, 3592 B): the taser weapon. On fire it
 * picks the target (sniper scope hit with bone bits, or the aim target), starts ParticleTaser, damages struck windows;
 * while the arc holds it shocks the victim (action 0x51, fire at tick 31, the electrocute animation and song) and drives
 * the interaction/taser camtroller modes; on release or loss it retracts, finishes the victim (0x7FFF damage after 30
 * ticks) and resets. Fresh C with SF1's matched WeaponTaser (UnfilteredSyphon weapon.c, used with the author's
 * permission) as orientation. FORCED MATCH (1 construct, marked FORCED below and listed in forced_match): the one-field struct
 * view WtPl for the player's sniper word in the fire path, beside byte-offset access elsewhere. Ordinary typed access: the
 * camera flags are read as gCameraArray[0].flags through a camera struct. Original note: the player's sniper word and the camera flags are read through struct
 * views (they let sched move those loads above the gp-flag stores, as retail does). */

/* WeaponTaser: taser weapon fire / hold / release */
typedef struct WtVec { int32_t x, y, z, pad; } WtVec; typedef struct WtGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; WtVec *move; uint32_t *bits; uint8_t *target; int16_t *health; uint32_t *npc; uint8_t *player; uint8_t pad24[2]; uint8_t state; } WtGobj; typedef struct WtPl { uint8_t pad000[0x204]; int32_t sniper; } WtPl; typedef struct WtWeapon { int16_t pad_00; int16_t death_action; uint32_t accuracy : 6; uint32_t near_damage : 10; uint32_t far_damage : 10; uint32_t pad_bits : 6; uint8_t pad_08[28]; } WtWeapon; extern WtWeapon npcWeaponInfo[]; extern WtGobj **wtGobjs __asm__("gGobjArray"); extern WtGobj *wtP1 __asm__("gPlayerInfo"); extern WtGobj *wtP2 __asm__("sf_gPlayer2Info"); extern uint8_t *wtObjInfo __asm__("gameObjectsInfo"); extern int16_t particleTaserState; extern uint8_t D_8011F724; extern int32_t D_8011F15C; extern int16_t D_8011F158; extern int16_t gTaserGobjID; extern WtVec D_8010A78C; extern uint8_t sf_camera_fade_flag_8011f650; extern struct WtCam { uint8_t pad00[6]; uint16_t flags; uint8_t pad08[472]; } wtCams[] __asm__("gCameraArray"); extern WtVec *SniperGetTarget(WtGobj *gobj, int32_t *id); extern void ParticleTaserSetTarget(WtGobj *gobj, int32_t bone); extern void wtParticleTaser(WtGobj *gobj, void *aim) __asm__("ParticleTaser"); extern void NPCDamagedByPC(int32_t id); extern void DamageShowFlakJacketMsg(int32_t id); extern void wtDamage(int16_t from, int16_t by, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ"); extern int32_t SysPlaySong(int32_t a, int32_t b, void *c, int32_t d); extern void SysStopSong(int32_t a, int32_t b); extern void CASRequestAction(int32_t id, int32_t action); extern void NPCSoundGobj(int32_t a, int32_t id, void *c, int32_t d); extern void EGSGeometryINT_GetXZDistancePoint2Point(WtVec *a, WtVec *b, int32_t *out); extern void EGSGeometryINT_GetDistancePointToPoint(WtVec *a, WtVec *b, int32_t *out); extern void wtNormal(WtVec *in, WtVec *out) __asm__("GTEMath_VectorNormal"); extern void EGSGeometry_VectorRotateYXZ(WtVec *in, WtVec *rot, WtVec *out); extern int32_t EGSMathFIXMul(int32_t a, int32_t b); extern int rand(void); extern void JoystickSetCamtrollerModeInteraction(WtGobj *gobj, int32_t on, WtGobj *who, WtVec *at, void *arg, int32_t f); extern void JoystickSetCamtrollerModeTaser(WtGobj *gobj, int32_t on, WtGobj *vic, int32_t f); extern void CameraSetTarget(uint8_t *cam, uint8_t *target); extern void NPCPutFireOnNPCShow(int32_t id); extern void func_800A0F4C(WtGobj *gobj); extern void wtDirOff(WtGobj *gobj, int32_t a, int32_t b) __asm__("JoystickDirInputDeactivate"); extern void ParticleTaserRetract(void); extern void JoystickCameraRequestGetBehind(WtGobj *gobj); static inline uint8_t WtFriendly(WtGobj *g) { int32_t r = 0; uint8_t *info; if (g == wtP1 || g == wtP2 || ((info = (uint8_t *)(g->id * 76 + (uintptr_t)wtObjInfo))[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000))) r = 1; return r; } static inline int16_t WtDmg(int32_t d) { if (d == 1022) return -2; return d; } static inline int32_t WtBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline int32_t WtK(int32_t d) { int32_t v = d * 3 / 4; int32_t m, k; m = 128; if (v < 128) m = v; k = 16; if (k < m) k = m; return k; } void WeaponTaser(WtGobj *gobj, uint8_t fire)
{
    /* FORCED: one_field_struct_view (WtPl) for player +0x204 in the fire path */

    uint8_t *pl;
    uint8_t *sn;
    void *camArg;
    int32_t stop = 0;

    pl = gobj->player;
    sn = pl + 0x200;
    camArg = pl + 0xe4;
    if (fire) {
        if (particleTaserState == 0 && D_8011F724) {
            WtGobj *target;

            D_8011F15C = -1;
            D_8011F724 = 0;
            target = 0;
            if (((WtPl *)pl)->sniper && gTaserGobjID == -1) { /* FORCED: one_field_struct_view - lets sched move the load above the gp-flag stores */
                int32_t hitId;
                WtVec *aim;
                uint32_t i;

                aim = SniperGetTarget(gobj, &hitId);
                if (hitId >= 0)
                    target = wtGobjs[hitId];
                if (target != 0 && !(WtFriendly(target) && !(*(uint32_t *)(sn + 0xc) & 1) && (*(uint32_t *)(sn + 0xc) & 0x6000))
                    && !WtBit(target->bits, 10) && !(target->npc && (*target->npc & 1))
                    && target->health[4] != 0x7fff && target->health[4] > 0) {
                    int32_t bone = -1;
                    uint32_t bits = *(uint32_t *)(sn + 0xc);
                    int32_t b;

                    gTaserGobjID = hitId;
                    for (b = 0; b < 15; b++) {
                        if (bits & 1) {
                            bone = b;
                            break;
                        }
                        bits >>= 1;
                    }
                    ParticleTaserSetTarget(target, bone);
                    wtParticleTaser(gobj, aim);
                    NPCDamagedByPC(gTaserGobjID);
                    *(int16_t *)gobj->target = hitId;
                } else {
                    gTaserGobjID = -1;
                    wtParticleTaser(gobj, aim);
                    if (hitId >= 0 && WtFriendly(wtGobjs[hitId]))
                        DamageShowFlakJacketMsg(hitId);
                }
                if (*(uint32_t *)(sn + 0x194) != 0) {
                    for (i = 0; i < *(uint32_t *)(sn + 0x194); i++) {
                        WtGobj *w = ((WtGobj **)(sn + 0x7c))[i];

                        if (wtObjInfo[w->id * 76 + 42] == 41)
                            stop = 1;
                        else
                            wtDamage(gobj->id, gobj->id, ((WtGobj **)(sn + 0x7c))[i]->id, WtDmg(npcWeaponInfo[18].near_damage), 16);
                    }
                }
            } else {
                int16_t tid = *(int16_t *)gobj->target;

                if (tid >= 0 && *(int16_t *)(gobj->target + 0x3e) > 0 && gTaserGobjID == -1) {
                    WtGobj *hit = wtGobjs[tid];

                    if ((uint32_t)(hit->state - 1) < 2 && hit->health[4] > 0 && !WtBit(hit->bits, 10)
                        && !(hit->npc && (*hit->npc & 1))) {
                        if (WtFriendly(hit))
                            DamageShowFlakJacketMsg(hit->id);
                        else if (hit->health[4] != 0x7fff)
                            target = hit;
                    }
                }
                if (target) {
                    ParticleTaserSetTarget(target, -1);
                    gTaserGobjID = target->id;
                    wtParticleTaser(gobj, gobj->target + 0x4c);
                } else if (*(uint32_t *)gobj->target & 0x20000) {
                    wtParticleTaser(gobj, gobj->target + 0x4c);
                } else {
                    wtParticleTaser(gobj, gobj->target + 0x5c);
                }
                if (*(int16_t *)(gobj->target + 0x44) >= 0) {
                    if (wtObjInfo[*(int16_t *)(gobj->target + 0x44) * 76 + 42] == 41)
                        stop = 1;
                    else
                        wtDamage(gobj->id, gobj->id, *(int16_t *)(gobj->target + 0x44), WtDmg(npcWeaponInfo[18].near_damage), 16);
                }
            }
            SysPlaySong(1, 13, gobj, 0);
        } else if (particleTaserState == 2) {
            WtGobj *hit;

            if (gTaserGobjID == -1) {
                stop = 1;
                goto done;
            }
            hit = wtGobjs[gTaserGobjID];
            if (!hit->npc || !(*hit->npc & 0x80)) {
                stop = 1;
                goto done;
            }
            if (D_8011F15C == -1) {
                if (hit->health[4] > 0) {
                    CASRequestAction(gTaserGobjID, 0x51);
                    NPCSoundGobj(1, gTaserGobjID, 0, 0xc80);
                    D_8011F15C = 0;
                    if (hit->npc && (hit->npc[1] & 0x10000))
                        D_8011F15C = 30;
                }
            } else {
                if (!*(int32_t *)(gobj->player + 0x204)) {
                    WtVec from, to, dir, out, ofs, rot;
                    int32_t dist;
                    WtGobj *vic;
                    uint8_t close;
                    uint8_t *cam;

                    rot = D_8010A78C;
                    vic = wtGobjs[gTaserGobjID];
                    close = 0;

                    if (((uint8_t *)vic->bits)[12] == 2 || WtBit(vic->bits, 20))
                        close = 1;
                    cam = *(uint8_t **)(gobj->player + 0xe0);
                    from = *gobj->move;
                    to = *vic->move;
                    EGSGeometryINT_GetXZDistancePoint2Point(&from, &to, &dist);
                    dir.x = from.x - to.x;
                    dir.y = from.y - to.y;
                    dir.z = from.z - to.z;
                    wtNormal(&dir, &dir);
                    EGSGeometry_VectorRotateYXZ(&dir, &rot, &out);
                    ofs.x = EGSMathFIXMul(out.x, WtK(dist));
                    ofs.y = EGSMathFIXMul(out.y, WtK(dist));
                    ofs.z = EGSMathFIXMul(out.z, WtK(dist));
                    EGSGeometryINT_GetDistancePointToPoint(&from, &to, &dist);
                    ofs.x += from.x;
                    ofs.y += from.y;
                    ofs.z += from.z;
                    ofs.y += 0xa0;
                    if (!WtBit(vic->bits, 0x22) && *(int32_t *)(cam + 0x134) != 13 && *(int32_t *)(cam + 0x134) != 7) {
                        if ((dist < 0x141 && (rand() & 1)) || (dist < 0x1e1 && close)) {
                            JoystickSetCamtrollerModeInteraction(gobj, 1, gobj, &ofs, camArg, 1);
                        } else {
                            JoystickSetCamtrollerModeTaser(gobj, 1, vic, 1);
                            if (dist < 0x141 || close) {
                                *(int32_t *)(cam + 0xb0) = 0x9c;
                                cam[0xd4] = 1;
                                CameraSetTarget(*(uint8_t **)(cam + 0xa4) + 0x798, cam + 0xa8);
                            }
                        }
                        sf_camera_fade_flag_8011f650 = 1;
                        wtCams[0].flags |= 0x40;
                    }
                }
                if (++D_8011F15C == 31) {
                    NPCPutFireOnNPCShow(gTaserGobjID);
                    NPCSoundGobj(1, gTaserGobjID, 0, 0x3e80);
                }
                if (D_8011F158 == -1)
                    D_8011F158 = SysPlaySong(1, 0x2c, wtGobjs[gTaserGobjID], 0);
                func_800A0F4C(wtGobjs[gTaserGobjID]);
                if (!*(int32_t *)(sn + 4)) {
                    if (*(int16_t *)(gobj->target + 0x40) == gTaserGobjID && !(*(uint32_t *)gobj->target & 0x20000))
                        stop = 1;
                } else {
                    int32_t id2;

                    SniperGetTarget(gobj, &id2);
                    if (id2 >= 0 && id2 != gTaserGobjID)
                        stop = 1;
                }
            }
        }
    done:
        if (D_8011F724)
            wtDirOff(gobj, -1, 0);
    } else {
        D_8011F724 = 1;
        stop = 1;
    }
    if (stop) {
        if (particleTaserState) {
            if (!*(int32_t *)(gobj->player + 0x204)) {
                int32_t m = *(int32_t *)(*(uint8_t **)(gobj->player + 0xe0) + 0x134);
                uint8_t behind = 0;

                if (m == 13 || m == 7)
                    behind = 1;
                JoystickSetCamtrollerModeInteraction(gobj, 0, gobj, 0, camArg, 1);
                JoystickSetCamtrollerModeTaser(gobj, 0, 0, 1);
                sf_camera_fade_flag_8011f650 = 0;
                if (behind)
                    JoystickCameraRequestGetBehind(gobj);
                wtCams[0].flags &= ~0x40;
            }
            ParticleTaserRetract();
            if (gTaserGobjID != -1) {
                if (wtGobjs[gTaserGobjID]->health[4] > 0) {
                    if (D_8011F15C >= 30)
                        wtDamage(gobj->id, gobj->id, gTaserGobjID, 0x7fff, 0x52);
                    else
                        CASRequestAction(gTaserGobjID, 0x53);
                }
                gTaserGobjID = -1;
            }
            wtDirOff(gobj, 0, 0);
            D_8011F15C = -1;
        }
        if (D_8011F158 != -1) {
            SysStopSong(1, D_8011F158);
            D_8011F158 = -1;
        }
    }
}
