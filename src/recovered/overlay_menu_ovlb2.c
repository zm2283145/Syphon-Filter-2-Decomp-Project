#include "sf/recovered.h"

/* MENU overlay routines (agent ovl-b), round 2. Function and global names
 * are SYPHON.MAP names (gInterface+0x21C is a field of the mapped
 * gInterface object); struct tags/fields are authored. */

void iExecuteWeapon(void)
{
    extern uint8_t gInterface[];
    extern int32_t mCurItem;
    extern int32_t iGetWeaponID(int32_t item);
    extern void iMenuQueryDirect(SfAddress text, int32_t a, int32_t b, void (*callback)(void));
    extern void iSelectWeapon(void);
    extern uint8_t iWeaponChangeAllowed(void);
    extern void iDrawInstructions(int32_t first, int32_t second);
    SfAddress *weapons = (SfAddress *)(*(SfAddress *)(gInterface + 0x21c) + 0x3200);
    int32_t i;
    for (i = 0; i < 34; i++) {
        if (weapons[i] == 0)
            StreamSynchronous();
    }
    iMenuQueryDirect(weapons[iGetWeaponID(mCurItem)], 1, 0, iSelectWeapon);
    if (iWeaponChangeAllowed())
        iDrawInstructions(3, 4);
    else
        iDrawInstructions(4, 10);
}

void iSelectWeapon(void)
{
    extern uint8_t gInterface[];
    extern SfAddress gPlayerInfo;
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t iGetWeaponID(int32_t item);
    extern uint8_t iWeaponChangeAllowed(void);
    extern void iMenuStop(void);
    extern void WeaponSelect(SfAddress player, int32_t weapon, int32_t flags);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, int32_t c);
    struct SF2WeaponSlot44 {
        uint8_t unknown_00[40];
        SfAddress sprite;
    };
    SfAddress player = gPlayerInfo;
    int32_t item = mPrevMenuModes[mPrevMenuDepth].item;
    if (iWeaponChangeAllowed()) {
        struct SF2WeaponSlot44 *slot = &((struct SF2WeaponSlotTable {
            uint8_t unknown_00[0x1cff4];
            struct SF2WeaponSlot44 slots[1];
        } *)*(SfAddress *)(gInterface + 0x21c))->slots[item];
        if (slot->sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)slot);
        iMenuStop();
        WeaponSelect(player, iGetWeaponID(item), 0);
    } else {
        iMenuQuery(71, 0, 0, 0);
    }
}