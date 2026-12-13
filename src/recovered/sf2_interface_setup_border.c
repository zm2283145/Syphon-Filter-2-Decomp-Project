#include "sf/recovered.h"

void InterfaceSetupBorder(int32_t count, const uint8_t *points, uint8_t *polys,
                          uint8_t *linePackets, const uint8_t *texture)
{
    extern void MainFunction_800C2350(const uint8_t *, uint8_t *, int32_t, int32_t);
    register int32_t limit __asm__("$23") = count;
    register const uint8_t *base __asm__("$20") = points;
    register uint8_t *quads __asm__("$16") = polys;
    uint8_t *lines = linePackets;
    register int32_t i __asm__("$21");
    register int32_t pointOffset __asm__("$18");
    register int32_t lineOffset __asm__("$22");
    register const uint32_t *packed __asm__("$17");
    register uint8_t *line __asm__("$19");
    register uint8_t *quadArg __asm__("$5");
    register int32_t countArg __asm__("$6");
    register const uint8_t *textureArg __asm__("$4");
    register int32_t blendArg __asm__("$7");
    uint32_t callScratch[2];

    __asm__ ("" : "=r"(limit), "=r"(base), "=r"(quads), "=r"(lines)
                : "0"(limit), "1"(base), "2"(quads), "3"(lines));
    quadArg = quads;
    countArg = limit;
    textureArg = texture;
    __asm__ ("" : "=r"(textureArg) : "0"(textureArg));
    blendArg = 4;
    __asm__ ("" : "=r"(quadArg), "=r"(countArg), "=r"(textureArg), "=r"(blendArg)
                : "0"(quadArg), "1"(countArg), "2"(textureArg), "3"(blendArg));
    i = 0;
    __asm__ ("" : "=r"(i) : "0"(i));
    MainFunction_800C2350(textureArg, quadArg, countArg, blendArg);
    if (limit <= 0)
        return;
    lineOffset = 0x18;
    packed = (const uint32_t *)base;
    pointOffset = 0;
    line = lines;
    __asm__ ("" : "=r"(lineOffset), "=r"(packed), "=r"(pointOffset), "=r"(line), "=m"(callScratch)
                : "0"(lineOffset), "1"(packed), "2"(pointOffset), "3"(line));
    do {
        register const int16_t *p0 __asm__("$5") = (const int16_t *)(base + pointOffset);
        register const int16_t *p3 __asm__("$4");
        register uint32_t dxSquare __asm__("$8");
        register uint32_t dySquare __asm__("$7");
        register uint32_t uxSquare __asm__("$6");
        register const int16_t *p1 __asm__("$5");
        register const int16_t *p2 __asm__("$4");
        register int32_t delta __asm__("$2");
        register int32_t other __asm__("$3");
        register uint32_t uySquare __asm__("$2");
        register uint32_t outerSquare __asm__("$3");
        register int32_t offset __asm__("$2") = pointOffset + 12;
        __asm__ ("" : "=r"(p0), "=r"(offset) : "0"(p0), "1"(offset));
        p3 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p0), "=r"(p3) : "0"(p0), "1"(p3));
        delta = p0[0];
        other = p3[0];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta) : "0"(delta));
        dxSquare = (uint32_t)delta * delta;
        delta = p0[1];
        other = p3[1];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(dxSquare) : "0"(delta), "1"(dxSquare));
        dySquare = (uint32_t)delta * delta;
        offset = pointOffset + 4;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        p1 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p1) : "0"(p1));
        offset = pointOffset + 8;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        p2 = (const int16_t *)(base + offset);
        __asm__ ("" : "=r"(p1), "=r"(p2) : "0"(p1), "1"(p2));
        delta = p1[0];
        other = p2[0];
        __asm__ ("" : "=r"(delta), "=r"(other) : "0"(delta), "1"(other));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(dySquare) : "0"(delta), "1"(dySquare));
        uxSquare = (uint32_t)delta * delta;
        other = p2[1];
        delta = p1[1];
        __asm__ ("" : "=r"(other), "=r"(delta) : "0"(other), "1"(delta));
        delta -= other;
        __asm__ ("" : "=r"(delta), "=r"(uxSquare) : "0"(delta), "1"(uxSquare));
        uySquare = (uint32_t)delta * delta;
        outerSquare = dxSquare + dySquare;
        __asm__ ("" : "=r"(outerSquare), "=r"(uySquare) : "0"(outerSquare), "1"(uySquare));

        if ((int32_t)(uxSquare + uySquare) < (int32_t)outerSquare) {
            uint32_t a = packed[0];
            uint32_t b = packed[1];
            uint32_t c = packed[2];
            uint32_t d = packed[3];
            *(uint32_t *)(quads + 0x10) = a;
            *(uint32_t *)(quads + 0x18) = b;
            *(uint32_t *)(quads + 0x20) = c;
            *(uint32_t *)(quads + 0x28) = d;
        } else {
            uint32_t a = packed[0];
            uint32_t b = packed[1];
            uint32_t c = packed[2];
            uint32_t d = packed[3];
            uint16_t uv0 = *(uint16_t *)(quads + 0x14);
            uint16_t uv1 = *(uint16_t *)(quads + 0x1c);
            uint16_t uv3 = *(uint16_t *)(quads + 0x2c);
            uint16_t uv2 = *(uint16_t *)(quads + 0x24);
            *(uint32_t *)(quads + 0x20) = a;
            *(uint32_t *)(quads + 0x10) = b;
            *(uint32_t *)(quads + 0x28) = c;
            *(uint32_t *)(quads + 0x18) = d;
            *(uint16_t *)(quads + 0x14) = uv1;
            *(uint16_t *)(quads + 0x1c) = uv3;
            *(uint16_t *)(quads + 0x2c) = uv2;
            *(uint16_t *)(quads + 0x24) = uv0;
        }
        {
            register uint8_t *out __asm__("$4") = line;
            register uint32_t zero __asm__("$5") = 0;
            uint32_t x0, x1;
            __asm__ ("" : "=r"(out), "=r"(zero) : "0"(out), "1"(zero));
            pointOffset += 8;
            __asm__ ("" : "=r"(pointOffset) : "0"(pointOffset) : "memory");
            *(uint32_t *)(quads + 12) = 0x2c000000;
            *(uint16_t *)(quads + 4) = 4;
            quads += 0x30;
            x0 = packed[0];
            x1 = packed[2];
            ++i;
            EGSDisplayBuildLineF(out, zero, x0, x1);
        }
        {
            register uint8_t *nextLine __asm__("$4") = lines + lineOffset;
            register uint32_t zero __asm__("$5") = 0;
            uint32_t x0, x1;
            __asm__ ("" : "=r"(nextLine), "=r"(zero) : "0"(nextLine), "1"(zero));
            lineOffset += 0x30;
            x0 = packed[1];
            x1 = packed[3];
            packed += 2;
            EGSDisplayBuildLineF(nextLine, zero, x0, x1);
        }
        *(uint16_t *)(line + 4) = 3;
        *(uint16_t *)(line + 0x1c) = 3;
        line += 0x30;
    } while (i < limit);
}
