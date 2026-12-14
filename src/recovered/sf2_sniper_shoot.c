#include "sf/recovered.h"

/* SniperShoot (SF2 0x8004A264, 2268 bytes; SYPHON.MAP name, called by iPlayerShoot in sniper mode): fires a sniper/scoped
 * shot. Requests the shot recoil (not for grenade/gas weapons), damages every window object the sniper ray crossed, handles
 * the grenade and tear gas launchers, explosions and gas clouds, then resolves the hit: a window record, a game object
 * (bone hit flags: head shot, friendly hit, armour, plain far damage; or a fuzzy-distance near/far damage for objects
 * without bones) with DamageGOBJ and the queued extra targets and multiplayer counters, or terrain (bullet hole); the
 * no-hit case draws a tracer. Weapon damage 1022 maps to -2 (incapacitate). Fresh C written from the US retail code.
 * FORCED MATCH (3 constructs, marked FORCED below and listed in forced_match): an empty asm in the 1022 arm of the damage
 * remap helper SsDmg (gcc 2.7.2 jump.c would otherwise if-convert 'if (d != 1022) r = d; else r = -2;' into
 * 'r = -2; if (d != 1022) r = d;'; with the else arm kept, jump2 cross-jumps the remap sites in retail's direction:
 * site 2 keeps its -2, its copy joins the final site's copy, and the bones-far and distance-near sites merge into site 2),
 * an a1 register hint on the bones-hit word, and a0-a2 argument hints with an empty asm use in the tracer call.
 * Natural-looking constructs a reviewer may judge: the remap test written '!=' (else arm -2). Without the SsDmg asm
 * (the earlier '==' remap form, other hints kept) the build is 3 words off at 0x8004A6E8 (cross-jump direction). */

/* SniperShoot: sniper shot resolution and damage */
typedef struct SfSsVec { int32_t x, y, z, pad; } SfSsVec; typedef struct SfSsHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSsVec normal; SfSsVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSsHit; static inline uint8_t SsIsObj(SfSsHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; } static inline int32_t SsId(SfSsHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; } static inline uint8_t SsFriendly(uint8_t *g) { extern uint8_t *gPlayerInfo; extern uint8_t *sfSsP2 __asm__("sf_gPlayer2Info"); extern uint8_t *gameObjectsInfo; int32_t r = 0; uint8_t *info; if (g == gPlayerInfo || g == sfSsP2) r = 1; else { info = (uint8_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo); if (info[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000)) r = 1; } return r; } /* FORCED: the empty asm after r = -2 keeps jump.c from if-converting the 1022 arm (it is not a single set) so every remap site keeps the else-arm layout that jump2 cross-jumps like retail. */ static inline int32_t SsDmg(int16_t d) { int32_t r; if (d != 1022) r = d; else { r = -2; __asm__ volatile (""); } return r; } static inline int16_t SsDmgL(int32_t d) { if (d == 1022) return -2; return d; }  void SniperShoot(uint8_t *gobj)
{
    typedef struct SfSsWindow { SfSsVec normal; SfSsVec pos; uint8_t *owner; } SfSsWindow;
    typedef struct SfSsSniper {
        uint8_t pad_00[12];
        int32_t bones_hit;
        int16_t extra[4];
        int16_t gobj_hit;
        int16_t box_hit;
        uint8_t pad_1c[96];
        uint8_t *windows[7];
        SfSsWindow records[7];
        uint32_t window_count;
    } SfSsSniper;
    typedef struct SfSsAim {
        uint32_t flags;
        uint8_t pad_04[68];
        int16_t material;
        int16_t pad_4a;
        SfSsVec hit_pos;
        uint8_t pad_5c[16];
        SfSsVec hit_normal;
        uint8_t pad_7c[16];
        SfSsHit last;
    } SfSsAim;
    typedef struct SfSsWeapon {
        int16_t pad_00;
        int16_t death_action;
        uint32_t accuracy : 6;
        uint32_t near_damage : 10;
        uint32_t far_damage : 10;
        uint32_t pad_bits : 6;
        uint8_t pad_08[28];
    } SfSsWeapon;
    extern SfSsWeapon npcWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern SfSsHit *losBlocker;
    extern uint32_t sniperMultiplayerMode;
    extern int32_t playerWeaponActionPending;
    extern uint8_t *gLevData2;
    /* FORCED: duplicate_extern_alias - the sfSs* __asm__ alias names stand in for externs that recovered.h types differently. */ extern void (*sfSsHitCallback)(int16_t id) __asm__("D_8011F610");
    extern uint8_t **sfSsGobjs __asm__("gGobjArray");
    extern void sfSsRecoil(uint8_t *gobj, int32_t mode) __asm__("AnimateGobjRequestShotRecoil");
    extern void sfSsDamage(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfSsGrenade(int16_t id, SfSsVec *at) __asm__("ParticleGrenadeLauncher");
    extern void sfSsTearGas(int16_t id, SfSsVec *at) __asm__("ParticleTearGasLauncher");
    extern void sfSsExplode(int16_t id, SfSsVec *at, uint8_t mode) __asm__("DamageExplosion");
    extern void sfSsGas(int16_t id, SfSsVec *at, uint8_t mode, int32_t weapon) __asm__("DamageGasCloud");
    extern void sfSsHitWall(int32_t id, SfSsVec *at, SfSsVec *normal, int32_t color) __asm__("ParticleHitWall");
    extern void sfSsSound(int32_t kind, void *move, int32_t range, int32_t extra) __asm__("NPCSound");
    extern void sfSsSighting(uint8_t *npc) __asm__("NPCRecordPlayerSighting");
    extern void sfSsDistance(SfSsVec *a, SfSsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfSsTerrain(int16_t id, SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int16_t fx) __asm__("DamageTerrainWithBulletHole");
    extern void sfSsTracer(uint8_t *gobj, SfSsVec *at, int32_t mode) __asm__("ParticleTracer");
#define SS_DMG(d) SsDmg(d)
    int32_t dmg = 0;
    int32_t win = -1;
    uint8_t *pi = *(uint8_t **)(gobj + 32);
    int32_t flag = 1;
    int32_t weapon = *(int32_t *)(pi + 204);
    SfSsAim *ai = *(SfSsAim **)(gobj + 20);
    SfSsVec from = **(SfSsVec **)(gobj + 12);
    SfSsSniper *sn = (SfSsSniper *)(pi + 512);
    SfSsVec at;
    int32_t dist;
    uint8_t *rt;
    uint8_t head;
    uint32_t i;

    if (!(weapon == 22 || weapon == 23 || weapon == 19 || weapon == 20))
        sfSsRecoil(gobj, 0);
    else
        flag = 0;
    if (sn->window_count != 0) {
        for (i = 0; i < sn->window_count; i++) {
            uint8_t *w = sn->windows[i];

            if (w[38] == 15)
                win = i;
            else
                sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(w + 2), SsDmgL(npcWeaponInfo[weapon].near_damage), 2194);
        }
    }
    if (weapon == 21) {
        sfSsGrenade(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (weapon == 28) {
        sfSsTearGas(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (!(ai->flags & 0x20000)) {
        if (weapon == 22) {
            sfSsExplode(*(int16_t *)(gobj + 2), &ai->hit_pos, 1);
            return;
        }
        if (weapon == 23) {
            sfSsGas(*(int16_t *)(gobj + 2), &ai->hit_pos, 1, 23);
            return;
        }
        if (win >= 0) {
            SfSsWindow *rec;

            ai->last.kind = 1;
            rec = &sn->records[win];
            ai->last.owner = rec->owner;
            ai->last.normal = rec->normal;
            ai->last.pos = rec->pos;
            losBlocker = &ai->last;
            ai->hit_normal = rec->normal;
            ai->hit_pos = rec->pos;
        }
        if (SsIsObj(&ai->last)) {
            int32_t action;
            SfSsSniper *s2;
            int32_t k;

            head = 0;
            rt = sfSsGobjs[SsId(&ai->last)];
            if ((uint32_t)(rt[38] - 1) < 2) {
                register int32_t bh __asm__("a1") = sn->bones_hit; /* FORCED: a1 register hint */ if (bh) {
                    if (*(int16_t *)(*(uint8_t **)(rt + 24) + 8) != 32767) {
                        if (sfSsHitCallback)
                            sfSsHitCallback(*(int16_t *)(rt + 2));
                        if (weapon == 17 && !(sn->bones_hit & 1) && !((sn->bones_hit & 0x6000) && SsFriendly(rt))) {
                            dmg = -2;
                        } else if (sn->bones_hit & 1) {
                            if (gMultiPlayerFlag && !(sniperMultiplayerMode & 1)) {
                                dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                            } else {
                                dmg = 32767;
                                head = 1;
                            }
                        } else if (sn->bones_hit & 0x6000) {
                            dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                            if (SsFriendly(rt))
                                dmg = -dmg;
                            else if ((uint32_t)(weapon - 14) < 2)
                                dmg = 32767;
                        } else if (sn->bones_hit & 0x8000) {
                            dmg = 0;
                            sfSsHitWall(-1, &ai->hit_pos, &ai->hit_normal, 0xC0FFFF);
                        } else {
                            dmg = SS_DMG(npcWeaponInfo[weapon].far_damage);
                        }
                    } else {
                        dmg = -SS_DMG(npcWeaponInfo[weapon].near_damage);
                    }
                } else if (sn->box_hit >= 0) {
                    uint8_t *g = sfSsGobjs[sn->box_hit];

                    sfSsSound(1, *(void **)(g + 12), 480, -1);
                    sfSsSighting(g);
                }
            } else {
                int32_t *f = (int32_t *)*(uint8_t **)(*(uint8_t **)(rt + 8) + 12);

                at.x = f[5];
                at.y = f[6];
                at.z = f[7];
                at.y = -at.y;
                sfSsDistance(&from, &at, &dist);
                if (dist < 961)
                    dmg = SS_DMG(npcWeaponInfo[weapon].near_damage);
                else
                    dmg = SS_DMG(npcWeaponInfo[weapon].far_damage);
            }
            if (dmg == 0)
                return;
            action = head ? 89 : npcWeaponInfo[weapon].death_action;
            s2 = (SfSsSniper *)(*(uint8_t **)(gobj + 32) + 512);
            if (gMultiPlayerFlag) {
                (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1324))[9]++;
                if (action == 89 && *(int16_t *)(*(uint8_t **)(rt + 24) + 14) != action)
                    (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1324))[7]++;
            }
            sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(rt + 2), dmg, action);
            for (k = 0; k < 4; k++) {
                if (s2->extra[k] >= 0) {
                    sfSsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), s2->extra[k], 32767, action);
                    s2->extra[k] = -1;
                }
            }
            if (gobj[38] != 2)
                return;
            playerWeaponActionPending = playerWeaponActionPending < 0 ? 1 : playerWeaponActionPending + 1;
            return;
        }
        if (!flag)
            return;
        {
        SfSsVec dir;
        dir.x = from.x - ai->hit_pos.x;
        dir.y = from.y - ai->hit_pos.y;
        dir.z = from.z - ai->hit_pos.z;
        if (ai->material == 0)
            ai->material = gLevData2[19];
        sfSsTerrain(*(int16_t *)(gobj + 2), &ai->hit_pos, &ai->hit_normal, &dir, ai->material);
        }
    } else {
        /* FORCED: argument register hints and an empty asm use keep the tracer arguments ahead of the material store */ register uint8_t *tg __asm__("a0") = gobj; register SfSsVec *tp __asm__("a1") = &ai->hit_pos; register int32_t tz __asm__("a2") = 0; __asm__ volatile ("" : : "r"(tg), "r"(tp), "r"(tz)); ai->material = 25;
        sfSsTracer(tg, tp, tz);
    }
    playerWeaponActionPending = playerWeaponActionPending > 0 ? -1 : playerWeaponActionPending - 1;
#undef SS_DMG
}
