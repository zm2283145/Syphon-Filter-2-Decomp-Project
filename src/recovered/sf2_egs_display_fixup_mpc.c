#include "sf/recovered.h"

void EGSDisplayFixupMPC(uint8_t *model, uint32_t page, uint32_t palette)
{
    typedef struct {
        uint16_t uv0, clut, uv1, tpage;
        uint32_t trailing[2];
    } ModelPacket;
    register ModelPacket *packet __asm__("$12") = (ModelPacket *)(model + 36);
    register int32_t initialCount __asm__("$13");
    int32_t count;
    register uint32_t clutBits __asm__("$6");
    register uint32_t clut __asm__("$8");
    register uint32_t tpage __asm__("$9");

    initialCount = *(uint32_t *)(model + 8);
    __asm__("" : "=r"(packet), "=r"(initialCount) : "0"(packet), "1"(initialCount));
    clutBits = palette << 6;
    __asm__("" : "=r"(clutBits), "=r"(initialCount) : "0"(clutBits), "1"(initialCount));
    initialCount = (uint32_t)initialCount >> 2;
    __asm__("addi %0,%0,-1" : "=r"(initialCount) : "0"(initialCount));
    count = initialCount;
    goto packetBody;
    do {
        --count;
packetBody:
        clut = packet->clut;
        tpage = packet->tpage;
        __asm__("" : "=r"(clut), "=r"(tpage) : "0"(clut), "1"(tpage));
        clut = (clut & 0x3f) | clutBits;
        __asm__("" : "=r"(clut) : "0"(clut));
        packet->clut = clut;
        packet->tpage = (tpage & 0xffe0) | page;
        packet++;
        __asm__("" : "=r"(packet) : "0"(packet));
    } while (count);
    /* No live counter on exit: GCC may decrement it in the loop branch's delay slot. */
    __asm__("" : : : "$13");
}
