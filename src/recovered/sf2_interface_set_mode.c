#include "sf/recovered.h"

/* InterfaceSetMode: SYPHON.MAP name. With iface 0 applies the mode to both interfaces (the second one only gets modes
 * 0, 1, 10 and 11; otherwise mode 0) and returns the first interface's previous mode; otherwise switches the interface
 * to the mode (restarting its transition: +104 = 1, +100 = 13, +700 = -1) and returns the previous mode (+96). */
uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode)
{
    extern uint32_t gInterface[];
    uint32_t old;
    int i;

    if (iface == 0) {
        old = *(uint32_t *)(gInterface[0] + 96);
        for (i = 0; i < 2; i++) {
            if (gInterface[i]) {
                if (i == 0 || mode < 2 || mode - 10 < 2)
                    InterfaceSetMode(gInterface[i], mode);
                else
                    InterfaceSetMode(gInterface[i], 0);
            }
        }
    } else {
        if (mode != *(uint32_t *)(iface + 96)) {
            old = *(uint32_t *)(iface + 96);
            *(int32_t *)(iface + 104) = 1;
            *(int32_t *)(iface + 100) = 13;
            *(uint32_t *)(iface + 96) = mode;
            *(int32_t *)(iface + 700) = -1;
        } else {
            old = mode;
        }
    }
    return old;
}

