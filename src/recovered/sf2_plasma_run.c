#include "sf/recovered.h"

void PlasmaRun(SfPlasma *plasma)
{
    typedef struct {
        uint8_t bytes[8];
    } RectBytes;
    extern void iPlasmaHotspot(SfPlasma *);
    extern void LoadImage(const RectBytes *, uint8_t *);
    RectBytes upload, region;
    register SfPlasma *image __asm__("$16") = plasma;
    register int32_t firstRow __asm__("$17");
    register int32_t lastRow __asm__("$18");
    register int32_t firstColumn __asm__("$19");
    register int32_t lastColumn __asm__("$20");
    register uint8_t *destination __asm__("$21");
    register uint8_t *source __asm__("$8");
    register int32_t row __asm__("$9");
    register int32_t column __asm__("$6");
    register uint32_t flags __asm__("$2");
    register uint32_t mode __asm__("$3");

    __asm__ ("" : "=r"(image) : "0"(image));
    flags = *(uint32_t *)image;
    lastColumn = image->width;
    firstColumn = flags >> 9;
    __asm__ ("" : "=r"(firstColumn), "=r"(flags) : "0"(firstColumn), "1"(flags));
    firstColumn = (firstColumn & 127) ^ 1;
    __asm__ ("" : "=r"(firstColumn) : "0"(firstColumn));
    firstColumn &= 1;
    firstRow = flags >> 10;
    __asm__ ("" : "=r"(firstRow), "=r"(flags) : "0"(firstRow), "1"(flags));
    firstRow = (firstRow & 63) ^ 1;
    __asm__ ("" : "=r"(firstRow) : "0"(firstRow));
    flags >>= 9;
    __asm__ ("" : "=r"(flags) : "0"(flags));
    mode = flags & 127;
    firstRow &= 1;
    if (!(flags & 1))
        --lastColumn;
    lastRow = mode >> 1;
    __asm__ ("" : "=r"(lastRow) : "0"(lastRow));
    lastRow = (lastRow ^ 1) & 1;
    __asm__ ("" : "=r"(lastRow) : "0"(lastRow));
    lastRow = image->height - lastRow;
    iPlasmaHotspot(image);
    flags = *(uint32_t *)image;
    mode = (flags & ~256u) | ((((flags >> 8) & 1) ^ 1) << 8);
    *(uint32_t *)image = mode;
    source = image->data;
    if (!(mode & 256)) {
        register int32_t height __asm__("$3") = image->height;
        register int32_t width __asm__("$2") = image->width;
        register int32_t area __asm__("$13");
        register int32_t offset __asm__("$2");
        __asm__ ("" : "=r"(height), "=r"(width) : "0"(height), "1"(width));
        area = height * width;
        __asm__ ("" : "=r"(area) : "0"(area));
        __asm__ ("" : "=r"(image) : "0"(image) : "$8");
        destination = image->data;
        offset = area + 12;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        source = (uint8_t *)image + offset;
    } else {
        register int32_t height __asm__("$3") = image->height;
        register int32_t width __asm__("$2") = image->width;
        register int32_t area __asm__("$13");
        register int32_t offset __asm__("$2");
        __asm__ ("" : "=r"(height), "=r"(width) : "0"(height), "1"(width));
        area = height * width;
        __asm__ ("" : "=r"(area) : "0"(area));
        offset = area + 12;
        __asm__ ("" : "=r"(offset) : "0"(offset));
        destination = (uint8_t *)image + offset;
    }

    for (row = firstRow; row < lastRow; ++row) {
        register int32_t previous __asm__("$3");
        register int32_t next __asm__("$4");
        register int32_t width __asm__("$2");
        register int32_t currentLine __asm__("$11");
        register int32_t previousLine __asm__("$12");
        register int32_t nextLine __asm__("$10");
        register int32_t dimension __asm__("$2");
        register int32_t hasColumns __asm__("$3");
        if (row == 0) {
            next = 1;
            dimension = image->height;
            __asm__ ("" : "=r"(dimension) : "0"(dimension));
            previous = dimension - 1;
        } else if (row == image->height - 1) {
            previous = image->height - 2;
            next = 0;
        } else {
            previous = row - 1;
            next = row + 1;
        }
        width = image->width;
        currentLine = row * width;
        __asm__ ("" : "=r"(currentLine) : "0"(currentLine));
        previousLine = previous * width;
        __asm__ ("" : "=r"(previousLine) : "0"(previousLine));
        nextLine = next * width;
        column = firstColumn;
        hasColumns = column < lastColumn;
        __asm__ ("" : "=r"(nextLine), "=r"(hasColumns) : "0"(nextLine), "1"(hasColumns));
        if (hasColumns) {
            do {
                register int32_t left __asm__("$5");
                register int32_t right __asm__("$7");
                register int32_t value __asm__("$4");
                register int32_t target __asm__("$3");
                register uint32_t pixelMode __asm__("$5");
                register uintptr_t positive __asm__("$2");
                register uintptr_t negative __asm__("$3");
                register int32_t product __asm__("$3");
                register uint8_t *pixel __asm__("$2");
                register uint32_t shiftColumn __asm__("$2");
                if (column == 0) {
                    right = 1;
                    dimension = image->width;
                    __asm__ ("" : "=r"(dimension) : "0"(dimension));
                    left = dimension - 1;
                } else {
                    register int32_t widthCheck __asm__("$3") = image->width;
                    __asm__ ("" : "=r"(widthCheck) : "0"(widthCheck));
                    if (column == widthCheck - 1) {
                        left = widthCheck - 2;
                        right = 0;
                    } else {
                        left = column - 1;
                        right = column + 1;
                    }
                }
#define ADDRESS(reg, offset) ((reg) = (uintptr_t)source + (offset))
#define HOLD_PAIR() __asm__ ("" : "=r"(positive), "=r"(negative) : "0"(positive), "1"(negative))
                ADDRESS(positive, currentLine + column);
                ADDRESS(negative, currentLine + left);
                HOLD_PAIR();
                value = *(uint8_t *)positive;
                ADDRESS(positive, currentLine + right);
                HOLD_PAIR();
                negative = *(uint8_t *)negative;
                positive = *(uint8_t *)positive;
                __asm__ ("" : "=r"(negative), "=r"(positive), "=r"(value)
                            : "0"(negative), "1"(positive), "2"(value));
                value *= 2;
                value += negative;
                value += positive;
                __asm__ ("" : "=r"(value) : "0"(value));
                ADDRESS(negative, previousLine + column);
                ADDRESS(positive, nextLine + column);
                HOLD_PAIR();
                negative = *(uint8_t *)negative;
                positive = *(uint8_t *)positive;
                value += negative;
                value += positive;
                __asm__ ("" : "=r"(value) : "0"(value));
                ADDRESS(positive, previousLine + left);
                value *= 2;
                ADDRESS(negative, previousLine + right);
                HOLD_PAIR();
                positive = *(uint8_t *)positive;
                negative = *(uint8_t *)negative;
                value += positive;
                __asm__ ("" : "=r"(value), "=r"(left) : "0"(value), "1"(left));
                positive = nextLine + left;
                __asm__ ("" : "=r"(positive) : "0"(positive));
                positive = (uintptr_t)source + positive;
                positive = *(uint8_t *)positive;
                HOLD_PAIR();
                value += negative;
                value += positive;
                __asm__ ("" : "=r"(value) : "0"(value));
                ADDRESS(positive, nextLine + right);
                positive = *(uint8_t *)positive;
                negative = *(volatile int32_t *)&image->speed;
                __asm__ ("" : "=r"(positive), "=r"(negative) : "0"(positive), "1"(negative));
                value += positive;
                product = value * (int32_t)negative;
                __asm__ ("" : "=r"(product) : "0"(product));
                value = product >> 16;
                if (product < 0)
                    value = (product + 65535) >> 16;
                if (value >= 256)
                    value = 255;
                flags = *(uint32_t *)image;
                __asm__ ("" : "=r"(flags) : "0"(flags));
                pixelMode = flags >> 9;
                target = pixelMode & 8 ? nextLine : currentLine;
                shiftColumn = pixelMode & 4;
                __asm__ ("" : "=r"(shiftColumn) : "0"(shiftColumn));
                if (shiftColumn)
                    target += right;
                else
                    target += column;
                pixel = destination + target;
                __asm__ ("" : "=r"(pixel) : "0"(pixel));
                *pixel = value;
#undef HOLD_PAIR
#undef ADDRESS
                ++column;
            } while (column < lastColumn);
        }
    }
    ((int16_t *)&region)[0] = 768;
    ((int16_t *)&region)[1] = 416;
    ((int16_t *)&region)[2] = image->width >> 1;
    ((int16_t *)&region)[3] = image->height;
    upload = region;
    DrawSync(0);
    LoadImage(&upload, destination);
}
