#include "sf/recovered.h"

#include "sf/recovered.h"

/* NPCPutFireOnNPCShow: SYPHON.MAP name. Sets a gobj on fire: two fire emitters at its 'bone' joints (players and
 * combat-capable NPCs only) with a scream each; a combat-capable NPC is then marked burning and either starts its
 * burn-death action (alive, not the taser target, flag 1 set) or gets a random 20-35 tick burn timer. */
void NPCPutFireOnNPCShow(int id)
{
    typedef struct { int x; int y; int z; } Vec3;
    typedef struct { uint32_t lo : 16; uint32_t b16 : 1; uint32_t b17 : 1; uint32_t mid : 5; uint32_t burning : 1; uint32_t hi : 8; } NpcFlags;
    extern uint8_t bone[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t gTaserGobjID;
    extern int32_t rand(void);
    extern void ParticleNPCFireShow(int16_t id, Vec3 *pos, int size);
    extern void NPCShortScream(int id, int type);
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    uint8_t *m;
    Vec3 pos;
    int i;

    if (id == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2)) ||
        (*(uint32_t *)npc & 0x80)) {
        for (i = 0; i < 2; i++) {
            m = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 24))[bone[i << (id & 1)]];
            pos.x = *(int *)(m + 20);
            pos.y = *(int *)(m + 24);
            pos.z = *(int *)(m + 28);
            pos.y = -pos.y;
            ParticleNPCFireShow(id | (i << 12), &pos, 512);
            NPCShortScream(id, 0);
        }
        if (npc && (*(uint32_t *)npc & 0x80)) {
            *(uint32_t *)npc |= 2;
            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 46) = -1;
            *(*(uint8_t **)(gobj + 8) + 10) |= 1;
            if (id != gTaserGobjID && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (*(uint32_t *)npc & 1)) {
                ((NpcFlags *)npc)->burning = 1;
                ((NpcFlags *)npc)->b17 = 0;
                ((NpcFlags *)npc)->b16 = 0;
                *(int *)(gobj + 4) = 0;
                CASRequestAction_l(id, 80);
            } else {
                *(int *)(gobj + 4) = (rand() & 15) + 20;
            }
        }
    }
}

