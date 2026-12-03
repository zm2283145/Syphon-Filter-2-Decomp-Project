#include "sf/recovered.h"

int InterfaceIRView(char *iface, int on)
{
    extern void iInterfaceHUDColor(char *, int, int, int);
    uint8_t *camera = *(uint8_t **)*(char **)(*(char **)(iface + 0x20) + 0xe0);
    if (on) {
        EGSDisplayInfraredOn(camera, on);
        iInterfaceHUDColor(iface, 0x285030, 0x40ff40, 0x20d020);
    } else {
        EGSDisplayInfraredOff(camera);
        iInterfaceHUDColor(iface, 0x503028, 0xe77e6b, 0xd0d0d0);
    }
    return 0;
}
