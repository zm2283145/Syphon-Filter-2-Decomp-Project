#include "sf/recovered.h"

void NPCSoundGobj(int sound, int id, int arg, int arg2)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* second gPlayerInfo record (gPlayerInfo + 0x55C); authored name */
    extern void NPCSound(int sound, int arg, int arg2, int id);
    uint8_t *gobj;
    uint8_t *brain;

    if (id >= 0) {
        gobj = gGobjArray_l[id];
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            if (sound != 4) {
                sound = 6;
            }
        } else {
            brain = *(uint8_t **)(gobj + 28);
            if (brain == 0 || !(*(int32_t *)brain & 0x80)) {
                return;
            }
        }
        if (arg == 0) {
            arg = *(int32_t *)(gobj + 12);
        }
        NPCSound(sound, arg, arg2, id);
    }
}
