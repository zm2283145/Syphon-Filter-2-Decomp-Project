#include <stdint.h>

/* MENU.OVL +0x63D0: choose the available/unavailable map-menu state for
 * the current game level. This view contains only the four fields read by
 * this routine; the full table record layout is not established here. */
void menu_063D0(void)
{
    typedef struct {
        int32_t unknown0;
        int32_t unknown4;
        int32_t enabled;
        int32_t (*check)(void);
    } MenuMapEntry;
    extern int16_t gSysInfo;
    extern const MenuMapEntry D_80142280[];
    extern int32_t *D_8014AE04;
    extern int32_t D_8014B624;
    extern int32_t D_8014B628;

    const MenuMapEntry *entry = &D_80142280[gSysInfo];
    int32_t available;

    if (entry->enabled) {
        if (entry->check)
            available = entry->check();
        else
            available = 1;
    } else {
        available = 0;
    }
    if (available)
        D_8014AE04 = &D_8014B624;
    else
        D_8014AE04 = &D_8014B628;
}
