#include "sf/recovered.h"

void EGSDisplaySortScreenOverlay(unsigned char *rgb, int abr, uint8_t *ot)
{
    struct tile { unsigned int tag_addr : 24; unsigned int len : 8; unsigned char r, g, b, code; short x, y, w, h; };
    struct drawmode { int tag; int code[2]; };
    extern uint8_t *GsOUT_PACKET_P;
    extern void SetDrawMode(struct drawmode *, int, int, int, int);
    struct tile t;
    struct drawmode dm;
    uint8_t *packet = GsOUT_PACKET_P;
    t.len = 3;
    t.code = 0x60;
    t.x = -208;
    t.y = -136;
    t.w = 416;
    t.h = 272;
    t.code |= 2;
    t.r = rgb[0];
    t.g = rgb[1];
    t.b = rgb[2];
    EGSMiscMemcpy(packet, &t, 4);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 16;
    SetDrawMode(&dm, 0, 1, GetTPage(2, abr, 0, 0) & 0xffff, 0);
    EGSMiscMemcpy(packet, &dm, 3);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 12;
    GsOUT_PACKET_P = packet;
}
