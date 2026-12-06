#include "sf/recovered.h"

/* Bulk sweep round 13: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* sf_func_80050EC4: Builds a steering vector: scales the input by 4096 with Y cleared, then shrinks it by the object's radius relative to its modulus; otherwise returns a sign-based diagonal or axis vector. */
void sf_func_80050EC4(uint8_t *obj, int32_t *in, int32_t flag, int32_t *out) {
    int32_t mod;
    int32_t r;
    int32_t d;
    int32_t k;
    int32_t s;
    /* Register hint: retail keeps the second sign in a1 (in is dead by then); emits no instructions. */
    register int32_t t __asm__("$5");
    int32_t x;
    int32_t h;

    if (flag & 0xFF) {
        h = *(int16_t *)(obj + 0x5E);
        out[0] = in[0] << 12;
        out[1] = in[1] << 12;
        out[2] = in[2] << 12;
        out[1] = 0;
        r = h * 0x7F;
        EGSMath_VectorModulus((int32_t)out, (int32_t)&mod);
        if (r >= mod) {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        }
        if (mod > 0x7EFFF) {
            GTEMath_VectorNormal((int32_t)out, (int32_t)out);
            return;
        }
        d = mod - r;
        k = EGSMathFIXMul(mod, 0x7F000 - r);
        out[0] = EGSMathFIXMul(out[0], d);
        out[1] = out[1];
        out[2] = EGSMathFIXMul(out[2], d);
        out[0] = EGSMathFIXDiv(out[0], k);
        out[1] = out[1];
        out[2] = EGSMathFIXDiv(out[2], k);
        return;
    }
    out[1] = 0;
    if (in[0] != 0 && in[2] != 0) {
        s = 1; if (in[0] <= 0) s = in[0] >> 31;
        out[0] = s * 0xB50;
        t = 1; if (in[2] <= 0) t = in[2] >> 31;
        out[2] = t * 0xB50;
    } else {
        x = in[0]; if (x > 0) x = 1; else x >>= 31;
        out[0] = x << 12;
        x = in[2]; if (x > 0) x = 1; else x >>= 31;
        out[2] = x << 12;
    }
}

/* ssObjectiveAdd: Script command: adds an objective through LevelObjectiveAdd, or clears its bit from the three objective masks. */
void ssObjectiveAdd(int32_t id, int32_t add) {
    extern int32_t *gObjectives;
    /* Register hint: retail keeps a v0 copy of id for the shift below. */
    register int32_t n __asm__("$2") = id;
    int32_t mask;

    if (add != 0) {
        LevelObjectiveAdd((int16_t)id, -1);
        return;
    }
    if (gObjectives != 0) {
        mask = ~(1 << n);
        gObjectives[3] &= mask;
        gObjectives[4] &= mask;
        gObjectives[5] &= mask;
    }
}

/* EGSDisplayHAnimate: Advances a hierarchical animation stream: handles loop and end markers, fires the sequence callback, decodes the next frame and stops the animation when it ends. */
void EGSDisplayHAnimate(uint8_t *display, uint8_t *sq) {
    uint8_t *cur;
    uint8_t *def;
    uint8_t *base;
    int32_t tag;
    int32_t flags;
    int32_t (*cb)(uint8_t *, int32_t, int32_t);
    uint8_t *owner;
    /* Register hint: retail keeps the sequence pointer in s2 and the cursor in s1. */
    register uint8_t *seq __asm__("$18") = sq;

    owner = display;
    cur = *(uint8_t **)(seq + 0x10);
    def = *(uint8_t **)(*(uint8_t **)(display + 0x10) + 0x20);
    if ((cur[0] & 0xF0) != 0xF0) {
        return;
    }
    tag = cur[1];
    *(int32_t *)(seq + 0x14) = tag;
    if (tag == 0xFC && (*(int32_t *)(seq + 8) & 0x10000000)) {
        *(uint8_t **)(seq + 0x10) = *(uint8_t **)(seq + 0xC);
        cur = *(uint8_t **)(seq + 0x10);
        tag = cur[1];
        *(int32_t *)(seq + 0x14) = tag;
    }
    flags = *(int32_t *)(seq + 0x20);
    if ((flags & 0x04000000) && (flags & 0xFF) == tag) {
        cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
        if (cb != 0) {
            base = *(uint8_t **)(seq + 0xC);
            cb(display, tag | 0x04000000, *(int32_t *)(seq + 0x24));
            if (*(uint8_t **)(seq + 0xC) != base) {
                return;
            }
        }
    }
    cur += 2;
    cur = (uint8_t *)iEGSDisplayAnimateFromStream(cur + 2, (tag << 16) | *(int32_t *)(def + 4), owner, cur[1] | (cur[0] << 8));
    *(uint8_t **)(seq + 0x10) = cur;
    if (cur[1] != 0xFC) {
        return;
    }
    if ((*(int32_t *)(seq + 8) & 0x10000000) && --*(int32_t *)(seq + 0x2C) != 0) {
        if (*(int32_t *)(seq + 0x20) & 0x10000000) {
            cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
            if (cb != 0) {
                cb(display, 0x10000000, *(int32_t *)(seq + 0x24));
            }
        }
    } else {
        EGSDisplayHAStop(display, *(int16_t *)(seq + 4));
    }
}

/* EGSDisplayHMDInActiveSector: Returns whether the HMD sector found for a display is active (non-zero first word); returns 0 when no sector is found. */
int32_t EGSDisplayHMDInActiveSector(const uint8_t *display, const uint8_t *hmd) {
    int32_t *sector;
    /* Register hint: retail keeps the result in v0 and copies the sector to v1. */
    register int32_t active __asm__("$2");

    sector = (int32_t *)EGSDisplayGetHMDSector(display, hmd);
    active = 0;
    if (sector != 0) {
        active = *sector != 0;
    }
    return active;
}

/* sf_func_80060798: Steps an object's animate factor; while a slot or timer is busy it reports whether state 11 is active, otherwise it adds or removes the object's 16th display poly (a rectangle 22x18 around its bounds) and sets the poly's grey shade from the factor. */
int32_t sf_func_80060798(uint8_t *obj, uint8_t arg1) {
    int32_t iModifyAnimateFactor(int32_t, int32_t *);
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t shade;

    base = obj + 0xC5C;
    if (*(int32_t *)(obj + 0x50) < 0) {
        for (i = 16; i < 17; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                goto busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            goto busy;
        }
    }
    if ((uint8_t)iModifyAnimateFactor(arg1, (int32_t *)(obj + 0x50)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x50);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x5CC) == 0) {
            for (i = 16; i < 17; i++) {
                int32_t x0, y0, x1, y1;
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 2;
                *(int16_t *)(p + 4) = 0;
                x0 = *(int32_t *)(obj + 0xC) - 22;
                y0 = *(int32_t *)(obj + 0x10) - 18;
                x1 = *(int32_t *)(obj + 0x14) + 22;
                y1 = *(int32_t *)(obj + 0x18) + 18;
                *(int32_t *)(p + 0x10) = (x0 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x14) = (x1 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x18) = (x0 & 0xFFFF) | (y1 << 16);
                *(int32_t *)(p + 0x1C) = (x1 & 0xFFFF) | (y1 << 16);
                EGSDisplayAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
    } else if (level < 0) {
        for (i = 16; i < 17; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int16_t *)(p + 6) = 4;
            if (*(int32_t *)p != 0) {
                EGSDisplayDeletePoly(*(SfAddress *)(obj + 0x1C), p);
            }
        }
        return 0;
    }
    shade = (level << 8) / 12;
    if (shade >= 256) {
        goto opaque;
    }
    {
        uint8_t c = shade;
        *(int32_t *)(base + 0x5D8) = (c << 16) | (c << 8) | c | 0x28000000;
    }
    *(uint8_t *)(base + 0x5DB) |= 2;
    goto done;
busy:
    return *(int32_t *)(obj + 0x60) == 11;
opaque:
    *(int32_t *)(base + 0x5D8) = 0x28000000;
done:
    return 1;
}

/* sf_func_80040CBC: Level-start player loadout: copies two level values into the player record, picks the Gabe or Lian loadout row (always row 1 in multiplayer), adds up to five weapons with their ammo scaled by the weapon table, then selects the first weapon, sets its CAS type and refreshes the HUD; saves the preserved player state in single player. */
void sf_func_80040CBC(uint8_t *gobj) {
    extern uint8_t *gLevData2;
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void PlayerCASInit(uint8_t *gobj, int32_t type);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponReplace(uint8_t *gobj);
    extern void InterfaceWeaponChange(int32_t weapon);
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t i;
    int32_t idx;
    int32_t weapon;
    int32_t count;
    uint8_t *slot;
    uint8_t *info;

    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[4] = ((uint16_t *)gLevData2)[23];
    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[3] = ((uint16_t *)gLevData2)[24];
    if (gMultiPlayerFlag != 0) {
        gabe = 1;
    } else {
        gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    }
    for (i = 0; (gLevData2 + (idx = i + gabe * 10))[0x15] != 0 && i < 10; i += 2) {
        int32_t w;
        int32_t ammo;
        int32_t total;
        slot = gLevData2 + (i + gabe * 10);
        w = slot[0x15];
        ammo = gWeaponPickupAmmo[w].ammo_00;
        count = slot[0x16];
        if (ammo != 0) {
            if (gWeaponPickupAmmo[w].clips_03 & 7) {
                total = ammo * count;
            } else {
                total = gWeaponPickupAmmo[w].pad_01[1] * count;
            }
        } else {
            total = count;
        }
        WeaponAdd(gobj, w, total);
    }
    { uint8_t *p = gLevData2 + gabe * 10; weapon = p[0x15]; }
    *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC) = weapon;
    info = *(uint8_t **)(gobj + 0x20);
    *(int32_t *)(info + 0xD4) = *(int32_t *)(info + 0xCC);
    PlayerCASInit(gobj, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(gobj, weapon, 1);
    WeaponReplace(gobj);
    InterfaceWeaponChange(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xD8));
    if (gMultiPlayerFlag == 0) {
        SavePlayerPreserve();
    }
}
