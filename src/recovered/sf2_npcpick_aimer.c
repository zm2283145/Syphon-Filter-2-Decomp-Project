#include "sf/recovered.h"

void NPCPickAimer(int id, int distance)
{
    struct winfo { int pad[3]; unsigned int pad2 : 27; unsigned int kind : 3; int pad3[5]; };
    struct oinfo { char pad[36]; unsigned short weapon : 6; char pad2[38]; };
    struct npcflags { char pad[38]; unsigned short count : 5; };
    extern short aimID;
    extern uint8_t **gobjFar[] __asm__("gGobjArray+0");
    extern struct oinfo *infoFar[] __asm__("gameObjectsInfo+0");
    extern struct winfo gWeaponInfo[];
    uint8_t **gobjs = gobjFar[0];
    uint8_t *g = gobjs[id];
    uint8_t *ai = *(uint8_t **)(g + 28);
    int range = 1024;

    if (aimID >= 0) {
        uint8_t *other = gobjs[aimID];
        if ((*(uint32_t *)(ai + 4) & 0x10000000)
            && !(*(uint32_t *)(*(uint8_t **)(other + 28) + 4) & 0x10000000)) {
            aimID = id;
        }
    }
    if (aimID < 0) {
        if (((struct npcflags *)*(uint8_t **)(*(uint8_t **)(g + 28) + 8))->count > 0) {
            aimID = id;
        }
    }
    if (id == aimID) {
        range = 8192;
    }
    if (gWeaponInfo[infoFar[0][*(short *)(g + 2)].weapon].kind == 2) {
        range = 819;
    }
    if (range >= distance) {
        *(uint32_t *)ai |= 0x800;
    } else {
        *(uint32_t *)ai &= ~0x800;
    }
}
