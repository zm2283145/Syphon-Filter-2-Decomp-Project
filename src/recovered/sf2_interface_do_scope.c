#include "sf/recovered.h"

void iInterfaceDoScope(uint8_t *input)
{
    typedef struct {
        uint8_t pad000[524];
        uint32_t buttons;
        uint8_t pad210[8];
        int16_t objectIndex;
    } Player;
    typedef struct {
        uint8_t pad000[340];
        int32_t text;
        uint8_t hint;
    } Scope;
    extern uint8_t **objects __asm__("gGobjArray");
    extern uint8_t multiplayer __asm__("gMultiPlayerFlag");
    extern const char *scopeMessages[];
    extern int32_t scopeWindows[];
    extern int32_t sprintf(char *, const char *, ...);
    extern int32_t TextIsStringShowing(int32_t);
    extern int32_t TextReplaceString(int32_t, const char *);
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t iModifyTargetAnimateFactor(uint8_t *, int32_t);
    extern int32_t rsin(int32_t);
    extern int32_t rcos(int32_t);
    register uint8_t *hud __asm__("$16") = input;
    register Scope *scope __asm__("$17");
    register uint32_t buttons __asm__("$18");
    register int32_t direction __asm__("$19");
    register Player *player __asm__("$5");
    register uint8_t *object __asm__("$2");
    int32_t index;
    const char *message;
    char label[16];
    register int32_t factor __asm__("$18");

#define WORD_AT(base, off) (*(uint32_t *)((base) + (off)))
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
/* The next projection starts while the prior corners are being packed. */
#define START_PRODUCT(a, b) \
    __asm__ volatile ("mult %0,%1" : : "r"(a), "r"(b) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
#define STEP_NONE() ((void)0)
#define WRITE_CORNER(base, off, value) (WORD_AT(base, off) = (value))
#define HOLD_CORNER(base, off, value) do { deferredCorner = (value); BIND1(deferredCorner); } while (0)
#define CORNERS(base, off, xCoord, yCoord, beginEarly, beginNext, finalCorner) do { \
        register int32_t px __asm__("$8") = (xCoord);         \
        register int32_t py __asm__("$7") = (yCoord);         \
        register uint32_t left __asm__("$3");                \
        register uint32_t right __asm__("$2");               \
        register uint32_t top __asm__("$5");                 \
        register uint32_t bottom __asm__("$4");              \
        register uint32_t topLeft __asm__("$2");             \
        register uint32_t topRight __asm__("$5");            \
        register uint32_t bottomRight __asm__("$2");         \
        beginEarly();                                        \
        left = (uint16_t)px;                                 \
        BIND1(left);                                         \
        top = (uint32_t)py << 16;                            \
        BIND1(top);                                          \
        topLeft = left | top;                                \
        BIND1(topLeft);                                      \
        beginNext();                                         \
        bottom = -py;                                        \
        BIND1(bottom);                                       \
        bottom <<= 16;                                       \
        left |= bottom;                                      \
        BIND1(left);                                         \
        WORD_AT((base), (off)) = topLeft;                    \
        right = (uint16_t)-px;                               \
        BIND1(right);                                        \
        topRight = right | top;                              \
        bottomRight = right | bottom;                        \
        BIND2(topRight, bottomRight);                       \
        WORD_AT((base), (off) + 24) = left;                   \
        WORD_AT((base), (off) + 48) = topRight;               \
        finalCorner((base), (off) + 72, bottomRight);         \
    } while (0)
/* The final corner is stored on both sides of the signed rounding branch. */
#define BIAS_AND_STORE(product, word)                        \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tsw %2,%1\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=m"(word)           \
                      : "r"(deferredCorner), "0"(product) : "memory")
#define BIAS_AND_COPY(product, source)                       \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tmove %1,%3\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=r"(heightCopy)     \
                      : "0"(product), "r"(source))
#define PROJECT(yLeft, yRight, prepare, arg) do {             \
        register int32_t xProduct __asm__("$6");              \
        register int32_t yProduct __asm__("$2");              \
        FINISH_PRODUCT(xProduct);                             \
        prepare(xProduct, arg);                               \
        START_PRODUCT(yLeft, yRight);                         \
        FINISH_PRODUCT(yProduct);                             \
        x = xProduct >> 12;                                   \
        if (yProduct < 0)                                     \
            yProduct += 4095;                                 \
        y = yProduct >> 12;                                   \
        BIND2(x, y);                                          \
    } while (0)

    __asm__ ("" : "=r"(hud) : "0"(hud));
    message = 0;
    __asm__ ("" : "=r"(message) : "0"(message) : "$17");
    player = *(Player **)(hud + 32);
    index = player->objectIndex;
    buttons = player->buttons;
    object = objects[index];
    __asm__ ("" : "=r"(hud), "=r"(object), "=r"(buttons)
                : "0"(hud), "1"(object), "2"(buttons));
    scope = (Scope *)(hud + 2600);
    if (index >= 0 && (object[38] == 2 || multiplayer)) {
        if (buttons & 1) {
            if (hud[2944] != 1) {
                hud[2944] = 1;
                message = scopeMessages[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[2944] != 5) {
                hud[2944] = 5;
                message = scopeMessages[5];
            }
        } else if (buttons & 0x104) {
            if (hud[2944] != 3) {
                hud[2944] = 3;
                message = scopeMessages[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[2944] != 2) {
                hud[2944] = 2;
                message = scopeMessages[2];
            }
        } else if (hud[2944] != 4) {
            hud[2944] = 4;
            message = scopeMessages[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }

    __asm__ ("" : "=r"(scope) : "0"(scope));
    if (message) {
        sprintf(label, scopeMessages[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(scopeWindows[WORD_AT(hud, 0)], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }

    factor = WORD_AT(hud, 84);
    __asm__ ("" : "=r"(factor), "=r"(direction) : "0"(factor), "1"(direction));
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = WORD_AT(hud, 84);
        __asm__ ("" : "=r"(factor) : "0"(factor));
        if (factor >= 0) {
            register int32_t sine __asm__("$17") = rsin(512);
            register int32_t cosine __asm__("$9") = rcos(512);
            register int32_t angle __asm__("$19");
            register int32_t width __asm__("$4") = 7;
            register int32_t height __asm__("$10");
            register int32_t x __asm__("$8"), y __asm__("$7");
            register int32_t outerX __asm__("$8"), outerY __asm__("$7");
            register int32_t step __asm__("$8");
            register int32_t mode __asm__("$2");
            register int32_t divisor __asm__("$7");
            register int32_t numerator __asm__("$2");
            register uint8_t *corners __asm__("$20");
            register int32_t widthScale __asm__("$2"), heightScale __asm__("$3");
            register int32_t scaleTen __asm__("$7"), outerBase __asm__("$4");
            register int32_t widthCopy __asm__("$3"), heightCopy __asm__("$10");
            register uint32_t deferredCorner __asm__("$2");

            __asm__ ("" : "=r"(sine), "=r"(cosine), "=r"(width)
                        : "0"(sine), "1"(cosine), "2"(width));
            START_PRODUCT(cosine, width);
            angle = 512;
            corners = hud + 3272;
            BIND2(angle, corners);
            {
                register int32_t xProduct __asm__("$2");
                register int32_t yProduct __asm__("$3");
                FINISH_PRODUCT(xProduct);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\taddiu %1,$0,6\n\t"
                                  "addiu %0,%0,4095\n1:\n\t.set\treorder"
                                  : "=r"(xProduct), "=r"(height) : "0"(xProduct));
                START_PRODUCT(sine, height);
                FINISH_PRODUCT(yProduct);
                x = xProduct >> 12;
                if (yProduct < 0)
                    yProduct += 4095;
                y = yProduct >> 12;
                BIND2(x, y);
            }
#define STEP_INNER() START_PRODUCT(sine, width)
            CORNERS(hud, 3288, x, y, STEP_NONE, STEP_INNER, HOLD_CORNER);
#undef STEP_INNER
            PROJECT(cosine, height, BIAS_AND_STORE, WORD_AT(hud, 3360));
            {
                register uint32_t left __asm__("$6") = (uint16_t)x;
                register uint32_t right __asm__("$5") = -x;
                register uint32_t top __asm__("$3"), bottom __asm__("$4");
                register uint32_t topLeft __asm__("$2");
                BIND2(left, right);
                __asm__ ("addiu %0,$0,4" : "=r"(mode));
                step = mode - factor;
                BIND1(step);
                top = (uint32_t)y << 16;
                bottom = -y;
                BIND2(top, bottom);
                __asm__ ("addiu %0,$0,4" : "=r"(divisor));
                topLeft = left | top;
                BIND1(topLeft);
                bottom <<= 16;
                left |= bottom;
                BIND1(left);
                right &= 65535;
                BIND1(right);
                top = right | top;
                right |= bottom;
                BIND2(top, right);
                WORD_AT(hud, 3384) = topLeft;
                WORD_AT(hud, 3408) = left;
                WORD_AT(hud, 3432) = top;
                WORD_AT(hud, 3456) = right;
                if (step < 4) {
                    numerator = (uint32_t)step << 9;
                    BIND1(numerator);
                    angle = numerator / divisor;
                }
            }
            sine = rsin(angle);
            cosine = rcos(angle);
            __asm__ ("" : "=r"(sine), "=r"(cosine) : "0"(sine), "1"(cosine));
            widthScale = factor << 3;
            BIND1(widthScale);
            if (widthScale < 0)
                widthScale += 3;
            scaleTen = 10;
            BIND1(scaleTen);
            START_PRODUCT(factor, scaleTen);
            widthScale >>= 2;
            outerBase = 20;
            BIND1(outerBase);
            FINISH_PRODUCT(heightScale);
            outerX = outerBase - widthScale;
            if (heightScale < 0)
                heightScale += 3;
            START_PRODUCT(cosine, outerX);
            widthScale = heightScale >> 2;
            BIND1(widthScale);
            outerY = outerBase - widthScale;
            __asm__ volatile ("move %0,%1" : "=r"(widthCopy) : "r"(outerX), "r"(outerY));
            PROJECT(sine, outerY, BIAS_AND_COPY, outerY);
#define STEP_OUTER() \
    __asm__ volatile ("mult %1,%2" : "=r"(px) : "r"(sine), "r"(widthCopy), "0"(px) : "memory")
            CORNERS(hud, 3292, x, y, STEP_OUTER, STEP_NONE, HOLD_CORNER);
#undef STEP_OUTER
            PROJECT(cosine, heightCopy, BIAS_AND_STORE, WORD_AT(hud, 3364));
            CORNERS(corners, 116, x, y, STEP_NONE, STEP_NONE, WRITE_CORNER);
        }
    }
#undef CORNERS
#undef PROJECT
#undef BIAS_AND_COPY
#undef BIAS_AND_STORE
#undef HOLD_CORNER
#undef WRITE_CORNER
#undef STEP_NONE
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef BIND2
#undef BIND1
#undef WORD_AT
}
