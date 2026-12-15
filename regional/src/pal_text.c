#include "sf/recovered.h"

/* Localized PAL text uses a single eight-pixel font with Latin-1 cells.
 * Adapted from the corresponding src/recovered text functions, including
 * the SF3-derived window offsets (4ac8236, MIT). */

void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window)
        window->flags &= ~0x10u;
}

int32_t iTextAddStringCommon(void *w, char *text, int32_t ticks, void *sprites, int16_t *x, int16_t *y)
{
    typedef struct SfTbGlyph {
        void *node;
        uint8_t r,g,b,pad;
        int16_t x,y;
        uint8_t u,v,w,h;
    } SfTbGlyph;
    typedef struct SfTbString {
        SfTbGlyph *chars;
        uint32_t start, end;
        uint16_t length;
        uint16_t xOffset;
        uint8_t r, g, b;
        uint8_t lineCount;
        uint8_t flags;
        uint8_t serial;
        uint16_t speed;
        struct SfTbString *next;
    } SfTbString;
    typedef struct SfTbWindow {
        uint32_t flags;
        uint8_t r, g, b;
        int8_t yAdjust;
        int16_t x, y, w, h;
        void *strings;
    } SfTbWindow;
    extern uint32_t sfTbStringIndex __asm__("mCurStringIndex");
    extern SfTbString sfTbStrings[64] __asm__("mStringCache");
    extern uint8_t sfTbDash[3] __asm__("mDashCoords");
    extern SfTbGlyph *sfTbAllocate(int32_t) __asm__("iTextAllocateSpriteBlock");
    extern void sfTbUpdate(void) __asm__("iMaybeTextUpdate");
    extern uint32_t sfTbLastTick __asm__("mNextUpdate");
    extern uint32_t sfTbTick __asm__("gSystemTick");
    extern uint8_t *sfTbCamera __asm__("gTextCamera");
    extern int32_t sfTbStrlen(char *text) __asm__("Textstrlen");
    extern void sfTbListAdd(void *list, void *data) __asm__("EGSDisplayAddChar");
    extern int32_t sfTbEscape(char *text, SfTbGlyph *glyph) __asm__("iTextGetButton");
    extern uint8_t sfTbGlyph(uint8_t c, SfTbGlyph *glyph, uint8_t mini) __asm__("iTextConvertCharToSprite");
    extern void sfTbDelete(SfTbString *s) __asm__("iTextDeleteString");
    SfTbString *s;
    SfTbGlyph *ch;
    SfTbGlyph *wordStart;
    int32_t len;
    int32_t i;
    int32_t lines;
    int32_t startX;
    int32_t sum;
    int32_t dx;
    int32_t rows;
    int32_t dy;
    uint32_t tick;
    uint32_t end;
    int32_t late;
    int32_t n;
    int32_t ticket;
    int32_t softHyphen;
    uint8_t code;

    wordStart = 0;
    lines = 1;
    sum = 0;
    startX = *x;
    if ((w != 0 && (((SfTbWindow *)w)->w == 0 || ((SfTbWindow *)w)->h == 0)) || (sprites != 0 && ((SfTbGlyph *)sprites)->node != 0)) {
        return -1;
    }
    n = sfTbStringIndex;
    s = &sfTbStrings[n];
    while (s->flags & 1) {
        if (++sfTbStringIndex >= 64) {
            sfTbStringIndex = 0;
        }
        if (n == sfTbStringIndex) {
            return -1;
        }
        s = &sfTbStrings[sfTbStringIndex];
    }
    len = sfTbStrlen(text);
    if (!sprites) {
        sprites = sfTbAllocate(len);
        if (!sprites) goto failed;
    }
    s->chars = sprites;
    if (w != 0) {
        ((SfTbWindow *)w)->flags |= 3;
    }
    late = sfTbLastTick != sfTbTick;
    tick = sfTbTick;
    s->start = tick + late;
    end = tick + ticks;
    s->end = end;
    if (end < tick) {
        s->end = -1;
    }
    ch = s->chars;
    n = 0;
    softHyphen = 0;
    for (; *text != 0; text++) {
        code = *text;
        sum += code;
        switch (code) {
        case '\\':
            softHyphen = 1;
            wordStart = 0;
            break;
        case ' ':
            softHyphen = 0;
            wordStart = 0;
            *x += 4;
            break;
        case '\r':
            break;
        case '\t':
            if (w != 0) {
                *x = ((SfTbWindow *)w)->x + ((*x - ((SfTbWindow *)w)->x) / 25 + 1) * 25;
            } else {
                *x = ((SfTbGlyph *)sprites)->x + ((*x - ((SfTbGlyph *)sprites)->x) / 25 + 1) * 25;
            }
            softHyphen = 0;
            wordStart = 0;
            break;
        case '\n':
            *x = startX;
            *y += 8;
            softHyphen = 0;
            wordStart = 0;
            lines++;
            break;
        default:
            if (w != 0 && ((SfTbWindow *)w)->y + ((SfTbWindow *)w)->h < *y) {
                goto tooTall;
            }
            if (w == 0 || *x < ((SfTbWindow *)w)->x + ((SfTbWindow *)w)->w) {
                if (wordStart == 0) {
                    wordStart = ch;
                }
                ch->x = *x;
                ch->y = *y;
                ch->b = 0;
                ch->g = 0;
                ch->r = 0;
                if (ch->node == 0) {
                    sfTbListAdd(sfTbCamera, ch);
                }
                if (*text == '%') {
                    text++;
                    *x += sfTbEscape(text, ch);
                    if (*text == 'r' || *text == 'l' || *text == 's') {
                        text++;
                    }
                } else {
                    *x += sfTbGlyph(*text, ch, w != 0 && (((SfTbWindow *)w)->flags & 0x10));
                }
                if (*text == '-') {
                    softHyphen = 0;
                    wordStart = 0;
                }
                ch++;
                n++;
            } else {
                if (wordStart != 0) {
                    dx = wordStart->x - startX;
                    if (softHyphen) {
                        ch->x = wordStart->x;
                        {
                            int16_t dashY = wordStart->y;
                            uint8_t width = sfTbDash[2], u = sfTbDash[0], v = sfTbDash[1];
                            ch->y = dashY;
                            ch->w = width;
                            ch->u = u;
                            ch->v = v;
                            ch->h = 8;
                            ch->r = ch->g = ch->b = 0;
                        }
                        n++;
                        if (!ch->node) sfTbListAdd(sfTbCamera, ch);
                    }
                    for (; wordStart != ch; wordStart++) {
                        wordStart->x -= dx;
                        wordStart->y += 8;
                    }
                    if (softHyphen) {
                        ch++;
                        softHyphen = 0;
                    }
                    wordStart = 0;
                    *x -= dx;
                } else {
                    *x = startX;
                }
                *y += 8;
                lines++;
                text--;
            }
            break;
        }
    }
    s->xOffset = s->chars[0].x;
    s->length = n;
    sum &= 0xFF;
    s->lineCount = lines;
    s->serial = sum;
    if (s->length != 0) {
        dy = s->chars[n - 1].y - s->chars[0].y;
        rows = dy / 8;
        if (rows < 15) {
            s->speed = (rows + 1) << 12;
        } else {
            s->speed = 0xFFFF;
        }
    } else {
        s->speed = 0x1000;
    }
    if (w) {
        if (((SfTbWindow *)w)->flags & 0x10) s->flags |= 0x80;
        if ((((SfTbWindow *)w)->flags & 0x20) && s->lineCount > 1) {
            int32_t shift = (s->lineCount - 1) * 8;
            for (i = 0; i < s->length; i++) s->chars[i].y -= shift;
        }
        s->r = ((SfTbWindow *)w)->r;
        s->g = ((SfTbWindow *)w)->g;
        s->b = ((SfTbWindow *)w)->b;
        goto finish;
tooTall:
        s->length = n;
        sfTbDelete(s);
failed:
        return -1;
    } else {
        s->b = s->g = s->r = 128;
    }
finish:
    s->flags |= 1;
    sfTbUpdate();
    ticket = sfTbStringIndex | (sum << 8);
    if (++sfTbStringIndex >= 64) sfTbStringIndex = 0;
    return ticket;
}

void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x, uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$3") = 0;
    register int32_t delta __asm__("$7");
    register int32_t offset __asm__("$3");
    register uint32_t shift __asm__("$2");
    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    shift = window[7];
    __asm__("" : "+r"(shift));
    delta = width * 8 - (int8_t)shift;
    __asm__("" : "+r"(delta) : : "memory");
    offset = delta;
    if (*(const uint32_t *)window & 0x20)
        offset = -delta;
    *y = offset + *(const uint16_t *)(window + 10);
    *x = *(const uint16_t *)(window + 8);
}

int16_t *iTextStringRect(uint8_t *s, int32_t all)
{
    typedef struct SfTextRectBox { int16_t x; int16_t y; int16_t w; int16_t h; } SfTextRectBox;
    typedef struct SfTextRectChar { uint8_t pad_0[8]; int16_t x; int16_t y; uint8_t pad_c[2]; uint8_t w; uint8_t pad_f; } SfTextRectChar;
    typedef struct SfTextRectString {
        SfTextRectChar *chars;
        uint8_t pad_4[8];
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        uint8_t *next;
    } SfTextRectString;
    extern SfTextRectBox SfTextStringRectBox __asm__("D_8011F9B0");
    SfTextRectString *str = (SfTextRectString *)s;
    SfTextRectChar *ch;
    int32_t i;
    int32_t lineHeight;

    if (str == 0) {
        return 0;
    }
    lineHeight = 8;
    ch = str->chars;
    SfTextStringRectBox.x = ch->x;
    SfTextStringRectBox.y = ch->y;
    SfTextStringRectBox.w = ch->w;
    SfTextStringRectBox.h = lineHeight;
    if (all && str->next != 0) {
        iTextStringRect(str->next, 1);
    }
    for (i = 0; i < str->length; i++, ch++) {
        if (SfTextStringRectBox.x > ch->x) {
            SfTextStringRectBox.w += SfTextStringRectBox.x - ch->x;
            SfTextStringRectBox.x = ch->x;
        }
        if (SfTextStringRectBox.y > ch->y) {
            SfTextStringRectBox.h += SfTextStringRectBox.y - ch->y;
            SfTextStringRectBox.y = ch->y;
        }
        if (SfTextStringRectBox.w + SfTextStringRectBox.x < ch->w + ch->x) {
            SfTextStringRectBox.w = ch->x + ch->w - SfTextStringRectBox.x;
        }
        if (SfTextStringRectBox.h + SfTextStringRectBox.y < ch->y + lineHeight) {
            SfTextStringRectBox.h = ch->y + lineHeight - SfTextStringRectBox.y;
        }
    }
    return &SfTextStringRectBox.x;
}

uint32_t sf_func_800A7BD4(SfTextWindowView *win) {
    extern void iTextAnimateStringOn(uint8_t *node);
    extern void iTextAnimateStringColor(uint8_t *node);
    extern void iRunWindowBackground(SfTextWindowView *window);
    SfListNode *prev;
    uint8_t *s;
    uint16_t *p;
    uint8_t *g;
    int32_t i;
    /* register hints: retail keeps the list cursor in s3 and the scroll total in s4 */
    register int32_t scroll __asm__("$20");
    register SfListNode *node __asm__("$19");
    int32_t step;
    int32_t dt;
    int32_t n;
    int32_t h;
    uint32_t result;
    uint32_t count;
    uint32_t dl;
    uint32_t tick;
    auto inline int32_t duration(uint8_t *t, uint32_t c);
    auto inline int32_t duration(uint8_t *t, uint32_t c) { return (int32_t)(c << 12) / *(uint16_t *)(t + 0x16) + 8; }

    result = -1;
    if (win != 0) {
        node = (SfListNode *)win->strings;
    } else {
        node = (SfListNode *)mPersistentText;
    }
    scroll = 0;
    if (node != 0) {
        do {
            s = (uint8_t *)node->value;
            if (s[0x14] & 0x10) {
                if (*(uint32_t *)(s + 8) < 0xFFFFFFFF) {
                    *(uint32_t *)(s + 8) += 1;
                }
                goto next;
            }
            if (win != 0 && scroll != 0) {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    g = *(uint8_t **)s;
                    i = 0;
                    if (i < *(uint16_t *)(s + 0xC)) {
                        p = (uint16_t *)(g + 0xA);
                        do {
                        if (!(win->flags & 0x20)) {
                            *p -= scroll;
                        } else {
                            *p += scroll;
                        }
                            i++;
                            p += 8;
                        } while (i < *(uint16_t *)(s + 0xC));
                    }
                }
                s = (uint8_t *)node->value;
            }
            step = 8;
            dl = *(uint32_t *)(s + 8);
            tick = gSystemTick[0];
            if (tick >= dl) {
                dt = tick - dl;
                h = s[0x13];
                if (step >= 9) {
                    n = step / 9 + 1;
                    if (8 - step / n < dt) {
                        scroll += n * h;
                    }
                } else if (8 - step < dt) {
                    scroll += h;
                }
                if (dt >= 8) {
                    iTextDeleteString((SfTextStringView *)s);
                    prev = node;
                    node = (SfListNode *)node->next;
                    if (win != 0) {
                        win->unknown_07 -= step * h;
                        EGSListRemove(&win->strings, prev);
                        if (win->strings == 0 && win->background == 0) {
                            iTextRemoveWindow(win);
                        }
                    } else {
                        EGSListRemove(&mPersistentText, prev);
                    }
                    continue;
                }
                iTextAnimateStringOff(s);
                result = 0;
            } else {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    count = *(uint16_t *)(s + 0xC);
                    if (*(uint32_t *)(s + 4) + duration(s, count) >= gSystemTick[0]) {
                        iTextAnimateStringOn(s);
                        result = 0;
                    } else if ((*(uint32_t *)(s + 0x10) & 0xFFFFFF) !=
                               (*(uint32_t *)(*(uint8_t **)s + count * 16 - 0xC) & 0xFFFFFF)) {
                        iTextAnimateStringColor(s);
                        result = 0;
                    } else if (*(uint32_t *)(s + 8) < result) {
                        result = *(uint32_t *)(s + 8);
                    }
                }
            }
        next:
            node = (SfListNode *)node->next;
        } while (node != 0);
    }
    if (win != 0) {
        if ((int8_t)(win->unknown_07 += scroll) < 0) {
            win->unknown_07 = 0;
        }
        if (win->strings == 0 && (int8_t)win->unknown_07 != 0) {
            win->unknown_07 = 0;
        }
        if (win->background != 0) {
            if (win->strings != 0 && (win->flags & 2)) {
                iRunWindowBackground(win);
                return result;
            }
            if (*(uint32_t *)win->background != 0) {
                EGSDisplayDeletePoly(gTextCamera, (uint8_t *)win->background);
            }
        }
    }
    return result;
}

uint8_t *iTextGetCharUVCoords(uint8_t c)
{
    extern uint8_t mCapitalLetterCoords[][3];
    extern uint8_t mLowerLetterCoords[][3];
    extern uint8_t mNumberCoords[][3];
    extern uint8_t mColonCoords[4];
    extern uint8_t mSlashCoords[4];
    extern uint8_t mPeriodCoords[4];
    extern uint8_t mQuestionCoords[4];
    extern uint8_t mExclamationCoords[4];
    extern uint8_t mSingleQuoteCoords[4];
    extern uint8_t mQuoteCoords[4];
    extern uint8_t mCommaCoords[4];
    extern uint8_t mDashCoords[4];
    extern uint8_t mLParenCoords[4];
    extern uint8_t mRParenCoords[4];
    extern uint8_t mSemicolonCoords[4];
    extern uint8_t mDegreeCoords[4];
    extern uint8_t mUnderscoreCoords[4];
    extern uint8_t palAccentCoords[][3];
    extern uint8_t palInvertedQuestion[4], palInvertedExclamation[4];
    switch (c) {
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i':
    case 'j': case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
    case 's': case 't': case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
        return mLowerLetterCoords[c - 'a'];
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I':
    case 'J': case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
    case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
        return mCapitalLetterCoords[c - 'A'];
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8':
    case '9':
        return mNumberCoords[c - '0'];
    case ':':
        return mColonCoords;
    case '?':
        return mQuestionCoords;
    case '!':
        return mExclamationCoords;
    case '.':
        return mPeriodCoords;
    case '/':
        return mSlashCoords;
    case ',':
        return mCommaCoords;
    case '\'':
        return mSingleQuoteCoords;
    case '"':
        return mQuoteCoords;
    case '-':
        return mDashCoords;
    case '(':
        return mLParenCoords;
    case ')':
        return mRParenCoords;
    case ';':
        return mSemicolonCoords;
    case 176:
        return mDegreeCoords;
    case '_':
        return mUnderscoreCoords;
    case 223: case 224: case 225: case 226: case 227: case 228: case 229: case 230: case 231: case 232:
    case 233: case 234: case 235: case 236: case 237: case 238: case 239: case 240: case 241: case 242:
    case 243: case 244: case 245: case 246: case 247: case 248: case 249: case 250: case 251: case 252:
        return palAccentCoords[c - 223];
    case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 200: case 201:
    case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210: case 211:
    case 212: case 213: case 214: case 215: case 216: case 217: case 218: case 219: case 220: case 221:
        return palAccentCoords[c - 191];
    case 191:
        return palInvertedQuestion;
    case 161:
        return palInvertedExclamation;
    }
    return 0;
}

uint8_t iTextConvertCharToSprite(int32_t characterCode, void *glyph, int32_t miniMode)
{
    extern uint8_t *iTextGetCharUVCoords(uint8_t c);
    uint8_t *sprite = glyph;
    const uint8_t *coords = iTextGetCharUVCoords(characterCode);
    sprite[15] = 8;
    if (coords) {
        const volatile uint8_t *cell = coords;
        register uint8_t u __asm__("$3") = cell[0];
        register uint8_t v __asm__("$4") = cell[1];
        register uint8_t width __asm__("$2") = cell[2];
        register uint32_t spacing __asm__("$3");

        /* The retail spacing calculation widens the width separately from the byte store. */
        __asm__("" : "=r"(u), "=r"(v), "=r"(width) : "0"(u), "1"(v), "2"(width));
        sprite[12] = u;
        __asm__("" : "=r"(spacing) : "0"((uint32_t)width) : "memory");
        sprite[14] = width;
        sprite[13] = v;
        if ((uint8_t)miniMode)
            return spacing + 1;
        return spacing + 2;
    }
    sprite[14] = 0;
    return 0;
}
