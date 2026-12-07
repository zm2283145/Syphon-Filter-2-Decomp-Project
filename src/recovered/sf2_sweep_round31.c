#include "sf/recovered.h"

/* Bulk sweep round 31: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* DamageGOBJ: Applies damage from one game object to another: honours multiplayer friendly-fire options, picks the attacker's weapon, scales or zeroes the amount for special weapons and super ammo, hands grenade/tear-gas launcher hits to their particle launchers, records the hit in the target's health block, and requests the hit-reaction CAS actions. */
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct { int32_t w0; int32_t w4; } SfDgTune;
    typedef struct { uint8_t pad[12]; uint8_t mode; } SfDgCas;
    typedef struct { int16_t targetId; int16_t pad[37]; int32_t targetPos[4]; int32_t aimPos[4]; } SfDgAim;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        SfDgCas *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune; uint8_t *info;
        uint8_t flags; uint8_t b37; uint8_t kind;
    } SfDgGobj;
    typedef struct { uint32_t flags; int32_t pad[16]; } SfDgOpts;
    typedef struct { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgGobj **sfDgGobjs __asm__("gGobjArray");
    extern uint8_t *sfDgInfos __asm__("gameObjectsInfo");
    extern SfDgGobj *sfDgP1 __asm__("gPlayerInfo");
    extern SfDgGobj *sfDgP2 __asm__("sf_gPlayer2Info");
    extern SfDgGobj *sfDgP1id __asm__("D_8012A574");
    extern SfDgOpts sfDgOpts[] __asm__("gGameOptionFlags");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gSuperAmmo;
    extern SfDgLos mLosOverride;
    extern void sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgTearGas(int32_t from, int32_t *pos) __asm__("ParticleTearGasLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgReact(SfDgGobj *target, SfDgGobj *attacker) __asm__("func_800877EC");
    SfDgGobj *target;
    SfDgGobj *attacker;
    int32_t weapon;
    int32_t *pos;
    int16_t scaled;

    target = sfDgGobjs[to];
    if (gMultiPlayerFlag && ((int32_t)target == sfDgP1id->id || (int32_t)target == sfDgP2->id)) {
        if (!((sfDgOpts[target == sfDgP1 ? 0 : target == sfDgP2 ? 1 : -1].flags >> 8) & 1))
            return;
    }
    if (from != -1) {
        attacker = sfDgGobjs[from];
        weapon = 0;
        if (attacker->kind == 1 || attacker->kind == 2) {
            if (attacker == sfDgP1 || attacker == sfDgP2)
                weapon = *(int32_t *)(attacker->info + 204);
            else
                weapon = *(uint16_t *)(sfDgInfos + attacker->id * 76 + 36) & 0x3f;
        }
    } else {
        attacker = 0;
        weapon = 0;
    }
    if (attacker != 0) {
        if (attacker != sfDgP1 && attacker != sfDgP2) {
            if (attacker->kind == 2 && (attacker->tune->w4 & 1) && (target->kind == 1 || target->kind == 2))
                amount = 32767;
        } else {
            if (!(target->kind == 1 || target->kind == 2)) {
                if (weapon == 17 || weapon == 18) {
                    if (target->kind != 4 && target->kind != 14) {
                        amount = 0;
                        if (sfDgInfos[target->id * 76 + 42] == 97)
                            return;
                    } else {
                        amount = target->health->health;
                    }
                } else if (amount == -2) {
                    amount = 0;
                }
            }
            if (gSuperAmmo && amount != -2) {
                if (target == sfDgP1 || target == sfDgP2)
                    return;
                scaled = amount * 10;
                if (amount < scaled)
                    amount = scaled;
                else
                    amount = 32767;
            }
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->w0 & 0x80)) {
        if (target->health->health < amount) {
            target->health->health = 0;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)target->id | 0xD0000, 0, 0, 0);
        }
        return;
    }
    if (type != 2194 && (weapon == 21 || weapon == 28)) {
        if (to == attacker->aim->targetId) {
            if ((to == sfDgP1->id || (gMultiPlayerFlag && to == sfDgP2->id)) && mLosOverride.active > 0)
                pos = mLosOverride.pos;
            else
                pos = attacker->aim->targetPos;
        } else {
            pos = attacker->aim->aimPos;
        }
        if (weapon == 21)
            sfDgGrenade(from, pos);
        else
            sfDgTearGas(from, pos);
        return;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->flags & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0) {
        if (to != sfDgP1->id && !(gMultiPlayerFlag && to == sfDgP2->id)) {
            if (target->cas->mode == 17)
                sfDgReact(target, attacker);
        }
        sfDgCasRequest(to, 15);
    }
    sfDgCas(to, 15);
}
