#include "sf/recovered.h"

void InterfaceSetSniperDoodads(uint8_t *iface)
{
    struct q { int v[4]; };
    extern void iInterfaceSetScopeDoodads(uint8_t *, int);
    extern void iInterfaceSetBinocularsDoodads(uint8_t *, int, int);
    struct q pos;
    int zoom;
    uint8_t *cam;
    int y;

    pos = *(struct q *)(*(uint8_t **)(*(uint8_t **)(iface + 32) + 224) + 64);
    cam = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 224) + 164);
    y = pos.v[1];
    if (*(int *)(cam + 4) == 0) {
        zoom = *(int *)(cam + 12);
    } else {
        *(struct q *)&zoom = *(struct q *)(cam + 12);
    }
    switch (*(int *)(iface + 96)) {
    case 4:
        iInterfaceSetScopeDoodads(iface, zoom);
        break;
    case 6:
        iInterfaceSetBinocularsDoodads(iface, y, 0xa6f99 / (zoom * zoom));
        break;
    }
}
