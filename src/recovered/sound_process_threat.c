#include "sf/recovered.h"

/* SoundProcessThreat: SYPHON.MAP name by position (SF2 order SysUpdateMusicExciteLevel, SoundProcessThreat, iSndExciteShootCB; same callees npcGetActive, EGSGeometry_GetFuzzyDistancePoint2Point, SysUpdateMusicExciteLevel and table mExciteLevelModTable). Computes the music excite level from the active NPCs: the highest threat class picks a base from mExciteLevelModTable[5..9], each of up to five near NPCs (nearest first) adds weight[i] * max(0, ((3200 - distance) >> 5) / div) / div, plus mExciteConstant and the shoot bonus; clamped to 1..100. the gate flag is gMultiPlayerFlag (SF3 guessed the name mExciteFrozen); the threat variable is reused for the base level as in retail register allocation. */

void SoundProcessThreat(uint8_t *gobj)
{

    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern int8_t mExciteLevelModTable[];
    extern int32_t mExciteConstant;
    extern uint8_t mExciteShootFlag;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    int32_t pos[4];
    int32_t npcpos[4];
    int32_t dists[4];
    int32_t dist = -1;
    int32_t count = 0;
    int32_t nearest = 21312;
    int32_t threat_max = 0;
    int32_t idx;
    int32_t threat;
    int32_t level;
    int32_t sum;
    int32_t i;
    uint8_t *npc;
    int32_t *frame;

    if (gMultiPlayerFlag) {
        SysUpdateMusicExciteLevel(mExciteConstant);
    } else {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        pos[1] = frame[6];
        pos[2] = frame[7];
        pos[1] = -pos[1];
        idx = npcGetActive(0, 11);
        while (idx >= 0) {
            uint8_t *g = sGobjArray[idx];

            frame = *(int32_t **)(*(uint8_t **)(g + 8) + 12);
            npcpos[0] = frame[5];
            npcpos[1] = frame[6];
            npcpos[2] = frame[7];
            npcpos[1] = -npcpos[1];
            threat = *(uint32_t *)(*(uint8_t **)(g + 20) + 232) & 0xFFFF3FFF;
            npc = *(uint8_t **)(g + 28);
            if (npc) {
                if ((*(uint32_t *)npc & 1) || (*(uint32_t *)(npc + 4) & 0x402)) {
                    threat = 2744;
                }
            } else if (threat) {
                threat = 2744;
            }
            if (threat_max < threat) {
                threat_max = threat;
            }
            if (threat > 0 && *(int16_t *)(*(uint8_t **)(g + 24) + 8) > 0) {
                EGSGeometry_GetFuzzyDistancePoint2Point(pos, npcpos, &dist);
                if (dist < nearest) {
                    dists[count] = dists[0];
                    nearest = dist;
                    dists[0] = nearest;
                } else {
                    dists[count] = dist;
                }
                if (count < 5) {
                    count++;
                }
            }
            idx = npcGetActive(-1, 11);
        }
        threat = 0;
        if (threat_max == 0) {
            threat = mExciteLevelModTable[5];
        } else if (threat_max == 1) {
            threat = mExciteLevelModTable[6];
        } else if (threat_max >= 1351 && threat_max < 2744) {
            threat = mExciteLevelModTable[7];
        } else if (threat_max >= 2744 && threat_max < 4096) {
            threat = mExciteLevelModTable[8];
        } else if (threat_max == 4096) {
            threat = mExciteLevelModTable[9];
        }
        sum = 0;
        for (i = 0; i < count; i++) {
            int32_t v = ((3200 - dists[i]) >> 5) / mExciteLevelModTable[4];
            int32_t m = -(v > 0);
            sum += mExciteLevelModTable[i] * (v & m) / mExciteLevelModTable[4];
        }
        level = threat + sum + mExciteConstant;
        if (mExciteShootFlag) {
            level += mExciteLevelModTable[10];
        }
        if (level > 100) {
            level = 100;
        } else if (level <= 0) {
            level = 1;
        }
        SysUpdateMusicExciteLevel(level);
    }
}