#include "sf/recovered.h"

void TextInitialize(uint32_t value)
{
    SfOffset4 defaults = sf2_text_camera_defaults;
    SfTextWindowView *window = mWindowList;
    SfTextStringView *string = mStringCache;
    int32_t i;
    if (value) {
        EGSCameraCreate(0, &defaults, 1, &sf2_text_camera_parameter, 4, 4, 0,
                        &gTextCamera);
        *(uint16_t *)(uintptr_t)(gTextCamera + 6) |= 1;
    }
    mCurSpriteIndex = 0;
    mCurStringIndex = 0;
    mNextUpdate = 0xFFFFFFFFu;
    for (i = 0; i < 8; ++i, ++window) {
        window->width = window->height = window->x = window->y = 0;
        window->strings = 0;
        window->flags = 0;
        window->color[0] = window->color[1] = window->color[2] = 128;
        window->unknown_07 = 0;
        window->background = 0;
    }
    for (i = 0; i < 64; ++i, ++string) {
        string->count = 0;
        string->deadline_08 = 0;
        string->unknown_04 = 0;
        string->glyphs = 0;
        string->next = 0;
        string->flags = 0;
    }
    mPersistentText = 0;
    TextSpriteInitialize(mTextSpriteCache, 175);
}

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */
void TextSpriteInitialize(uint8_t *sprites, uint32_t count)
{
    /* The eight-byte stack reservation is observed in both retail builds. */
    volatile uint8_t frame[8];
    uint8_t *word = sprites;
    int32_t i = (int32_t)count - 1;
    if (count != 0) {
        do {
            sprites[15] = 8;
            sprites[4] = 0;
            sprites[5] = 0;
            sprites[6] = 0;
            sprites += 16;
            *(uint32_t *)word = 0;
            word += 16;
        } while (--i != -1);
    }
}

int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height)
{
    SfTextWindowView *window = mWindowList;
    int32_t index;
    for (index = 0; index < 8; ++index, ++window) {
        if (window->x == x && window->y == y &&
            window->width == width && window->height == height) {
            SfListNode *node;
            window->flags |= 3;
            if (window->strings) {
                node = (SfListNode *)(uintptr_t)window->strings;
                do {
                    SfTextStringView *string =
                        (SfTextStringView *)(uintptr_t)node->value;
                    if (gSystemTick[0] >= string->deadline_08) {
                        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
                        iTextDeleteString(string);
                        EGSListRemove(&window->strings, node);
                        node = next;
                    } else
                        node = (SfListNode *)(uintptr_t)node->next;
                } while (node);
            }
            window->unknown_07 = 0;
            return index;
        }
    }
    window = mWindowList;
    index = 0;
    /* Retail reads the next slot's flags before checking the index bound. */
    while ((window->flags & 1) && index < 8) {
        ++window;
        ++index;
    }
    if (index >= 8)
        return -1;
    window->color[0] = window->color[1] = window->color[2] = 0x80;
    window->x = (int16_t)x;
    window->y = (int16_t)y;
    window->width = (int16_t)width;
    window->height = (int16_t)height;
    window->background = 0;
    window->unknown_07 = 0;
    window->flags = 3;
    return index;
}

uint32_t iTextRemoveWindow(SfTextWindowView *window)
{
    SfListNode *node;
    if ((SfAddress)(uintptr_t)window >=
        (SfAddress)(uintptr_t)(mWindowList + 8))
        return 0;
    if (window->strings) {
        node = (SfListNode *)(uintptr_t)window->strings;
        do {
            iTextRemoveString((SfTextStringView *)(uintptr_t)node->value);
            node = (SfListNode *)(uintptr_t)node->next;
        } while (node);
    } else
        window->flags &= ~1u;
    return 1;
}

uint32_t TextRemoveWindow(uint32_t index)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    iMaybeTextUpdate();
    if (window)
        return (uint8_t)iTextRemoveWindow(window);
    return 0;
}

uint32_t TextRemoveWindowNow(uint32_t index)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (!window)
        return 0;
    while (window->strings) {
        iTextDeleteString((SfTextStringView *)(uintptr_t)
            ((SfListNode *)(uintptr_t)window->strings)->value);
        EGSListRemove(&window->strings,
                      (SfListNode *)(uintptr_t)window->strings);
    }
    window->flags &= ~1u;
    if (window->background &&
        *(uint32_t *)(uintptr_t)window->background != 0)
        EGSDisplayDeletePoly(gTextCamera,
                             (uint8_t *)(uintptr_t)window->background);
    iMaybeTextUpdate();
    return 1;
}

void TextSetWindowJustification(uint32_t index, int32_t justification)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        switch (justification) {
        case 0:
            window->flags |= 4;
            window->flags &= ~8u;
            break;
        case -1:
            window->flags &= ~4u;
            window->flags &= ~8u;
            break;
        case 1:
            window->flags &= ~4u;
            window->flags |= 8;
            break;
        }
    }
}

void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
    }
}

void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        window->color[0] = (uint8_t)color0;
        window->color[1] = (uint8_t)color1;
        window->color[2] = (uint8_t)color2;
    }
}

uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    uint8_t *previous = 0;
    if (window) {
        previous = (uint8_t *)(uintptr_t)window->background;
        window->background = (SfAddress)(uintptr_t)packet;
        window->flags |= 0x24;
        EGSDisplayBuildPoly4F(packet, 0, 0, 0, 0, 0);
        *(uint16_t *)(packet + 4) = 7;
    }
    return previous;
}

void TextActivateAllWindows(uint32_t activate)
{
    SfTextWindowView *window = mWindowList;
    int32_t i;
    SfListNode *node;
    uint8_t *string;
    typedef struct SfTextCharView { uint32_t word[4]; } SfTextCharView;
    SfTextCharView *character;
    for (i = 0; i < 9; i++, window++) {
        if (i == 8 || (window->flags & 1)) {
            if (i < 8) {
                node = (SfListNode *)(uintptr_t)window->strings;
                if ((uint8_t)activate) {
                    window->flags |= 2;
                } else {
                    window->flags &= ~2;
                }
            } else {
                node = (SfListNode *)(uintptr_t)mPersistentText;
            }
            for (; node; node = (SfListNode *)(uintptr_t)node->next) {
                string = (uint8_t *)(uintptr_t)node->value;
                character = (SfTextCharView *)(*(uint8_t **)string + *(uint16_t *)(string + 12) * 16);
                if ((uint8_t)activate) {
                    string[0x14] &= ~0x10;
                    while (*(SfTextCharView **)string < character--) {
                        if (character->word[0] == 0x80000000) {
                            EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        }
                    }
                } else {
                    string[0x14] |= 0x10;
                    while (*(SfTextCharView **)string < character--) {
                        EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        character->word[0] = 0x80000000;
                    }
                }
            }
        }
    }
    if ((uint8_t)activate) {
        iMaybeTextUpdate();
    }
}

uint32_t Textstrlen(const uint8_t *text)
{
    uint32_t c = *text;
    uint32_t count = 0;
    if (c == 0)
        return 0;
    do {
        if ((uint8_t)c != ' ' && (c - 9u) >= 2u && (uint8_t)c != '\r')
            ++count;
        ++text;
        c = *text;
    } while (c != 0);
    return count;
}

/* iTextAllocateSpriteBlock: SYPHON.MAP name; finds count free 16-byte sprite cache slots, wrapping once; ported from SF3 main-b. gcc-2.7.2-psx. */
uint8_t *iTextAllocateSpriteBlock(int32_t count)
{
    typedef struct SfTextSpriteBlock {
        int32_t used_00;
        int32_t opaque_04[3];
    } SfTextSpriteBlock;

    int32_t cur = mCurSpriteIndex;
    int32_t wrapped = 0;
    int32_t start = cur;
    SfTextSpriteBlock *block;
    int32_t i;

    do {
        if (count + cur >= 175) {
            if (wrapped)
                return 0;
            wrapped = 1;
            cur = 0;
        }
        block = &((SfTextSpriteBlock *)mTextSpriteCache)[cur];
        for (i = count - 1; i >= 0; i--) {
            if (block[i].used_00) {
                int32_t next = cur + i + 1;
                int32_t end = next + count;
                if (cur < start && next >= start)
                    return 0;
                cur = next;
                if (end >= 175 && start < count)
                    return 0;
                block = 0;
                break;
            }
        }
    } while (block == 0);
    mCurSpriteIndex = cur + count;
    return (uint8_t *)block;
}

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

/* Adapted from SF3's MIT-licensed matching C at commit 4ac8236. */
void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x, uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$7") = 0;
    register int32_t scale __asm__("$3");
    int32_t product;
    register int32_t offset __asm__("$3");
    register int32_t result __asm__("$7");
    register uint32_t inset __asm__("$2");

    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    scale = 8;
    if (window && (*(const uint32_t *)window & 0x10)) {
        scale = 6;
    }
    product = width * scale;
    inset = window[7];
    __asm__ volatile ("" : "+r" (inset));
    inset = (int32_t)(inset << 24) >> 24;
    /* Retain the product in LO until the signed inset is ready. */
    __asm__ volatile ("" : "+r" (inset) : "l" (product));
    offset = product - (int32_t)inset;
    __asm__ volatile ("" : "+r" (offset) : : "memory");
    result = offset;
    if (*(const uint32_t *)window & 0x20) {
        result = -offset;
    }
    *y = result + *(const uint16_t *)(window + 0x0a);
    *x = *(const uint16_t *)(window + 8);
}

int32_t TextAddString(uint32_t id, SfAddress text, uint32_t flags, int32_t duration)
{
    extern int32_t iTextAddStringCommon(SfTextWindowView *window, SfAddress text, uint32_t flags, int32_t duration, uint16_t *x, uint16_t *y);
    uint16_t x;
    uint16_t y;
    SfTextWindowView *window = sf2_text_window_for_index(id);
    int32_t ticket;
    uint8_t *string;
    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    ticket = iTextAddStringCommon(window, text, flags, duration, &x, &y);
    if (ticket != -1) {
        string = iGetString(ticket);
        *(SfAddress *)(string + 24) = 0;
        EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
        if (window->flags & 4) {
            string[0x14] |= 8;
            *(int16_t *)(string + 14) += window->width / 2;
            iPlaceString((SfTextStringView *)string);
        } else if (window->flags & 8) {
            string[0x14] |= 0x40;
            *(int16_t *)(string + 14) += window->width;
            iPlaceString((SfTextStringView *)string);
        }
    }
    return ticket;
}

/* TextAddStringMulti: SYPHON.MAP name by position (SF2 order, same size, callees iTextGetWindowOffsets, iTextAddStringCommon, iGetString, iTextRemoveString, EGSListAddToEnd, iPlaceString). Adds 'count' strings to text window 'id' as one chained block (each string's start time follows the previous one's length), rolling back all of them if one fails; returns the first ticket and optionally fills tickets[]. Centred (flag 4) and right-justified (flag 8) windows shift every line by the last line's extent. Field names are authored. */
int32_t TextAddStringMulti(uint32_t id, int32_t count, SfAddress *texts, uint32_t flags, int32_t duration, int32_t *tickets)
{
    typedef struct SfMultiGlyph {
        uint8_t pad_00[8];
        int16_t x;
        uint8_t pad_0a[4];
        uint8_t w;
        uint8_t pad_0f;
    } SfMultiGlyph;

    typedef struct SfMultiString {
        SfMultiGlyph *glyphs;
        uint8_t pad_04[8];
        uint16_t count;
        int16_t x;
        uint8_t pad_10[3];
        uint8_t lines;
        uint8_t flags;
        uint8_t pad_15[3];
        struct SfMultiString *next;
    } SfMultiString;
    extern int32_t iTextAddStringCommon(SfTextWindowView *window, SfAddress text, uint32_t flags, int32_t duration, uint16_t *x, uint16_t *y);
    extern SfMultiString *iGetStringM(int32_t ticket) __asm__("iGetString");
    extern void iTextRemoveStringM(SfMultiString *string) __asm__("iTextRemoveString");
    extern void iPlaceStringM(SfMultiString *string) __asm__("iPlaceString");
    uint16_t x;
    uint16_t y;
    int32_t prev = -1;
    int32_t first = -1;
    SfTextWindowView *window = sf2_text_window_for_index(id);
    int32_t ticket;
    int32_t i;
    int32_t shift;
    SfMultiString *string;
    SfMultiGlyph *last;

    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    for (i = 0; i < count; i++) {
        SfAddress text = texts[i];
        ticket = iTextAddStringCommon(window, text, flags, duration, &x, &y);
        if (ticket == -1) {
            while (i-- > 0) {
                iTextRemoveStringM(iGetStringM(tickets[i]));
            }
            for (i = 0; i < count; i++) {
                tickets[i] = -1;
            }
            return -1;
        }
        string = iGetStringM(ticket);
        if (prev != -1) {
            iGetStringM(prev)->next = string;
            iGetStringM(first)->lines += string->lines - 1;
        } else {
            EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
            first = ticket;
        }
        if (tickets) {
            tickets[i] = ticket;
        }
        duration += string->count * 16;
        prev = ticket;
    }
    if (window->flags & 4) {
        string = iGetStringM(prev);
        last = &string->glyphs[string->count - 1];
        shift = window->x + window->width;
        shift -= last->x + last->w;
        shift /= 2;
        for (string = iGetStringM(first); string; string = string->next) {
            last = &string->glyphs[string->count - 1];
            string->x = (string->x + last->x + last->w) / 2 + shift;
            string->flags |= 8;
            iPlaceStringM(string);
        }
    }
    if (window->flags & 8) {
        SfMultiGlyph *g;

        string = iGetStringM(prev);
        g = &string->glyphs[string->count - 1];
        shift = window->x + window->width;
        shift -= g->x + g->w;
        for (string = iGetStringM(first); string; string = string->next) {
            g = &string->glyphs[string->count - 1];
            string->x = g->x + g->w + shift;
            string->flags |= 0x40;
            iPlaceStringM(string);
        }
    }
    return first;
}

int32_t TextAddPersistentString(SfAddress text, int32_t duration, int16_t x, int16_t y)
{
    extern SfAddress mPersistentText;
    extern int32_t iTextAddStringCommon(uint32_t a, SfAddress text, int32_t flags, int32_t duration, int16_t *x, int16_t *y);
    int16_t px = x;
    int16_t py = y;
    int32_t ticket;
    uint8_t *string;
    if (duration == 0) {
        return -1;
    }
    ticket = iTextAddStringCommon(0, text, -1, duration, &px, &py);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

int32_t TextAddMovableString(SfAddress text, uint32_t flags)
{
    extern SfAddress mPersistentText;
    extern int32_t iTextAddStringCommon(uint32_t a, SfAddress text, uint32_t flags, uint32_t d, int16_t *x, int16_t *y);
    int16_t x;
    int16_t y;
    int32_t ticket;
    uint8_t *string;
    y = 400;
    x = 400;
    ticket = iTextAddStringCommon(0, text, flags, 0, &x, &y);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

void TextRemoveString(uint32_t ticket)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        iTextRemoveString((SfTextStringView *)string);
        iMaybeTextUpdate();
    }
}

/* iTextRemoveString: SYPHON.MAP name by position (between TextRemoveString and TextIsStringShowing; same 180 bytes as
 * the SF2 prototype). For every string in the chain it shifts each glyph's colour bytes down by one glyph (the
 * fade-out step) and clamps the string's deadline to the current tick. */
void iTextRemoveString(SfTextStringView *string)
{
    extern uint32_t gSystemTickWord __asm__("gSystemTick");
    int32_t i;

    for (; string != 0; string = (SfTextStringView *)string->next) {
        for (i = 1; i < string->count; i++) {
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[4] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[4];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[5] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[5];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[6] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[6];
        }
        if (string->deadline_08 > gSystemTickWord) {
            string->deadline_08 = gSystemTickWord;
        }
    }
}

/* TextIsStringShowing: string-cache visibility test; the name comes from existing caller linker symbols. */
int32_t TextIsStringShowing(uint32_t id)
{
    extern uint8_t sc[] __asm__("mStringCache");
    extern uint32_t nu __asm__("mNextUpdate");
    uint8_t *rec;
    int32_t showing;

    if (id != (uint32_t)-1) {
        rec = sc + (id & 0xFF) * 28;
        showing = rec[0x15] == (id >> 8);
        showing = *(uint32_t *)rec ? showing & 1 : 0;
        if (*(uint32_t *)(rec + 8) != (uint32_t)-1) {
            showing &= !(*(uint32_t *)(rec + 8) < nu);
        }
    } else {
        showing = 0;
    }
    return showing;
}

uint32_t TextSetStringSpeed(uint32_t ticket, uint32_t speed)
{
    uint8_t *string = iGetString(ticket);
    uint32_t old = 0;

    if (string) {
        old = *(uint16_t *)(string + 22);
        *(uint16_t *)(string + 22) = speed;
    }
    return old;
}

void TextShowStringNow(uint32_t ticket)
{
    uint8_t *string = iGetString(ticket);
    int32_t i;
    if (string) {
        *(uint32_t *)(string + 4) = 0;
        for (i = 0; i < *(uint16_t *)(string + 12); i++) {
            (*(uint8_t **)string)[i * 16 + 4] = 0xFF;
            (*(uint8_t **)string)[i * 16 + 5] = 0xFF;
            (*(uint8_t **)string)[i * 16 + 6] = 0xFF;
        }
    }
}

void TextStringMakeNoise(uint32_t ticket, uint32_t noise)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        if ((uint8_t)noise) {
            string[0x14] |= 4;
        } else {
            string[0x14] &= ~4;
        }
    }
}

void TextMoveString(uint32_t ticket, int32_t x, int32_t y)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        iMoveString((SfTextStringView *)string, x, y);
    }
}

void TextSetStringJustification(uint32_t ticket, int32_t justification)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        if (justification == 0) {
            string[0x14] = (string[0x14] | 8) & ~0x40;
        } else if (justification == 1) {
            string[0x14] = (string[0x14] | 0x40) & ~8;
        } else {
            string[0x14] &= ~0x48;
        }
        iPlaceString((SfTextStringView *)string);
    }
}

uint32_t TextStringLength(uint32_t ticket, uint32_t all)
{
    uint8_t *string = iGetString(ticket);
    uint32_t length = 0;
    if (all) {
        for (; string != 0; string = *(uint8_t **)(string + 0x18)) {
            length += *(uint16_t *)(string + 12);
        }
    } else if (string != 0) {
        length = *(uint16_t *)(string + 12);
    }
    return length;
}

/* iTextStringRect: measures the screen rectangle covered by a text string (all lines, recursing into the next line, or the first only) into the shared static box and returns its address. Ported from the SF1 decomp (SfTextStringRectOf) with SF2's 16-byte character records (x/y at +8/+10, byte width at +14) and gp-small box */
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
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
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

int32_t TextStringRect(uint32_t ticket, void *rect)
{
    extern int32_t iTextStringRect(uint8_t *string, void *rect);
    uint8_t *string = iGetString(ticket);
    int32_t result;
    if (string) {
        result = iTextStringRect(string, rect);
    } else {
        result = 0;
    }
    return result;
}

int16_t *iTextWindowRect(SfTextWindowView *window)
{
    /* sf_text_window_rect: authored name for the function-static RECT that the MAP lists as "rect.448". */
    extern int16_t sf_text_window_rect[4];
    extern int16_t *iTextStringRect(uint8_t *string, int32_t all);
    SfListNode *node = (SfListNode *)(uintptr_t)window->strings;
    int16_t *rect;
    uint8_t *first = (uint8_t *)(uintptr_t)node->value;
    if (node) {
        rect = iTextStringRect(first, 1);
        sf_text_window_rect[0] = rect[0];
        sf_text_window_rect[1] = rect[1];
        sf_text_window_rect[2] = rect[2];
        sf_text_window_rect[3] = rect[3];
        while ((node = (SfListNode *)(uintptr_t)node->next) != 0) {
            rect = iTextStringRect((uint8_t *)(uintptr_t)node->value, 1);
            if (rect[0] < sf_text_window_rect[0]) {
                sf_text_window_rect[2] += sf_text_window_rect[0] - rect[0];
                sf_text_window_rect[0] = rect[0];
            }
            if (rect[1] < sf_text_window_rect[1]) {
                sf_text_window_rect[3] += sf_text_window_rect[1] - rect[1];
                sf_text_window_rect[1] = rect[1];
            }
            if (rect[0] + rect[2] > sf_text_window_rect[0] + sf_text_window_rect[2]) {
                sf_text_window_rect[2] = rect[0] + rect[2] - sf_text_window_rect[0];
            }
            if (rect[1] + rect[3] > sf_text_window_rect[1] + sf_text_window_rect[3]) {
                sf_text_window_rect[3] = rect[1] + rect[3] - sf_text_window_rect[1];
            }
        }
        sf_text_window_rect[0] -= 3;
        sf_text_window_rect[1] -= 2;
        sf_text_window_rect[2] += 7;
        sf_text_window_rect[3] += 4;
    } else {
        sf_text_window_rect[3] = 0;
        sf_text_window_rect[2] = 0;
        sf_text_window_rect[1] = 0;
        sf_text_window_rect[0] = 0;
    }
    return sf_text_window_rect;
}

uint32_t TextChangeStringDuration(uint32_t ticket, int32_t delta)
{
    uint8_t *string = iGetString(ticket);
    uint32_t end;
    if (string) {
        end = gSystemTick[0] + delta;
        if (end >= *(uint32_t *)(string + 8)) {
            if (end < gSystemTick[0]) {
                *(uint32_t *)(string + 8) = -1;
            } else {
                *(uint32_t *)(string + 8) = end;
            }
            iMaybeTextUpdate();
        }
        return *(uint32_t *)(string + 8);
    }
    return 0;
}

uint32_t TextComputeChecksum(const uint8_t *text)
{
    uint32_t checksum;
    uint8_t character = *text;
    checksum = 0;
    while (character != 0) {
        checksum = character + checksum;
        ++text;
        character = *text;
    }
    return (uint8_t)checksum;
}

SfAddress StringSetUseMsg(int32_t id, int32_t info_index, int32_t type)
{
    typedef struct { uint8_t pad[0x2A]; uint8_t kind; uint8_t pad2[5]; int32_t link; uint8_t pad3[0x18]; } SfInfo;
    extern SfAddress gUseMsgs[];
    extern uint8_t *gameObjectsInfo_far[];
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gStringTable[];
    extern uint8_t gWeaponInfo[];
    SfAddress msg = gUseMsgs[type * 4];
    uint8_t *target;
    int32_t link;
    int32_t n;
    if (type == 35) {
        link = ((SfInfo *)gameObjectsInfo_far[0])[info_index].link;
        if (link != -1) {
            if (((SfInfo *)gameObjectsInfo_far[0])[info_index].kind == 0x55)
                msg = gUseMsgs[33 * 4];
            else {
                target = (uint8_t *)gGobjArray_far[0][link];
                if (target != 0 && target[0x26] == 0xC)
                    msg = gStringTable[14];
            }
        }
    } else if (type == 16) {
        if ((n = gWeaponInfo[0x325]) >= 2)
            msg = gUseMsgs[17 * 4];
    } else if (type == 18) {
        if ((n = gWeaponInfo[0x349]) >= 2)
            msg = gUseMsgs[19 * 4];
    }
    return msg;
}

void StringTakeObjectMsg(uint32_t unused, SfAddress *out, int32_t count, int32_t type, int32_t index)
{
    extern SfAddress gUseMsgs[][4];
    if ((type != 0x10 && type != 0x12) || count == 1) {
        *out = gUseMsgs[type][index];
    } else if (type == 0x10) {
        *out = gUseMsgs[17][index];
    } else {
        *out = gUseMsgs[19][index];
    }
}

void StringObjectiveMsg(SfAddress *out, uint32_t unused, uint32_t objective, uint32_t complete)
{
    extern SfAddress gStringTable[];
    if ((uint8_t)objective) {
        if ((uint8_t)complete) {
            *out = gStringTable[5];
        } else {
            *out = gStringTable[6];
        }
    } else {
        *out = gStringTable[7];
    }
}

void StringMissionFailedMsg(void)
{
    extern SfAddress gStringTable[];
    extern void LevelMissionStatusMsg(SfAddress string);
    LevelMissionStatusMsg(gStringTable[8]);
}

/* StringInteractObjectsRemaining: SYPHON.MAP name; "objects remaining" sub-objective message (two message slots in
   mStringSubObjectiveInfo). gcc-2.7.2-psx. */
void StringInteractObjectsRemaining(char *buffer, char *plural, char *singular, int32_t count)
{
    typedef struct SfSubObjectiveString {
        int32_t string_00;
        char *format_04;
    } SfSubObjectiveString;
    extern SfSubObjectiveString mStringSubObjectiveInfo[];
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    int32_t slot = 2;
    int32_t i;

    sprintf(buffer, count < 2 ? singular : plural, count);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].string_00))
            slot = i;
        else if (mStringSubObjectiveInfo[i].format_04 == plural)
            TextRemoveString(mStringSubObjectiveInfo[i].string_00);
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].format_04 = plural;
        mStringSubObjectiveInfo[slot].string_00 = InterfaceMessage(0, buffer, 0);
    }
}

void StringObjectiveObjectsRemaining(char *buffer, const char *format, const char *plural, const char *single, int32_t done, int32_t total)
{
    int32_t remaining = total;
    if (done != total) {
        remaining = total - done;
    }
    if (remaining != total) {
        format = remaining >= 2 ? plural : single;
    }
    sprintf(buffer, format, remaining);
}

void StringInitMessages(void)
{
    extern struct { int32_t id; int32_t time; } mStringSubObjectiveInfo[];
    int32_t i;
    for (i = 0; i < 2; i++) {
        mStringSubObjectiveInfo[i].id = -1;
        mStringSubObjectiveInfo[i].time = 0;
    }
}

/* StringContactMeiXingMsg: SYPHON.MAP name and globals; ported from SF3 main-b. The button lookup is the
   inline helper iStringGetButtonForAction (include/sf/recovered.h). Compiled with gcc-2.7.2-psx. */
int32_t StringContactMeiXingMsg(void)
{
    extern char mContactLianXingMsg[];
    extern char *gStringTable[];
    extern int32_t gContactLianXingMsgH;
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint32_t argument);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    char *button = iStringGetButtonForAction(1);
    sprintf(mContactLianXingMsg, (char *)gStringTable[27], button);
    gContactLianXingMsgH = InterfaceMessage(0, mContactLianXingMsg, 100);
    SysExeTickQueueTimer(LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactLianXingMsgH, 1);
    return gContactLianXingMsgH;
}

void StringReplaceContactMeiXingMsg(SfAddress message)
{
    extern int32_t gContactLianXingMsgH;
    extern int32_t TextIsStringShowing(int32_t ticket);
    extern void TextRemoveString(int32_t ticket);
    extern int32_t InterfaceMessage(uint32_t a, SfAddress message, uint32_t c);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    if (TextIsStringShowing(gContactLianXingMsgH)) {
        TextRemoveString(gContactLianXingMsgH);
    }
    if (message) {
        TextStringMakeNoise(InterfaceMessage(0, message, 0), 1);
    }
    gContactLianXingMsgH = -1;
}
