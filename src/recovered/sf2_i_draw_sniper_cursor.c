#include "sf/recovered.h"

void iDrawSniperCursor(uint8_t *interface, int32_t *position,
                       int32_t locked, int32_t depthBias)
{
    typedef struct {
        uint32_t next;
        uint16_t depth;
        uint8_t pad[6];
        uint32_t color, first, last;
    } CursorLine;
    extern int32_t cursorRand(void) __asm__("rand");
    register uint8_t *view __asm__("$11") = interface;
    register volatile int32_t *point __asm__("$5") = position;
    register CursorLine *lines __asm__("$9");
    register CursorLine *copy __asm__("$8");
    register int32_t i __asm__("$16");
    register int32_t zoom __asm__("$10");
    const uint32_t hidden = 0x04000400;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define WRITE_H(line, vertex, op, offset) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = ((volatile uint16_t *)point)[2]; \
    __asm__ ("" : "=r"(x_), "=r"(y_) : "0"(x_), "1"(y_)); \
    lines[line].vertex = ((uint16_t)(x_ op (offset))) | (y_ << 16); \
} while (0)
#define WRITE_V(line, vertex, op, offset, rx, ry) do { \
    register uint32_t y_ __asm__(ry) = point[1]; \
    register uint32_t x_ __asm__(rx) = ((volatile uint16_t *)point)[0]; \
    __asm__ ("" : "=r"(y_), "=r"(x_) : "0"(y_), "1"(x_)); \
    lines[line].vertex = x_ | ((y_ op (offset)) << 16); \
} while (0)
#define WRITE_CORNER(line, vertex, xop, h, yop, v) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = point[1]; \
    BIND(x_); BIND(y_); \
    lines[line].vertex = (uint16_t)(x_ xop (h)) | ((y_ yop (v)) << 16); \
} while (0)
    BIND(view);
    lines = (CursorLine *)(view + 0xcc8);
    BIND(lines);
    i = 29;
    BIND(i);
    copy = (CursorLine *)(view + 0xf80);
    BIND(copy);
    do {
        register uint32_t first __asm__("$3");
        register uint32_t last __asm__("$4");
        register uint32_t depth __asm__("$2");
        --i;
        first = copy[-6].first;
        depth = copy[-6].depth;
        last = copy[-6].last;
        __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                   : "0"(first), "1"(depth), "2"(last));
        depth += 4;
        BIND(depth);
        copy->first = first;
        copy->last = last;
        copy->depth = depth;
        --copy;
    } while (i >= 18);

    i = 17;
    if (locked) {
        register CursorLine *p __asm__("$6") = lines + 17;
        BIND(p);
        do {
            register uint32_t first __asm__("$3");
            register uint32_t last __asm__("$4");
            register uint32_t depth __asm__("$2");
            --i;
            first = p[-8].first;
            depth = p[-8].depth;
            last = p[-8].last;
            __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                       : "0"(first), "1"(depth), "2"(last));
            depth += 4;
            BIND(depth);
            p->first = first;
            p->last = last;
            p->depth = depth;
            --p;
        } while (i >= 12);
    } else {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4") = hidden;
        BIND(blank);
        p = lines + 17;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            --i;
            --p;
        } while (i >= 12);
    }

    {
        register int32_t height __asm__("$4") = point[2];
        BIND(height);
        if (height <= 0)
            goto hidePrimary;
        zoom = *(int32_t *)(view + 84);
        if (zoom >= 0) {
            uint8_t *state = *(uint8_t **)(view + 32);
            uint8_t *camera = **(uint8_t ***)(state + 224);
            register int32_t projection __asm__("$3") = *(uint16_t *)(camera + 4);
            register int32_t dividend __asm__("$2");
            register int32_t size __asm__("$6");
            register int32_t clamped __asm__("$4");
            register int32_t horizontalProduct __asm__("$2");
            register int32_t needsClamp __asm__("$2");
            register int32_t r __asm__("$8");
            register int32_t doubled __asm__("$6");
            register int32_t verticalProduct __asm__("$4");
            register int32_t fullHeight __asm__("$6");
            register int32_t h __asm__("$10");
            register int32_t hSign __asm__("$11");
            register int32_t hQuarter __asm__("$6");
            register int32_t finalX __asm__("$4");
            register int32_t finalY __asm__("$6");
            register int32_t depth __asm__("$18");
            register CursorLine *colorLine __asm__("$17");
            register uint32_t lineOpcode __asm__("$19");
            BIND(projection);
            dividend = projection * 30;
            BIND(dividend);
            size = dividend / height;
            BIND(size);
            clamped = size;
            BIND(clamped);
            needsClamp = size < 4;
            BIND(needsClamp);
            if (needsClamp)
                clamped = 4;
            horizontalProduct = clamped * zoom;
            BIND(horizontalProduct);
            r = horizontalProduct / 4;
            BIND(r);
            verticalProduct = r * zoom;
            doubled = r * 2;
            if (verticalProduct < 0)
                verticalProduct += 3;
            WRITE_H(0, first, -, doubled);
            WRITE_H(0, last, -, r);
            WRITE_H(1, first, +, r);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = ((volatile uint16_t *)point)[2];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + doubled) | (y << 16);
                BIND(x);
                fullHeight = verticalProduct >> 2;
                clamped = fullHeight + ((uint32_t)verticalProduct >> 31);
                BIND(clamped);
                h = clamped >> 1;
                hSign = clamped >> 31;
                BIND(h);
                BIND(hSign);
                __asm__ ("move %0,%1" : "=r"(finalX) : "r"(r), "r"(hSign));
                lines[1].last = x;
            }
            WRITE_V(2, first, -, fullHeight, "$2", "$3");
            WRITE_V(2, last, -, h, "$2", "$3");
            WRITE_V(3, first, +, h, "$3", "$2");
            WRITE_V(3, last, +, fullHeight, "$3", "$2");
            WRITE_CORNER(4, first, -, r, -, h);
            WRITE_CORNER(4, last, +, r, -, h);
            WRITE_CORNER(5, first, -, r, +, h);
            WRITE_CORNER(5, last, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x - r) | ((y - h) << 16);
                BIND(x);
                y = h - hSign;
                BIND(y);
                hQuarter = (int32_t)y >> 1;
                BIND(hQuarter);
                lines[6].first = x;
            }
            WRITE_CORNER(6, last, -, r, -, hQuarter);
            WRITE_CORNER(7, first, -, r, +, h);
            WRITE_CORNER(7, last, -, r, +, hQuarter);
            WRITE_CORNER(8, first, +, r, -, h);
            WRITE_CORNER(8, last, +, r, -, hQuarter);
            WRITE_CORNER(9, first, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                register int32_t mul __asm__("$2");
                register int32_t high __asm__("$12");
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + finalX) | ((y + hQuarter) << 16);
                BIND(x);
                __asm__ volatile (
                    ".set\tnoreorder\n\t"
                    "bgez %0,1f\n\t"
                    "sw %2,236(%3)\n\t"
                    "addiu %0,%0,7\n"
                    "1:\n\t"
                    ".set\treorder"
                    : "=r"(finalX) : "0"(finalX), "r"(x), "r"(lines) : "memory");
                /* The signed reciprocal uses HI exclusively until the delayed read below. */
                __asm__ volatile ("li %0,0x2aaaaaab\n\tmult %1,%0"
                                  : "=&r"(mul) : "r"(h));
                finalX >>= 3;
                BIND(finalX);
                y = point[1];
                x = ((volatile uint16_t *)point)[0];
                __asm__ volatile ("mfhi %0" : "=r"(high) : "r"(x), "r"(y));
                finalY = high - hSign;
                BIND(finalY);
                lines[10].first = x | ((y - finalY) << 16);
            }
            WRITE_V(10, last, +, finalY, "$3", "$2");
            WRITE_H(11, first, -, finalX);
            WRITE_H(11, last, +, finalX);
            {
                register int32_t sort __asm__("$2") = point[2];
                BIND(sort);
                sort = (sort >> 3) + depthBias;
                BIND(sort);
                depth = sort - 18;
                BIND(depth);
                __asm__ (
                    ".set\tnoreorder\n\t"
                    "bgez %1,1f\n\t"
                    "move %0,%1\n\t"
                    "move %0,$0\n"
                    "1:\n\t"
                    ".set\treorder"
                    : "=r"(sort) : "r"(depth));
                depth = sort;
                BIND(depth);
            }
            __asm__ ("move %0,$0" : "=r"(i) : "r"(depth));
            __asm__ ("lui %0,0x4000" : "=r"(lineOpcode) : "r"(i));
            colorLine = lines;
            BIND(colorLine);
            do {
                uint32_t bright = cursorRand() & 31;
                uint32_t edge = bright + 16;
                uint32_t color = (edge << 16) | ((bright | 0xe0) << 8) | edge | lineOpcode;
                ++i;
                colorLine->color = color;
                colorLine->depth = depth;
                ++colorLine;
            } while (i < 12);
            return;
        }
    }

hidePrimary:
    {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4");
        i = 0;
        BIND(i);
        __asm__ ("li %0,0x04000400" : "=r"(blank) : "r"(i));
        p = lines;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            ++i;
            ++p;
        } while (i < 12);
    }
#undef WRITE_CORNER
#undef WRITE_V
#undef WRITE_H
#undef BIND
}
