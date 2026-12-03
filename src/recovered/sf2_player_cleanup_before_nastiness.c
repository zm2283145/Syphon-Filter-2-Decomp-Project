#include "sf/recovered.h"

int PlayerCleanupBeforeNastiness(char *gobj)
{
    extern void InterfaceWeaponSelect(int, int, int);
    InterfaceWeaponSelect(*(int *)(*(char **)(gobj + 0x20) + 0xd8), 0, 0);
    return 1;
}
