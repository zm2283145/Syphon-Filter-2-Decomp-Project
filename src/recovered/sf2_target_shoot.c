#include "sf/recovered.h"

/* TargetShoot (SF2 0x8004DDE0, 2808 bytes; SYPHON.MAP name, called by iPlayerShoot and other shot handlers): resolves a
 * non-sniper shot. Requests the shot recoil, reads the weapon (player weapon slot or the object's info table), takes the
 * shooter's and target's frames, runs TargetViewConeCheck for cone weapons, damages a blocking object (ref) and returns
 * when it is a window; with no target or no line of sight damages the victim by fuzzy distance (near/far damage, 1022
 * maps to -2) or leaves a bullet hole / terrain hit and counts a miss; otherwise rolls the hit chance (value against
 * rand), handles the misses (victim restore, nearby impact point, scatter, distance damage) and returns the hit value,
 * counting the player's shot streak. Fresh C written from the US retail code.
 * FORCED MATCH (marked FORCED below and listed in forced_match): an empty asm in the near-damage remap helper of the
 * first distance site; at the second distance site the iPlayerShoot recipe ($2 register hint on r, (int16_t) casts on
 * the damage loads, an explicit int16 temporary and an empty asm use of d, so d stays in v1); a second extern alias of
 * playerWeaponActionPending for the last streak update (the two updates are identical and jump2 would cross-jump them).
 * Natural-looking constructs a reviewer may judge: every zero return except the state-15 one written 'goto done' (this
 * keeps the state-15 'return 0' as the only v0 = 0 return block, which retail's other returns jump to), the near arm's
 * 'goto unhurt' into the far arm's -2 block and the far test written '!='. int16_t weapon is plain C.
 * Dropping the alias leaves 9 differing lines, dropping the $2 hint 8; no hint-free variant was built. */

/* TargetShoot: non-sniper shot resolution */
typedef struct SfTsVec { int32_t x, y, z, pad; } SfTsVec; static inline int32_t TsWeapon(uint8_t *g) { extern uint8_t *gPlayerInfo; extern uint8_t *sfTsP2 __asm__("sf_gPlayer2Info"); extern uint8_t *gameObjectsInfo; int32_t w; if (g == gPlayerInfo || g == sfTsP2) w = *(int32_t *)(*(uint8_t **)(g + 32) + 204); else w = *(uint16_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo + 36) & 0x3F; return w; } static inline int16_t TsR(int32_t d) { return d == 1022 ? -2 : d; } /* FORCED: empty asm before r = -2 keeps the near-damage 1022 arm of the first distance site from cross-jumping into the far arm (retail keeps it). */ static inline int32_t TsDmgA(int16_t d) { int32_t r; if (d == 1022) { __asm__(""); r = -2; } else r = d; return r; } static inline int32_t TsDmg(int16_t d) { int32_t r; if (d == 1022) r = -2; else r = d; return r; } int32_t TargetShoot(uint8_t *gobj, uint8_t canHit)
{
    typedef struct SfTsTarget {
        int16_t id;
        uint8_t pad_02[60];
        int16_t value;
        uint8_t pad_40[2];
        int16_t victim;
        int16_t ref;
        uint8_t pad_46[2];
        int16_t fx;
        uint8_t pad_4a[18];
        SfTsVec hit;
        uint8_t pad_6c[16];
        SfTsVec normal;
    } SfTsTarget;
    typedef struct SfTsFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTsFrame;
    typedef struct SfTsWeapon {
        uint8_t pad_00[12];
        uint32_t pad_bits : 27;
        uint32_t kind : 3;
        uint32_t pad_bits2 : 2;
        uint8_t pad_10[6];
        int16_t death_action;
        uint32_t accuracy : 6;
        uint32_t near_damage : 10;
        uint32_t far_damage : 10;
        uint32_t pad_bits3 : 6;
        uint8_t pad_1c[8];
    } SfTsWeapon;
    extern SfTsWeapon gWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sfTsP2 __asm__("sf_gPlayer2Info");
    extern uint8_t *gameObjectsInfo;
    extern uint8_t **sfTsGobjs __asm__("gGobjArray");
    extern uint8_t *gLevData2;
    extern int16_t gSysInfo;
    extern int32_t sfTsStreak __asm__("playerWeaponActionPending");
    /* FORCED: a second alias of playerWeaponActionPending keeps the two identical shot-streak updates from being cross-jumped into one (retail keeps both). */
    extern int32_t sfTsStreak2 __asm__("playerWeaponActionPending");
    extern void sfTsRecoil(uint8_t *gobj, int32_t mode) __asm__("AnimateGobjRequestShotRecoil");
    extern uint8_t sfTsCone(int16_t id, SfTsVec *me, SfTsVec *dir, int32_t range, int32_t angle, SfTsVec *at) __asm__("TargetViewConeCheck");
    extern void sfTsAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfTsDamage(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfTsDistance(SfTsVec *a, SfTsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfTsHole(int16_t id, SfTsVec *at, SfTsVec *normal, SfTsVec *dir, int16_t fx) __asm__("DamageTerrainWithBulletHole");
    extern void sfTsTerrain(int16_t id, SfTsVec *at, SfTsVec *normal, SfTsVec *dir, int16_t fx) __asm__("DamageTerrain");
    extern int32_t sfTsNoDamage(int16_t id) __asm__("NPCDoNoDamage");
    extern uint8_t sfTsNearby(uint8_t *gobj, SfTsVec *eye, SfTsVec *point, SfTsVec *normal) __asm__("iTargetGobjGetRandomNearbyPoint");
    extern int32_t rand(void);
    SfTsVec muzzle;
    SfTsVec me;
    SfTsVec tpos;
    SfTsVec dir;
    SfTsVec tdir;
    int32_t dist;
    uint8_t *t = 0;
    uint8_t visible = 1;
    SfTsTarget *target = *(SfTsTarget **)(gobj + 20);
    int32_t value = target->value;
    uint16_t fx;
    int16_t weapon;
    SfTsFrame *f;

    if (gobj == gPlayerInfo || gobj == sfTsP2)
        sfTsRecoil(gobj, 0);
    else
        sfTsRecoil(gobj, 1);
    fx = target->fx;
    if (target->fx == 0)
        fx = gLevData2[19];
    weapon = TsWeapon(gobj);
    f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = f->m[0][2];
    dir.y = f->m[1][2];
    dir.z = f->m[2][2];
    dir.y = -dir.y;
    me = **(SfTsVec **)(gobj + 12);
    if ((*(SfTsTarget **)(gobj + 20))->id >= 0) {
        t = sfTsGobjs[(*(SfTsTarget **)(gobj + 20))->id];
        f = *(SfTsFrame **)(*(uint8_t **)(t + 8) + 12);
        tpos.x = f->t[0];
        tpos.y = f->t[1];
        tpos.z = f->t[2];
        tpos.y = -tpos.y;
        f = *(SfTsFrame **)(*(uint8_t **)(t + 8) + 12);
        tdir.x = f->m[0][2];
        tdir.y = f->m[1][2];
        tdir.z = f->m[2][2];
        tdir.y = -tdir.y;
        if (gWeaponInfo[weapon].kind == 2)
            visible = sfTsCone(*(int16_t *)(gobj + 2), &me, &dir, 32000, 2048, &tpos);
    } else {
        sfTsAction(*(int16_t *)(gobj + 2), 43);
    }
    if (target->ref >= 0) {
        sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->ref, TsR(gWeaponInfo[weapon].far_damage), 2194);
        if (sfTsGobjs[target->ref][38] == 15) {
          done:
            return 0;
        }
    }
    if ((*(SfTsTarget **)(gobj + 20))->id < 0 || !visible) {
        int32_t dmg;
        int32_t victim;

        f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
        muzzle.x = f->t[0];
        muzzle.y = f->t[1];
        muzzle.z = f->t[2];
        muzzle.y = -muzzle.y;
        sfTsDistance(&muzzle, &target->hit, &dist);
        { int32_t w = weapon;
        if (dist < 961)
            dmg = TsDmgA(gWeaponInfo[w].near_damage);
        else
            dmg = TsDmg(gWeaponInfo[w].far_damage); }
        victim = target->victim;
        if (victim >= 0) {
            if (victim == *(int16_t *)(gPlayerInfo + 2))
                goto done;
            if (gMultiPlayerFlag && victim == *(int16_t *)(sfTsP2 + 2))
                goto done;
            sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), victim, dmg, gWeaponInfo[weapon].death_action);
            goto done;
        }
        if (weapon != 21 && weapon != 28)
            sfTsHole(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        else
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &dir, (int16_t)fx);
        if (gobj == gPlayerInfo || gobj == sfTsP2) {
            sfTsStreak = sfTsStreak > 0 ? -1 : sfTsStreak - 1;
            goto done;
        }
        goto done;
    }
    if (gobj[38] == 2) {
        if (value >= 120 && !sfTsNoDamage(*(int16_t *)(gobj + 2)))
            return value;
        value = 0;
    } else if (value >= 100 || weapon == 21 || weapon == 28) {
        return 100;
    }
    if (!canHit || value <= 0 || value < rand() % 100) {
        if (gobj[38] == 2) {
            uint8_t *vic = 0;

            if (target->victim >= 0)
                vic = sfTsGobjs[(*(SfTsTarget **)(gobj + 20))->victim];
            if (vic != 0 && !((uint32_t)(vic[38] - 1) < 2) && *(int16_t *)(*(uint8_t **)(vic + 24) + 8) > 0) {
                int32_t saved = target->id;

                target->id = -1;
                sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, TsR(gWeaponInfo[weapon].far_damage), gWeaponInfo[weapon].death_action);
                target->id = saved;
                goto done;
            }
            if ((**(int32_t **)(gobj + 20) & 0x20000) && (target->id == *(int16_t *)(gPlayerInfo + 2) || (gMultiPlayerFlag && target->id == *(int16_t *)(sfTsP2 + 2)))) {
                SfTsVec n;

                if (sfTsNearby(t, &me, &me, &n) != 1)
                    goto done;
                if (gSysInfo == 9 && weapon == 21) {
                    me = tpos;
                    fx = 25;
                    me.y -= 96;
                }
                sfTsHole(*(int16_t *)(gobj + 2), &me, &n, &n, (int16_t)fx);
                goto done;
            }
            if (vic == 0)
                sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
            goto done;
        }
        if (**(int32_t **)(gobj + 20) & 0x20000) {
            SfTsVec v;

            v.x = me.x - target->hit.x;
            v.y = me.y - target->hit.y;
            v.z = me.z - target->hit.z;
            target->hit.x += (v.x >> 4) + (rand() & 0xFF) - 127;
            target->hit.y += (v.y >> 4) + (rand() & 0xFF) - 127;
            target->hit.z += (v.z >> 4) + (rand() & 0xFF) - 127;
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &v, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != *(int16_t *)(gPlayerInfo + 2) && !(gMultiPlayerFlag && target->victim == *(int16_t *)(sfTsP2 + 2))) {
                f = *(SfTsFrame **)(*(uint8_t **)(gobj + 8) + 12);
                muzzle.x = f->t[0];
                muzzle.y = f->t[1];
                muzzle.z = f->t[2];
                muzzle.y = -muzzle.y;
                sfTsDistance(&muzzle, &target->hit, &dist);
                /* FORCED: $2 hint on r, (int16_t) casts on the damage loads, the ext temporary and the empty asm use of d keep d out of the a3 preference of dmg (iPlayerShoot recipe). */
                { int32_t w = weapon; int32_t d, dmg, ext; register int32_t r __asm__("$2");
                if (dist < 961) { d = (int16_t)gWeaponInfo[w].near_damage; if (d == 1022) goto unhurt; dmg = d; }
                else { d = (int16_t)gWeaponInfo[w].far_damage; if (d != 1022) r = d; else { unhurt: r = -2; } dmg = r; }
                ext = (int16_t)dmg; __asm__ volatile ("" : : "r"(d));
                sfTsDamage(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), target->victim, ext, gWeaponInfo[weapon].death_action);
                }
            }
        } else {
            sfTsTerrain(*(int16_t *)(gobj + 2), &target->hit, &target->normal, &target->normal, (int16_t)fx);
        }
        sfTsStreak2 = sfTsStreak2 > 0 ? -1 : sfTsStreak2 - 1;
        goto done;
    }
    sfTsStreak = sfTsStreak < 0 ? 1 : sfTsStreak + 1;
    return value;
}
