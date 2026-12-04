#include "sf/recovered.h"

#include "sf/recovered.h"

/* NPCActivateImmediate: SYPHON.MAP name. Activates an idle NPC that has a path right away: on success clears its
 * hidden flag, adds its animation to the main camera and counts it in NPCNumActive. */
void NPCActivateImmediate(int index)
{
    extern uint8_t NPCNumActive;
    extern void EGSDisplayAddAnim(uint8_t *camera, int anim);
    extern int NPCActivate(int index);
    uint8_t *gobj = (uint8_t *)gGobjArray[index];

    if (**(int **)(gobj + 8) == 0 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) != -1 && NPCActivate(index)) {
        gobj[39] &= ~2;
        EGSDisplayAddAnim(gCameraArray, *(int *)(gobj + 8));
        NPCNumActive++;
    }
}

