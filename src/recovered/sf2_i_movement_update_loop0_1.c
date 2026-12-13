#include "sf/recovered.h"

void iMovementUpdateLoop0_1(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASAfterDisplay(uint8_t *, uint8_t *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASAfterDisplay((uint8_t *)gobj, (uint8_t *)movement);
        gobj = next;
    }
}
