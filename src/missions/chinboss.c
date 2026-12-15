#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* CHINBOSS.OVL +0x28; installed by ChinbossInit. */
void iChinbossFinishInit(uint8_t *object, int32_t event)
{
    extern uint8_t *gameObjectsInfo;
    if (event == 1) {
        int32_t index = *(int16_t *)(object + 2);
        if (*(int16_t *)(gameObjectsInfo + index * 76 + 74) == event) {
            *(uint32_t *)(uintptr_t)*(SfAddress *)(object + 28) |= 0x2000000;
            *(uint32_t *)(uintptr_t)*(SfAddress *)(object + 28) |= 0x800000;
        }
    }
}

/* CHINBOSS.OVL +0xA4 (map ChinbossInit). */
void ChinbossInit(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    gLevelSpecificFinishGobjInitCallback = iChinbossFinishInit;
}
