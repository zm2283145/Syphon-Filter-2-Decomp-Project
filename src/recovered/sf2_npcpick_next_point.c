#include "sf/recovered.h"

/* NPCPickNextPoint: SYPHON.MAP name (ported from the SF3 main-a match) (528 bytes in both games). Chooses the NPC's next path point
 * after 'cur' (12-byte path points: +6 flags - low nibble type, bits 8-11 kind - and +8 next link): forced links
 * (AI flag 0x08000000) follow the link; plain patrols follow it unless the next point is kind 1 or a kind-7 point
 * after another kind-7; otherwise the point IQ picks, or - for wandering NPCs (0x02000000 without 0x10000000) - a
 * random point, after a type-8 point turning low-threat NPCs (threat below bossSafeThreshold - 409) loose
 * (AI flag 0x20000, movement bits cleared). Records the new point (previous one at state +60) and returns 1 when the
 * point changes. */
int32_t NPCPickNextPoint(uint8_t *npc, uint8_t *path, int32_t cur)
{
    extern int16_t bossSafeThreshold;
    extern int32_t NPCPointIQ(uint8_t *npc, uint8_t *path);
    extern int32_t npcGetThreatFromPC(uint8_t *npc);
    extern int32_t NPCPickRandomPoint(uint8_t *path, int32_t cur, int32_t prev);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int32_t next = -1;
    int32_t n;
    uint32_t kind;

    if (*(uint32_t *)ai & 0x08000000) {
        next = *(int8_t *)(path + cur * 12 + 8);
    } else if (!(*(uint32_t *)(ai + 12) & 0x30) && !(*(uint32_t *)ai & 0x10000000)) {
        n = *(int8_t *)(path + cur * 12 + 8);
        kind = (*(uint16_t *)(path + n * 12 + 6) & 0xF00) >> 8;
        if (n >= 0 && kind != 1 && !(kind == 7 && ((*(uint16_t *)(path + cur * 12 + 6) & 0xF00) >> 8) == kind))
            next = n;
    } else if ((*(uint32_t *)ai & 0x12000000) != 0x02000000) {
        next = NPCPointIQ(npc, path);
    } else if ((*(uint16_t *)(path + cur * 12 + 6) & 0xF) == 8 && npcGetThreatFromPC(npc) < bossSafeThreshold - 409) {
        **(uint32_t **)(npc + 28) |= 0x20000;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 36) &= 0xFFE0FFFF;
        next = NPCPickRandomPoint(path, cur, -1);
    } else {
        next = NPCPickRandomPoint(path, cur, *(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 60));
    }
    if (next < 0)
        return 0;
    if (ai[18] == next)
        return 0;
    *(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 60) = ai[18];
    ai[18] = next;
    ai[20] = 255;
    return 1;
}