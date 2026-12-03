#include "sf/recovered.h"

#include "sf/recovered.h"

/* iWeaponGrenadeCB: SYPHON.MAP name. Per-tick grenade timer callback: after 61 ticks the grenade explodes (gas cloud
 * for weapon 23), leaves the movement list, posts the explosion message and, for a player thrower, consumes the round;
 * before that a landed grenade alerts NPCs (forcing detonation for gas or in multiplayer), plays its bounce sound,
 * spawns the fuse particle and re-queues itself. */
void iWeaponGrenadeCB(uint8_t *grenade)
{
    typedef struct { int v[4]; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t npcGrenadeThrowerID[];
    extern void EGSDisplayDeleteAnim(uint8_t *camera, int anim);
    extern void DamageGasCloud(int id, Vec4 *pos, int a, int weapon);
    extern void DamageExplosion(int id, Vec4 *pos, int a);
    extern void MovementRemoveGobj_l(uint8_t *gobj) __asm__("MovementRemoveGobj");
    extern void WeaponSubRound(uint8_t *gobj, int weapon);
    extern void NPCGrenadeLanded(uint8_t *grenade, int npc);
    extern void SysPlaySong(int a, int song, uint8_t *gobj, int d);
    extern void ParticleFuse(Vec4 *pos);
    uint8_t *g;
    Vec4 pos;
    int weapon;
    int id;

    pos = *(Vec4 *)*(uint8_t **)(grenade + 12);
    weapon = *(int *)(grenade + 4);
    g = grenade;
    if (gMultiPlayerFlag) {
        if (grenade == gPlayerInfo[6]) {
            id = *(int16_t *)(gPlayerInfo[0] + 2);
        } else {
            id = *(int16_t *)(sf_gPlayer2Info + 2);
        }
    } else if (grenade == gPlayerInfo[6]) {
        id = *(int16_t *)(gPlayerInfo[0] + 2);
    } else {
        id = npcGrenadeThrowerID[grenade[37]];
    }
    if (g[1]++ > 60) {
        EGSDisplayDeleteAnim(gCameraArray, *(int *)(g + 8));
        pos = *(Vec4 *)*(uint8_t **)(g + 12);
        if (weapon == 23) {
            DamageGasCloud(id, &pos, 1, 23);
        } else {
            DamageExplosion(id, &pos, 1);
        }
        MovementRemoveGobj_l(g);
        g[0] = 1;
        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)id | 0x180000, 0, 0, 0);
        if (id == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2))) {
            WeaponSubRound((uint8_t *)gGobjArray[id], weapon);
        }
    } else {
        if (*(uint32_t *)(*(uint8_t **)(g + 12) + 340) & 0x100000) {
            NPCGrenadeLanded(g, id == *(int16_t *)(gPlayerInfo[0] + 2) ? 0 : !gMultiPlayerFlag ? 1 : id != *(int16_t *)(sf_gPlayer2Info + 2));
            if (weapon == 23 || gMultiPlayerFlag) {
                g[1] = 61;
            }
        }
        if (*(uint32_t *)(*(uint8_t **)(g + 12) + 340) & 0x400) {
            SysPlaySong(1, 12, g, 0);
        }
        ParticleFuse(&pos);
        EGSDisplayQueueInterrupt((SfAddress)iWeaponGrenadeCB, 1, (uint32_t)grenade);
    }
}


