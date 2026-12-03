#include "sf/recovered.h"

void NPCAbortGenerator(uint8_t *gobj)
{
    extern short generatedID;
    extern unsigned char NPCNumActive;
    extern uint8_t *gameObjectsInfo_l[3] __asm__("gameObjectsInfo");
    extern void GSDeactivateGameObject_l(uint8_t *gobj) __asm__("GSDeactivateGameObject");
    if (generatedID == *(short *)(gobj + 2)) {
        gobj[39] |= 2;
        NPCNumActive--;
        GSDeactivateGameObject_l(gobj);
        *(int *)(gameObjectsInfo_l[0] + generatedID * 76 + 44) = 0;
        {
            uint8_t *brain = *(uint8_t **)(gobj + 24);
            generatedID = -1;
            *(short *)(brain + 8) = -1;
        }
    }
}
