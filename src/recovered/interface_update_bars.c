#include "sf/recovered.h"
/* Two adjoining widths share the first box. The two additional boxes
 * are only updated in single-player mode. Empty constraints preserve the
 * retail register allocation and load scheduling without emitting code. */
void iInterfaceUpdateBars(uint8_t *iface)
{
    typedef struct {
        int32_t unknown[3];
        uint32_t color;
        int16_t x0, y0, x1, y1, x2, y2, x3, y3;
    } Bar;
    typedef struct {
        int16_t x, y;
    } Point;
    typedef struct {
        Bar bars[4];
        uint8_t box[3][48];
        int32_t ids[3];
        uint8_t strings[3][96];
    } Group;
    typedef union {
        uint32_t word;
        uint8_t c[4];
    } Color;
    extern int32_t TextAddPersistentString(char *, void *, int16_t, int16_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern void TextRemoveString(int32_t);
    extern void iAnimateBarBox(void *, Point *, uint8_t);
    extern char *D_80138578, *D_8013857C, *D_80138580, *D_80138584;
    extern uint32_t D_8010A494, D_8010A498, D_8010A49C;
#define FIELD(n) (*(int32_t *)(iface + (n)))
#define HIDDEN ((0xf81 >> FIELD(96)) & 1)
#define SET_COLOR(b, v)            \
    (b)->color = (v) | 0x28000000; \
    ((uint8_t *)&(b)->color)[3] |= 2
#define ADD_LABEL(k, t)                                                                  \
    if ((g->ids[k] = TextAddPersistentString(t, g->strings[k], pos.x + (int16_t)(x + 2), \
                                             pos.y + (int16_t)(y - 8))) != -1)           \
        TextSetStringIntensity(g->ids[k], iface[3172], iface[3173], iface[3174])
#define REMOVE_LABEL(k)          \
    TextRemoveString(g->ids[k]); \
    g->ids[k] = -1
#define LIMIT(a, n)          \
    a = maximum(a, (n) - 5); \
    a = minimum(a, (n) + 5)
/* Interpolate the three color channels, leaving the command byte clear. */
#define PULSE(b, v, w)                                        \
    {                                                         \
        uint8_t *p, *q, *r;                                   \
        Color *result;                                        \
        int32_t u, t;                                         \
        colors[0].word = v;                                   \
        colors[1].word = w;                                   \
        u = ((int32_t)rcos(gSystemTick[0] << 8) + 4096) >> 5; \
        t = 256 - u;                                          \
        result = &out;                                        \
        __asm__("" : "=r"(result) : "0"(result));             \
        r = result->c;                                        \
        q = colors[1].c;                                      \
        p = colors[0].c;                                      \
        out.c[3] = 0;                                         \
        do {                                                  \
            int32_t value = u * *p++ + t * *q;                \
            value >>= 8;                                      \
            __asm__("" : "=r"(value) : "0"(value));           \
            {                                                 \
                register uint8_t *h __asm__("$6");            \
                __asm__("" : "=r"(h) : "0"(q));               \
                q = h;                                        \
            }                                                 \
            __asm__("" : "=r"(q) : "0"(q), "r"(value));       \
            *r++ = value;                                     \
            q++;                                              \
        } while ((int32_t)r < (int32_t)(out.c + 3));          \
        (b)->color = out.word | 0x28000000;                   \
    }
    /* Clamp each change to five pixels. The lower bound has three
       register allocations across the four original call sites. */
    auto inline int32_t maximum(int32_t a, int32_t b);
    inline int32_t maximum(int32_t a, int32_t b)
    {
        if (a < b)
            a = b;
        return a;
    }
    auto inline int32_t minimum(int32_t a, int32_t b);
    inline int32_t minimum(int32_t a, int32_t b)
    {
        if (a > b)
            a = b;
        return a;
    }

    auto inline int maxThird(int a, int b);
    inline int maxThird(int a, int b)
    {
        {
            register int v __asm__("$6");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    auto inline int maxFourth(int a, int b);
    inline int maxFourth(int a, int b)
    {
        {
            register int v __asm__("$3");
            __asm__("" : "=r"(v) : "0"(a));
            a = v;
        }
        if (a < b)
            a = b;
        return a;
    }
    register Group *g __asm__("$19") = (Group *)(iface + 112);
    uint8_t *obj = **(uint8_t ***)(iface + 32);
    int32_t x, y;
    Point pos;
    /* The third word preserves the gap before the interpolated color. */
    Color colors[3], out;
    Bar *first = &g->bars[0];
    Bar *second;
    register Bar *b __asm__("$17");
    register char *title __asm__("$5");
    int32_t innerWidth;
    int32_t totalWidth;
    int32_t previousWidth;
    int32_t previousTotal;
    __asm__("" : "=r"(first) : "0"(first));
    second = (Bar *)(iface + 144);
    pos.x = FIELD(12) + 7;
    pos.y = FIELD(16) + 6;
    x = FIELD(4);
    y = FIELD(8);

    if (!HIDDEN && FIELD(40) > 0) {
        int16_t *hp = *(int16_t **)(obj + 24);
        int a = hp[3];
        innerWidth = a / 12;
        {
            int h = hp[4];
            totalWidth = h / 3;
        }
        if (!innerWidth) {
            PULSE(second, 255, 0);
            __asm__("" ::: "memory");
            title = D_80138578;
        } else {
            SET_COLOR(second, D_8010A494);
            title = D_8013857C;
        }
    } else {
        totalWidth = 0;
        innerWidth = 0;
        title = 0;
    }
    {
        int x1 = first->x1, x0 = first->x0, x2 = second->x1;
        __asm__("" ::"r"(x1), "r"(x0), "r"(x2));
        previousWidth = x1 - x0;
        previousTotal = x2 - x0;
    }
    {
        register int32_t tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    __asm__("" ::"r"(innerWidth), "r"(first));

    if (title) {
        int32_t id = g->ids[0];
        if (id != -1) {
            if (previousWidth > 0 && innerWidth == 0)
                g->ids[0] = TextReplaceString(id, title);
            else if (previousWidth == 0 && innerWidth > 0)
                g->ids[0] = TextReplaceString(g->ids[0], title);
        } else {
            __asm__("" : : : "$4");
            ADD_LABEL(0, title);
        }
    } else if (g->ids[0] != -1) {
        REMOVE_LABEL(0);
    }

    iAnimateBarBox(g->box[0], &pos, FIELD(40) > 0 && !HIDDEN);
    {
        register int tmp __asm__("$21");
        __asm__("" : "=r"(tmp) : "0"(previousWidth));
        previousWidth = tmp;
    }
    if (innerWidth != previousWidth) {
        int32_t width;
        width = maximum(innerWidth, previousWidth - 5);
        width = minimum(width, previousWidth + 5);
        first->x1 = second->x0 = first->x0 + width;
        first->x3 = second->x2 = first->x2 + width;
        totalWidth = maximum(totalWidth, width);
    } else {
        {
            register int tmp __asm__("$21");
            __asm__("" : "=r"(tmp) : "0"(previousWidth));
            previousWidth = tmp;
        }
        totalWidth = maximum(totalWidth, innerWidth);
    }
    if (totalWidth != previousTotal) {
        LIMIT(totalWidth, previousTotal);
        second->x1 = first->x0 + totalWidth;
        second->x3 = first->x2 + totalWidth;
    }

    /* The lower two bars have their own show and hide thresholds. */
    if (!gMultiPlayerFlag) {
        int32_t previousFourth, level;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[2];
        if (FIELD(40) > 0) {
            level = -1;
            if ((*(uint8_t **)(obj + 32))[0x548]) {
                int16_t *state = *(int16_t **)(obj + 20);
                if (state[0] >= 0) {
                    int v = minimum(state[31], 100);
                    level = ((int)((unsigned)v >> 31) + v) >> 1;
                }
            }
        } else
            level = -1;
        {
            unsigned int t;
            int x1 = b->x1;
            b->color = D_8010A498 | 0x28000000;
            t = ((uint8_t *)b)[15];
            __asm__("" ::: "memory");
            {
                t |= 2;
                previousWidth = x1 - b->x0;
            }
            ((uint8_t *)b)[15] = t;
        }
        if (g->ids[1] == -1) {
            if (level >= 0) {
                ADD_LABEL(1, D_80138580);
            }
        } else if (level < 0) {
            REMOVE_LABEL(1);
        }
        iAnimateBarBox(g->box[1], &pos, level != -1);
        if (level < 0)
            level = 0;
        if (level != previousWidth) {
            level = maxThird(level, previousWidth - 5);
            level = minimum(level, previousWidth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }

        level = 0;
        pos.x += 0; /* Translate both components of the box origin. */
        pos.y += 15;
        b = &g->bars[3];
        if (FIELD(40) > 0) {
            level = 50 - FIELD(92) * 50 / 4096;
            if (level < 3)
                level = 0;
            else if (level > 50)
                level = 50;
        }
        if (level >= 49) {
            PULSE(b, 0, 255);
        } else {
            SET_COLOR(b, D_8010A49C);
        }
        previousFourth = b->x1 - b->x0;
        if (g->ids[2] == -1) {
            if (level > 0) {
                ADD_LABEL(2, D_80138584);
            }
        } else if (!level) {
            REMOVE_LABEL(2);
        }
        iAnimateBarBox(g->box[2], &pos, level);
        if (level != previousFourth) {
            level = maxFourth(level, previousFourth - 5);
            level = minimum(level, previousFourth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }
        FIELD(92) = 4096;
    }
#undef FIELD
#undef HIDDEN
#undef SET_COLOR
#undef ADD_LABEL
#undef REMOVE_LABEL
#undef LIMIT
#undef PULSE
}
