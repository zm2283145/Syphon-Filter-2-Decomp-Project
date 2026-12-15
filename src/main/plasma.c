#include "sf/recovered.h"

/* PlasmaInitPalette: name from the SF2 prototype SYPHON.MAP (ported from SF3 main-b; callees DrawSync/LoadImage from the same MAP refs). Builds a 256-entry 15-bit CLUT by interpolating between colour keys {pos,r,g,b} and uploads it; mPlasmaPaletteRect (SF2 gp 0x8011F364, an 8-byte RECT) is an authored name. */
void PlasmaInitPalette(int32_t count, void *keys_)
{
    typedef struct SfPlKey { uint8_t pos, r, g, b; } SfPlKey;
    typedef struct SfPlRect { int16_t x, y, w, h; } SfPlRect;
    extern SfPlRect mPlasmaPaletteRect;
    extern void LoadImage(SfPlRect *rect, uint16_t *data);
    SfPlKey *keys = (SfPlKey *)keys_;
    uint16_t pal[256];
    SfPlRect rect;
    int32_t i;

    count--;
    for (i = 0; i < 256; i++) {
        int32_t r, g, b, span, w;
        uint32_t c;
        while (count > 0 && !(i < keys[1].pos)) {
            count--;
            keys++;
        }
        if (i < keys[0].pos) {
            span = keys[0].pos;
            r = keys[0].r * i;
            g = keys[0].g * i;
            b = keys[0].b * i;
        } else if (count > 0) {
            w = keys[1].pos - i;
            r = keys[0].r * w;
            g = keys[0].g * w;
            b = keys[0].b * w;
            w = i - keys[0].pos;
            r += keys[1].r * w;
            g += keys[1].g * w;
            b += keys[1].b * w;
            span = keys[1].pos - keys[0].pos;
        } else {
            w = 256 - i;
            r = keys[0].r * w;
            g = keys[0].g * w;
            b = keys[0].b * w;
            span = 256 - keys[0].pos;
        }
        r /= span;
        g /= span;
        b /= span;
        c = r | (g << 5) | (b << 10);
        if (c) {
            c |= 0x8000;
        }
        pal[i] = c;
    }
    DrawSync(0);
    rect = mPlasmaPaletteRect;
    LoadImage(&rect, pal);
}

void MainFunction_800C2350(const uint8_t *texture, uint8_t *packets, int32_t count,
                           int32_t blendMode)
{
    struct Image {
        int32_t reserved[3];
        int32_t mode;
        int16_t x, y;
        uint16_t width, height;
        int32_t reserved18;
        uint16_t clutX, clutY;
    };
    struct {
        struct Image image;
        uint8_t unused[24];
    } scratch;
    extern void EGSDisplayBuildPoly4FT(uint8_t *, int32_t, int32_t, int32_t, int32_t,
                                      uint32_t, struct Image *, int32_t);
    register int32_t mode __asm__("$21") = blendMode;
    register int32_t remaining __asm__("$20");
    register uint32_t flags __asm__("$4");
    register uint32_t rawWidth __asm__("$2");
    register uint32_t width __asm__("$6");
    register uint32_t height __asm__("$7");
    register uint32_t mask __asm__("$3");
    register uint8_t *packet __asm__("$17");
    int32_t i;
    __asm__ ("" : "=r"(mode) : "0"(mode));
    ((volatile struct Image *)&scratch.image)->mode = 9;
    ((volatile struct Image *)&scratch.image)->x = 0x300;
    ((volatile struct Image *)&scratch.image)->y = 0x1a0;
    ((volatile struct Image *)&scratch.image)->clutY = 0x1ff;
    __asm__ ("" : "=r"(texture) : "0"(texture), "m"(scratch.image.clutY));
    rawWidth = ((const volatile uint8_t *)texture)[2];
    __asm__ ("" : "=r"(rawWidth) : "0"(rawWidth));
    height = ((const volatile uint8_t *)texture)[3];
    flags = *(const volatile uint32_t *)texture;
    remaining = count;
    __asm__ ("" : "=r"(remaining), "=r"(rawWidth), "=r"(height), "=r"(flags)
                : "0"(remaining), "1"(rawWidth), "2"(height), "3"(flags) : "memory");
    ((volatile struct Image *)&scratch.image)->clutX = 0;
    __asm__ ("" : "=r"(rawWidth) : "0"(rawWidth), "m"(scratch.image.clutX));
    width = rawWidth >> 1;
    __asm__ ("" : "=r"(width) : "0"(width));
    mask = flags & 0xa00;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    scratch.image.width = width;
    scratch.image.height = height;
    if (mask == 0x800) {
        register uint32_t clipped __asm__("$2");
        register int32_t x __asm__("$2") = 0x301;
        __asm__ ("" : "=r"(x) : "0"(x));
        ((volatile struct Image *)&scratch.image)->x = x;
        clipped = width - 2;
        __asm__ ("" : "=r"(clipped) : "0"(clipped));
        scratch.image.width = clipped;
    }
    mask = flags & 0x1400;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    if (mask == 0x1000) {
        register uint32_t clipped __asm__("$2");
        register int32_t y __asm__("$2") = 0x1a1;
        __asm__ ("" : "=r"(y) : "0"(y));
        ((volatile struct Image *)&scratch.image)->y = y;
        clipped = height - 2;
        __asm__ ("" : "=r"(clipped) : "0"(clipped));
        scratch.image.height = clipped;
    }
    i = 0;
    if (remaining > 0) {
        register uint32_t rgb __asm__("$19") = 0x808080;
        register struct Image *image __asm__("$18") = &scratch.image;
        __asm__ ("" : "=r"(rgb), "=r"(image) : "0"(rgb), "1"(image));
        packet = packets;
        do {
            register uint8_t *output __asm__("$4") = packet;
            register int32_t zero __asm__("$5") = 0;
            __asm__ ("" : "=r"(output), "=r"(zero) : "0"(output), "1"(zero));
            EGSDisplayBuildPoly4FT(output, zero, 0, 0, 0, rgb, image, mode);
            packet += 0x30;
        } while (++i < remaining);
    }
}

/* PlasmaInit: SYPHON.MAP name; ported from SF3 main-b (plasma header as bit-fields type:8 flag:1 mode:7 width:8 height:8). gcc-2.7.2-psx. */
void PlasmaInit(uint8_t *plasma_, int32_t width, int32_t height, int32_t type)
{
    typedef struct SfPlasma {
        uint32_t type : 8;
        uint32_t flag : 1;
        uint32_t mode : 7;
        uint32_t width : 8;
        uint32_t height : 8;
        uint8_t b4;
        uint8_t b5;
        uint8_t b6;
        uint8_t b7;
        int32_t speed;
        uint8_t data[1];
    } SfPlasma;

    SfPlasma *plasma = (SfPlasma *)plasma_;
    if (plasma) {
        plasma->type = type;
        plasma->b4 = 0;
        plasma->b6 = 0;
        plasma->b5 = 0;
        plasma->b7 = 0;
        plasma->speed = 0xFD7;
        plasma->flag = 0;
        plasma->mode = 0;
        plasma->width = width;
        plasma->height = height;
        EGSMiscMemset((uint32_t *)plasma->data, 0, (uint32_t)(height * (width << 3)) >> 2);
    }
}

/* Name from the SF2 prototype SYPHON.MAP (same 504-byte size and three rand calls as SF2 0x800BC7BC).
   Plasma header bit-fields as in plasma_init.c. Seeds random hotspots inside the hotspot rectangle. */
void iPlasmaHotspot(SfPlasma *plasma)
{
    extern int rand(void);
    uint8_t *data = plasma->data;
    int32_t i;
    int32_t x, y, r, v;

    if (plasma->flag)
        data = plasma->data + plasma->width * plasma->height;
    for (i = 0; i < (int32_t)plasma->type; i++) {
        if (plasma->range_x_6) {
            do {
                r = rand();
                x = r % plasma->range_x_6;
                if (r & 0x4000)
                    x = -x;
                x += plasma->x_4;
            } while (x < 0 || x >= (int32_t)plasma->width);
        } else {
            x = plasma->x_4;
        }
        if (plasma->range_y_7) {
            do {
                r = rand();
                y = r % plasma->range_y_7;
                if (r & 0x4000)
                    y = -y;
                y += plasma->y_5;
            } while (y < 0 || y >= (int32_t)plasma->height);
        } else {
            y = plasma->y_5;
        }
        v = rand() % 256;
        data[y * plasma->width + x] = v;
    }
}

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
