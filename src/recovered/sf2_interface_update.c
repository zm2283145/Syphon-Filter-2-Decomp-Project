#include "sf/recovered.h"

#include "sf/recovered.h"

/* InterfaceUpdate: SYPHON.MAP name (port of SF3 main-a; SF2 has no mode-5 case and interface offsets 4 lower). Per-frame
 * update of both players' interfaces (gInterface[0..1]): target cursor (mode 1), radar, the owner's weapon, countdown,
 * markers; an animating interface (+104) skips the rest, otherwise the scope / sniper doodads are updated by mode and
 * the bars refreshed. */
void InterfaceUpdate(void)
{
    extern uint8_t *gInterface[];
    extern void iPlaceTargetCursor(uint8_t *iface);
    extern void iInterfaceUpdateRadar(uint8_t *iface);
    extern void WeaponUpdate(uint8_t *gobj);
    extern void iInterfaceCountdownUpdate_l(uint8_t *iface) __asm__("iInterfaceCountdownUpdate");
    extern void iInterfaceUpdateMarkers(uint8_t *iface);
    extern void InterfaceAnimate(uint8_t *iface);
    extern void iInterfaceDoScope(uint8_t *iface);
    extern void InterfaceSetSniperDoodads_l(uint8_t *iface) __asm__("InterfaceSetSniperDoodads");
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t i;

    for (i = 0; i < 2; i++) {
        uint8_t *iface = gInterface[i];
        uint8_t *owner;

        if (iface == 0)
            continue;
        owner = **(uint8_t ***)(iface + 32);
        if (*(int32_t *)(iface + 100) == 1)
            iPlaceTargetCursor(iface);
        if (*(int32_t *)(iface + 2316) != 0)
            iInterfaceUpdateRadar(iface);
        if (*(int32_t *)(iface + 32) != 0 && owner != 0)
            WeaponUpdate(owner);
        if (*(int32_t *)(iface + 3156) != 0)
            iInterfaceCountdownUpdate_l(iface);
        if (*(int32_t *)(iface + 736) != 0)
            iInterfaceUpdateMarkers(iface);
        if (*(int32_t *)(iface + 104) != 0) {
            InterfaceAnimate(iface);
            continue;
        }
        switch (*(int32_t *)(iface + 100)) {
        case 0:
        case 13:
            break;
        case 4:
            iInterfaceDoScope(iface);
            InterfaceSetSniperDoodads_l(iface);
            break;
        case 5:
            break;
        case 6:
            InterfaceSetSniperDoodads_l(iface);
            break;
        }
        if (*(int32_t *)(iface + 32) != 0)
            iInterfaceUpdateBars(iface);
    }
}

