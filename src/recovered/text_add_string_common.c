#include "sf/recovered.h"

/* Adapted from SF1 iTextAddStringCommon (60f93aa, demo_map_matches.c).
 * The low byte of the ticket identifies the slot. The next byte holds
 * the running checksum of the input characters. */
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
            *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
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
                        wordStart->y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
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
                *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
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
        if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
            rows = dy / 6;
        } else {
            rows = dy / 8;
        }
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
