#include "sf/recovered.h"

/* iPlayerShoot (SF2 0x8003EC88, 2896 bytes; SYPHON.MAP name, prototype 0x8003E87C): the player's shoot handler. Bails out
 * (taser release, burst reset) when dead, busy or in a blocked state; on action 6 checks rounds (func_8003EA08), requests
 * the fire animation, handles the taser, hold-type fire actions and the fire-rate timer, flashes the gun, counts the
 * multiplayer shot streak, then fires through SniperShoot (sniper mode) or TargetShoot and applies DamageGOBJ to the hit
 * target with the weapon's near/far damage (1022 = -2, incapacitate) by fuzzy distance; otherwise subtracts a round or
 * plays the empty song. Fresh C written from the US retail code.
 * FORCED MATCH (6 constructs, marked FORCED below and listed in forced_match), all in the near/far damage block: the near
 * damage register must not inherit damage's a3 preference (gcc 2.7.2 global.c expand_preferences gives a pseudo that dies
 * in 'damage = d' damage's preferences). d is kept live past the copy by an empty asm use after the explicit int16
 * conversion temporary ext (the asm must not sit at the join label: reorg stops at any asm and would not steal the sll
 * for the near jump); the two (int16_t) casts keep extract_bit_field from building the field in d; the $2 hint on r
 * replaces the v0 preference that the far d used to pass on. Publisher screen: the shared d is steering too (two locals: 2,904 B) and is flagged. Natural-looking constructs a reviewer may judge: one d
 * variable for both arms, the far test written '!=' and the near arm's 'goto unhurt' into the far arm's -2 block (this
 * goto is what keeps the far arm from if-conversion and gives retail's cross-jumped near/far layout).
 * Best natural variant (local ec88_u9.c): exact size, 3 differing lines (near d in a3, retail v1). */

/* iPlayerShoot: player weapon fire handler */
typedef struct SfPsVec { int32_t x, y, z, pad; } SfPsVec; typedef struct SfPsWeapon { uint8_t pre[12]; uint32_t w0 : 27; uint32_t hold : 3; uint32_t w0b : 2; uint32_t fireMode : 3; uint32_t w4b : 29; int16_t h8; int16_t kind; uint32_t w12a : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t w12b : 6; uint32_t w16; uint32_t flash; } SfPsWeapon; typedef struct SfPsShoot { int32_t burst; uint32_t lastTick; int32_t held; uint32_t flags; int32_t w16; uint8_t *grenade; int32_t w24; SfPsVec aim; int16_t targetBone; int16_t targetId; union { uint32_t word; uint8_t byte[4]; } state; } SfPsShoot; extern SfPsWeapon gWeaponInfo[]; extern uint8_t **gGobjArray_l __asm__("gGobjArray"); extern uint32_t gExeTick_l __asm__("gExeTick"); extern uint32_t gSystemTick_l __asm__("gSystemTick"); extern uint8_t gMultiPlayerFlag_l __asm__("gMultiPlayerFlag"); extern int16_t particleTaserState; extern void (*D_8011F610)(int32_t id, int32_t a); extern int32_t D_8011F5F4; extern int32_t playerWeaponActionPending; extern uint32_t D_8011F5FC; extern uint8_t *D_8011F600; extern void WeaponTaser(uint8_t *obj, int32_t on); extern void WeaponGetRounds(uint8_t *obj, int32_t weapon, int32_t *rounds, int32_t *clips); extern void SysPostMessage_l(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage"); extern uint8_t func_8003EA08(uint8_t *obj, int32_t weapon, int32_t rounds); extern void CASRequestAction(int32_t id, int32_t action); extern void PlayerShootCASAnimCB(int32_t id, int32_t a, int32_t b); extern int32_t WeaponGetPlayerFireRate(int32_t weapon); extern uint8_t GameSysIsTime_l(uint32_t tick, int32_t delay) __asm__("GameSysIsTime"); extern void WeaponSubRound(uint8_t *obj, int32_t a); extern void EGSAnimGunFlash2(uint8_t *anim, int32_t a, uint32_t flash); extern void func_8014BA1C(uint8_t *obj, int32_t a); extern void SniperShoot(uint8_t *obj); extern int32_t TargetShoot(uint8_t *obj, int32_t canHit, int32_t c); extern void EGSGeometry_GetFuzzyDistancePoint2Point_l(uint8_t *a, SfPsVec *b, int32_t *dist) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t damage, int16_t kind); extern void SysPlaySong(int32_t a, int32_t song, int32_t c, int32_t d); extern SfPsVec *SniperGetTarget(uint8_t *obj, int32_t *out); extern void WeaponGrenadeGetThrowPointForTargetedGobj(uint8_t *gobj, SfPsVec *out); static inline int32_t dirBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline uint32_t PsFireMode(int32_t weapon) { return gWeaponInfo[weapon].fireMode; } void iPlayerShoot(uint8_t *obj, int32_t action)
{
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define B(o, n) (*(uint8_t *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))
#define PL P(obj, 32)
    int32_t rounds, clips;
    SfPsShoot *si;
    int32_t weapon;

    weapon = W(PL, 0xcc);
    si = (SfPsShoot *)(PL + 4);
    if (H(P(obj, 24), 8) <= 0 || (W(STATE, 8) & 0x30) || dirBit(FLAGS, 24) || dirBit(FLAGS, 19) ||
        W(P(PL, 0xe0), 308) == 17 || (STATE[12] == 8 && (!dirBit(FLAGS, 21) || (uint32_t)(weapon - 22) < 2))) {
        if (action == 7) {
            WeaponTaser(obj, 0);
            si->flags |= 4;
        }
        si->burst = 0;
        return;
    }
    WeaponGetRounds(obj, weapon, &rounds, &clips);
    if (action == 6) {
        if (func_8003EA08(obj, weapon, rounds))
            return;
        if (W(PL, 0x204) == 0) {
            if (!dirBit(FLAGS, 8)) {
                CASRequestAction(H(obj, 2), 43);
                si->flags = (si->flags & ~3) | 1;
                if (STATE[12] == 8 || STATE[12] == 17)
                    PlayerShootCASAnimCB(H(obj, 2), 22, 1);
                return;
            }
            if (dirBit(FLAGS, 8) && !dirBit(FLAGS, 5) && !(W(STATE, 8) & 0x10)) {
                if (STATE[12] == 8 || STATE[12] == 17)
                    PlayerShootCASAnimCB(H(obj, 2), 22, 1);
                return;
            }
        }
        if (weapon == 18 && particleTaserState != 3) {
            WeaponTaser(obj, 1);
            return;
        }
        if (PsFireMode(weapon) == 1 || PsFireMode(weapon) == 2) {
            if (gWeaponInfo[weapon].hold == 1)
                CASRequestAction(H(obj, 2), 59);
            else if (gWeaponInfo[weapon].hold == 2)
                CASRequestAction(H(obj, 2), 60);
        }
        if (GameSysIsTime_l(si->lastTick, WeaponGetPlayerFireRate(weapon))) {
            if ((PsFireMode(weapon) == 0 && (si->flags & 4)) || PsFireMode(weapon) == 1 ||
                PsFireMode(weapon) == 2) {
                si->lastTick = gExeTick_l;
                si->flags &= ~4;
                if (rounds != 0) {
                    si->burst++;
                    WeaponSubRound(obj, 0);
                    EGSAnimGunFlash2(P(obj, 8), 3, gWeaponInfo[W(PL, 0xcc)].flash);
                    if (gMultiPlayerFlag_l) {
                        if (D_8011F600 != obj && gSystemTick_l - D_8011F5FC < 60) {
                            D_8011F600 = obj;
                            D_8011F5FC = gSystemTick_l;
                            D_8011F5F4++;
                        }
                        if (gSystemTick_l - D_8011F5FC >= 60)
                            D_8011F5F4 = 0;
                        if (D_8011F5F4 > 10) {
                            D_8011F5F4 = 0;
                            func_8014BA1C(obj, 0);
                            D_8011F5FC = gSystemTick_l;
                        }
                        W(P(PL, 0x52c), 32)++;
                    }
                    if (W(PL, 0x204)) {
                        SniperShoot(obj);
                    } else if (TargetShoot(obj, 1, 0)) {
                        uint8_t *target = gGobjArray_l[H(P(obj, 20), 0)];
                        SfPsVec pos;
                        int32_t dist;
                        int32_t damage;
                        int32_t ext;
                        int32_t d; /* FORCED: shared_steering_variable - one d for the near and far damage (split into two locals: 2,904 B, not exact) */
                        register int32_t r __asm__("$2"); /* FORCED: register_hint - gives r/damage v0 (the far d no longer passes it on) */

                        if (D_8011F610)
                            D_8011F610(H(target, 2), 0);
                        if (P(target, 28)) {
                            dist = H(P(target, 28), 14);
                        } else {
                            uint8_t *frame = P(P(target, 8), 12);

                            pos.x = W(frame, 20);
                            pos.y = W(frame, 24);
                            pos.z = W(frame, 28);
                            pos.y = -pos.y;
                            EGSGeometry_GetFuzzyDistancePoint2Point_l(P(obj, 12), &pos, &dist);
                        }
                        if (dist < 961) {
                            d = (int16_t)gWeaponInfo[weapon].nearDamage; /* FORCED: no_op_cast - keeps the bitfield extract out of d */
                            if (d == 1022)
                                goto unhurt;
                            damage = d;
                        } else {
                            d = (int16_t)gWeaponInfo[weapon].farDamage; /* FORCED: no_op_cast */
                            if (d != 1022) {
                                r = d;
                            } else {
                            unhurt:
                                r = -2;
                            }
                            damage = r;
                        }
                        ext = (int16_t)damage; /* FORCED: single_use_temporary - places the asm below the sll/sra */
                        __asm__ volatile ("" : : "r"(d)); /* FORCED: empty_asm_use - near d must not die in 'damage = d' */
                        DamageGOBJ(H(obj, 2), H(obj, 2), H(target, 2), ext, gWeaponInfo[weapon].kind);
                        playerWeaponActionPending++;
                        if (gMultiPlayerFlag_l)
                            W(P(PL, 0x52c), 36)++;
                    } else {
                        playerWeaponActionPending = 0;
                    }
                } else if (si->burst > 100) {
                    si->burst = 0;
                } else if (clips != 0 && STATE[12] != 8) {
                    WeaponSubRound(obj, 0);
                } else {
                    SysPlaySong(1, 18, 0, 0);
                }
            }
        }
        if (si->burst == 101 || si->burst == 102)
            SysPostMessage_l(6, 4, H(obj, 2), H(obj, 2), 0, 0, 0, 0);
        else if (si->burst > 102)
            si->burst = 0;
    } else if (action == 7) {
        si->flags |= 4;
        si->state.word |= 1;
        if (weapon == 18) {
            WeaponTaser(obj, 0);
            si->state.byte[1] = 0;
            return;
        }
        if (dirBit(FLAGS, 10) || dirBit(FLAGS, 12) || dirBit(FLAGS, 32) || dirBit(FLAGS, 24)) {
            si->burst = 0;
            si->state.byte[1] = 0;
            return;
        }
        if ((uint32_t)(weapon - 22) < 2 && si->grenade[0] != 0 && rounds != 0 && !dirBit(FLAGS, 11)) {
            W(si->grenade, 4) = weapon;
            if (!(si->state.word & 2)) {
                si->held = gExeTick_l - si->lastTick;
                si->state.word |= 2;
            }
            if (si->state.byte[1] != 0) {
                si->state.word |= 4;
            } else if (W(PL, 0x204) && !(si->state.word & 4)) {
                int32_t spot;

                si->aim = *SniperGetTarget(obj, &spot);
                si->state.word |= 4;
            } else if (H(P(obj, 20), 0) >= 0 && !(si->state.word & 8)) {
                si->targetBone = H(P(obj, 20), 62);
                si->targetId = H(P(obj, 20), 0);
                si->state.word |= 8;
                WeaponGrenadeGetThrowPointForTargetedGobj(gGobjArray_l[si->targetId], &si->aim);
                si->state.word |= 4;
            }
            CASRequestAction(H(obj, 2), 116);
            si->state.byte[1] = 0;
            return;
        }
        if (PsFireMode(weapon) == 1 && rounds != 0 && si->burst < 3) {
            si->burst += 100;
            SysPostMessage_l(6, 4, H(obj, 2), H(obj, 2), 0, 0, 0, 0);
            si->state.byte[1] = 0;
            return;
        }
        si->burst = 0;
        si->state.byte[1] = 0;
    }
}
