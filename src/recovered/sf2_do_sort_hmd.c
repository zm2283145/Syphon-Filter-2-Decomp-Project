#include "sf/recovered.h"

int DoSortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd)
{
    extern void EGSFrameUpdateHierarchy_l(void *frame) __asm__("EGSFrameUpdateHierarchy");
    extern uint8_t gDLA_npc_gun_flash[];
    extern uint8_t gDLA_none[];
    extern uint8_t *gHMDDLA;
    extern int16_t GsLIGHTWSMATRIX[];
    extern void egsDisplaySetupDamage_l(uint32_t *flags, uint8_t *hmd) __asm__("egsDisplaySetupDamage");
    extern int EGSDisplaySortSmallHMD_l(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) __asm__("EGSDisplaySortSmallHMD");
    extern int EGSDisplaySortHMD_l(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) __asm__("EGSDisplaySortHMD");
    uint8_t small = *flags & 1;
    int32_t dir[4];
    int result;

    if (*(uint32_t *)(hmd + 8) & 0xa0) {
        EGSFrameUpdateHierarchy_l(*(void **)(hmd + 12));
        hmd[8] &= 0x7f;
    }
    if (hmd[8] & 0x14) {
        if (hmd[8] & 4) {
            hmd[8] &= ~4;
        }
        return 0;
    }
    if (hmd[10] & 0x10) {
        int16_t *m = **(int16_t ***)(hmd + 24);
        uint8_t *dla = **(uint8_t ***)(hmd + 28);
        int x = m[2];
        int y;
        int z;
        dir[0] = x;
        y = m[5];
        dir[1] = y;
        z = m[8];
        dir[1] = -y;
        dir[2] = z;
        if (dla == gDLA_npc_gun_flash) {
            dir[0] = -x;
            dir[1] = y;
            dir[2] = -z;
        }
        gHMDDLA = dla;
        GsLIGHTWSMATRIX[0] = dir[0];
        GsLIGHTWSMATRIX[1] = dir[1];
        GsLIGHTWSMATRIX[2] = dir[2];
    }
    egsDisplaySetupDamage_l(flags, hmd);
    if (small) {
        result = EGSDisplaySortSmallHMD_l(flags, ot, pri, hmd);
    } else {
        result = EGSDisplaySortHMD_l(flags, ot, pri, hmd);
    }
    hmd[8] |= 0x40;
    gHMDDLA = gDLA_none;
    return result;
}
