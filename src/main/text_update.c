#include "sf/recovered.h"

void iRunWindowBackground(uint8_t *window)
{
    extern int16_t *iTextWindowRect(uint8_t *window);
    int16_t *rect = iTextWindowRect(window);
    uint8_t *poly = *(uint8_t **)(window + 16);
    *(uint32_t *)(poly + 16) = (uint16_t)rect[0] | (rect[1] << 16);
    *(uint32_t *)(poly + 20) = ((rect[0] + rect[2]) & 0xFFFF) | (rect[1] << 16);
    *(uint32_t *)(poly + 24) = (uint16_t)rect[0] | ((rect[1] + rect[3]) << 16);
    *(uint32_t *)(poly + 28) = ((rect[0] + rect[2]) & 0xFFFF) | ((rect[1] + rect[3]) << 16);
    if (*(SfAddress *)poly == 0) {
        EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, poly);
    }
    *(uint32_t *)(poly + 12) = (((window[6] >> 2) << 16) + ((window[5] >> 2) << 8) + (window[4] >> 2)) | 0x28000000;
    poly[15] |= 2;
}

/* TextUpdate: SYPHON.MAP name by position (after iRunWindowBackground) with the same SF2 references (gSystemTick,
 * mWindowList, iTextUpdateWindow, SysIsPaused); re-arms itself through EGSDisplayQueueInterrupt. Port of SF3 main-b.
 * mLastTextTick (sdata 0x8011F2D8) is an authored name. Runs the window updates once per tick and re-arms
 * itself for the earliest tick any window needs. */
void TextUpdate(void)
{
    extern uint32_t mLastTextTick;
    extern uint32_t iTextUpdateWindow(SfTextWindowView *window);
    uint32_t next = (uint32_t)-1;
    uint32_t tick = gSystemTick[0];
    SfTextWindowView *window;
    uint32_t t;
    uint8_t i;

    if (tick != 0 && mLastTextTick == tick) {
        return;
    }
    mLastTextTick = tick;
    window = mWindowList;
    for (i = 0; i < 8; i++, window++) {
        if (*(uint32_t *)window != 0) {
            t = iTextUpdateWindow(window);
            if (t < next) {
                next = t;
            }
        }
    }
    t = iTextUpdateWindow(0);
    if (t < next) {
        next = t;
    }
    if (!(uint8_t)SysIsPaused()) {
        if (next == 0) {
            SysPostMessage(29, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
            mNextUpdate = gSystemTick[0] + 1;
        } else if (next != mNextUpdate) {
            if (next != (uint32_t)-1) {
                EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)TextUpdate, next - gSystemTick[0] + 1, 0);
            }
            mNextUpdate = next;
        }
    } else {
        mNextUpdate++;
    }
}

/* sf_func_800A7BD4: Text window string ticker: walks a window's string list (or the persistent list), scrolls lines when earlier strings expire, deletes expired strings and removes empty windows, animates strings on/off, and returns the earliest pending deadline; then clamps the window scroll and runs or frees the window background. */
uint32_t sf_func_800A7BD4(SfTextWindowView *win) {
    extern void iTextAnimateStringOn(uint8_t *node);
    extern void func_800A8798(uint8_t *node);
    extern void iRunWindowBackground(SfTextWindowView *window);
    SfListNode *prev;
    uint8_t *s;
    uint16_t *p;
    uint8_t *g;
    int32_t i;
    /* register hints: retail keeps the list cursor in s4 and the scroll total in s5 */
    register int32_t scroll __asm__("$21");
    register SfListNode *node __asm__("$20");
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
                if (win != 0 && (win->flags & 0x10)) {
                    step = 6;
                }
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
                        func_800A8798(s);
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

void TextSetStringIntensity(uint32_t ticket, uint32_t r, uint32_t g, uint32_t b)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        string[0x10] = r;
        string[0x11] = g;
        string[0x12] = b;
        iMaybeTextUpdate();
    }
}

/* TextReplaceString: Replaces the text of an existing on-screen string, re-measuring and re-placing it in its window. */
int32_t TextReplaceString(int32_t id, char *text)
{
    typedef struct {
    int32_t used;
    uint8_t r, g, b, pad07;
    int16_t x, y;
    uint8_t pad0c[3];
    uint8_t h;
} SfTrsGlyph;
    typedef struct {
    SfTrsGlyph *glyphs;
    uint32_t pad04;
    uint32_t deadline;
    uint16_t count;
    int16_t anchor_x;
    uint8_t r, g, b, pad13;
    uint8_t flags;
    uint8_t sum;
} SfTrsString;

    extern SfTrsString *sfTrsGet(int32_t id) __asm__("iGetString");
    extern int32_t sfTrsLen(char *text) __asm__("Textstrlen");
    extern SfTrsGlyph *sfTrsAlloc(int32_t count) __asm__("iTextAllocateSpriteBlock");
    extern int32_t sfTrsDel(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayDeleteChar");
    extern int32_t sfTrsAdd(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayAddChar");
    extern int32_t strlen(const char *s);
    extern int32_t sfTrsButton(char *token, SfTrsGlyph *glyph) __asm__("iTextGetButton");
    extern uint8_t iTextConvertCharToSprite(int32_t c, void *glyph, int32_t mode);
    extern void sfTrsPlace(SfTrsString *s) __asm__("iPlaceString");
    extern uint32_t sfTrsTick[] __asm__("gSystemTick");
    extern uint32_t sfTrsCamera __asm__("gTextCamera");
    SfTrsString *s;
    SfTrsGlyph *g;
    int32_t count;
    int32_t x0;
    int32_t sum;
    int32_t c;
    int32_t x;
    int32_t y;
    int32_t n;
    int32_t i;

    s = sfTrsGet(id);
    count = 0;
    sum = 0;
    if (s == 0 || s->deadline <= sfTrsTick[0] || (g = s->glyphs) == 0)
        return -1;
    x0 = x = g->x;
    y = g->y;
    n = sfTrsLen(text);
    if (s->count < n) {
        for (g = &s->glyphs[s->count]; g < &s->glyphs[n]; g++) {
            if (g->used != 0) {
                g = s->glyphs;
                s->glyphs = sfTrsAlloc(n);
                for (i = 0; i < s->count; i++) {
                    s->glyphs[i].r = g[i].r;
                    s->glyphs[i].g = g[i].g;
                    s->glyphs[i].b = g[i].b;
                    sfTrsDel(sfTrsCamera, &g[i]);
                    sfTrsAdd(sfTrsCamera, &s->glyphs[i]);
                }
                break;
            }
        }
    }
    g = s->glyphs;
    n = strlen(text);
    for (i = 0; i < n; i++) {
        sum += text[i];
        switch (text[i]) {
        case ' ':
            x += 4;
            break;
        case '\t':
            x += 25;
            break;
        case '\n':
            x = x0;
            y += g->h;
            break;
        case '\r':
            break;
        default:
            c = text[i];
            g->x = x;
            g->y = y;
            if (c == '%') {
                i++;
                x += sfTrsButton(&text[i], g);
                if (text[i] == 'l' || text[i] == 'r' || text[i] == 's') {
                        i++;
                }
            } else {
                x += iTextConvertCharToSprite(c, g, s->flags >> 7);
            }
            count++;
            g++;
            break;
        }
    }
    while (count < s->count) {
        sfTrsDel(sfTrsCamera, g);
        g++;
        s->count--;
    }
    while (s->count < count) {
        g = &s->glyphs[s->count];
        if (g->used == 0)
            sfTrsAdd(sfTrsCamera, g);
        if (s->count != 0) {
            g->r = g[-1].r;
            g->g = g[-1].g;
            g->b = g[-1].b;
        } else {
            g->r = s->r;
            g->g = s->g;
            g->b = s->b;
        }
        s->count++;
    }
    sfTrsPlace(s);
    s->sum = sum;
    return ((uint8_t)sum << 8) | (id & 0xFF);
}

void iTextAnimateStringOff(uint8_t *node)
{
    register uint8_t *cursor __asm__("$7") = node;
    while (cursor) {
        int32_t count = *(uint16_t *)(cursor + 0x0c);
        register uint8_t *data __asm__("$3") =
            (uint8_t *)(uintptr_t)*(SfAddress *)cursor;
        if (count > 0) {
            register uint8_t *sprite __asm__("$5") = data + 6;
            do {
                --count;
                sprite[-2] -= sprite[-2] >> 2;
                sprite[-1] -= sprite[-1] >> 2;
                sprite[0] -= sprite[0] >> 2;
                sprite += 16;
            } while (count > 0);
        }
        cursor = (uint8_t *)(uintptr_t)*(SfAddress *)(cursor + 0x18);
    }
}

/* iTextAnimateStringOn (SYPHON.MAP; gSystemTick, gSystemState, SysPlaySong). Reveals a text string: the number of
 * characters shown grows with (gSystemTick - start) * speed / 4096; while characters are still appearing a typing
 * sound plays once per tick (flag 4, or system state 4; song 3 in state 7, else 4). The next speed>>12 characters
 * are lit white and every shown character fades a quarter of the way to the string colour (one step when the
 * difference is under 4). Returns 0 once the whole string is shown and the last character has reached the colour.
 * Field names and mTextLastSoundTick (sdata 0x8011F2DC, no map symbol) are authored. */
int32_t iTextAnimateStringOn(uint8_t *text)
{
    typedef struct {
        uint8_t pad_00[4];
        uint8_t r, g, b;
        uint8_t pad_07[9];
    } OnSprite;
    typedef struct {
        OnSprite *sprites;
        uint32_t start;
        uint8_t pad_08[4];
        uint16_t count;
        uint8_t pad_0e[2];
        uint8_t r, g, b;
        uint8_t pad_13;
        uint8_t flags;
        uint8_t pad_15;
        uint16_t speed;
    } OnString;
    extern int32_t mTextLastSoundTick;
    extern uint32_t sTick __asm__("gSystemTick");
    extern void SysPlaySong(int32_t song, int32_t index, int32_t vol, int32_t pan);
    OnString *s = (OnString *)text;
    OnSprite *sp;
    int32_t elapsed;
    int32_t shown;
    int32_t i;
    int32_t extra;

    elapsed = sTick;
    elapsed -= s->start;
    elapsed *= s->speed;
    elapsed /= 4096;
    if (elapsed > s->count) {
        shown = s->count;
    } else {
        if (s->count != 0 && sTick != mTextLastSoundTick && ((s->flags & 4) || gSystemState[0] == 4)) {
            mTextLastSoundTick = sTick;
            if (gSystemState[0] == 7)
                SysPlaySong(5, 3, 0, 0);
            else
                SysPlaySong(5, 4, 0, 0);
        }
        shown = elapsed;
    }
    extra = s->speed >> 12;
    if (shown + extra >= 0 && shown < s->count) {
        int32_t n = extra;
        for (i = 0; i < n; i++) {
            if (shown + i >= s->count) break;
            if (shown + i >= 0) {
                sp = &s->sprites[shown + i];
                sp->r = 255;
                sp->g = 255;
                sp->b = 255;
            }
        }
    }
    sp = s->sprites;
    for (i = 0; i < shown; i++, sp++) {
        uint8_t dr = (s->r - sp->r) / 4;
        uint8_t dg = (s->g - sp->g) / 4;
        uint8_t db = (s->b - sp->b) / 4;
        if (dr)
            sp->r += dr;
        else if (sp->r < s->r)
            sp->r++;
        else if (sp->r > s->r)
            sp->r--;
        if (dg)
            sp->g += dg;
        else if (sp->g < s->g)
            sp->g++;
        else if (sp->g > s->g)
            sp->g--;
        if (db)
            sp->b += db;
        else if (sp->b < s->b)
            sp->b++;
        else if (sp->b > s->b)
            sp->b--;
    }
    sp--;
    if (!(shown == s->count && sp->r == s->r && sp->b == s->g && sp->g == s->b)) return 1;
    return 0;
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* iTextAnimateStringColor: Steps each string entry's RGB toward the fade target by one eighth of the remaining difference per call, or by one unit once the difference is below eight. */
void iTextAnimateStringColor(void *f_arg)
{
    typedef struct {
        uint8_t pad[4];
        uint8_t r, g, b;
        uint8_t pad2[9];
    } FadeEntry;
    typedef struct {
        FadeEntry *ents;
        uint8_t p[8];
        uint16_t n;
        uint8_t p2[2];
        uint8_t r, g, b;
    } FadeState;
    FadeState *f = f_arg;

    int32_t i;
    FadeEntry *e;
    int32_t dr, dg, db;

    for (i = 0, e = f->ents; i < f->n; i++, e++) {
        dr = f->r; dr -= e->r; dr /= 8;
        dg = f->g; dg -= e->g; dg /= 8;
        db = f->b; db -= e->b; db /= 8;
        if (dr != 0) e->r += dr;
        else if (e->r < f->r) e->r++;
        else if (e->r > f->r) e->r--;
        if (dg != 0) e->g += dg;
        else if (e->g < f->g) e->g++;
        else if (e->g > f->g) e->g--;
        if (db != 0) e->b += db;
        else if (e->b < f->b) e->b++;
        else if (e->b > f->b) e->b--;
    }
}

void iTextDeleteString(SfTextStringView *string)
{
    typedef struct { uint8_t pad[4]; uint8_t a, b, c; uint8_t pad2[9]; } SfGlyph16;
    SfGlyph16 *glyph;
    int32_t count;
    if (string != 0) {
        count = string->count;
        glyph = (SfGlyph16 *)string->glyphs;
        if (string->next != 0)
            iTextDeleteString((SfTextStringView *)string->next);
        while (count > 0) {
            glyph->c = 0;
            glyph->b = 0;
            glyph->a = 0;
            EGSDisplayDeleteChar((uint8_t *)gTextCamera, (uint8_t *)glyph++);
            count--;
        }
        string->glyphs = 0;
        string->flags = 0;
        string->next = 0;
        string->count = 0;
        string->deadline_08 = 0;
    }
}

/* iTextGetCharUVCoords: name from the SF2 prototype SYPHON.MAP (prototype 0x800A3718, retail 0x800A8964; jump table
   0x8010AD98, followed by iTextConvertCharToSprite). Returns the 3-byte (u, v, width) font cell for a large-font
   character, or 0 when the font has no glyph for it. Table and glyph names from the same MAP. */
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
    }
    return 0;
}

uint8_t iTextConvertCharToSprite(int32_t characterCode, void *glyph, int32_t miniMode)
{
    extern uint8_t *iTextGetCharUVCoords(uint8_t c);
    extern const uint8_t mMiniLetterCoords[][3];
    extern const uint8_t mMiniNumberCoords[][3];
    extern const uint8_t mMiniColonCoords[4], mMiniPeriodCoords[4];
    extern const uint8_t mMiniQuestionCoords[4], mMiniExclamationCoords[4];
    extern const uint8_t mMiniSingleQuoteCoords[4], mMiniQuoteCoords[4];
    extern const uint8_t mMiniCommaCoords[4], mMiniDashCoords[4], mMiniUnderscoreCoords[4];
    uint8_t c = characterCode;
    uint8_t *sprite = glyph;
    uint8_t mini = miniMode;
    register const uint8_t *coords __asm__("$5");
    int32_t height;

    if (mini) {
        /* Keep the scaled character and biased table address separate in the case code. */
#define MINI_CELL(table, first) ({ \
    register uint32_t character __asm__("$2") = c; \
    register uint32_t offset __asm__("$3"); \
    register uintptr_t base __asm__("$2"); \
    __asm__("" : "=r"(character) : "0"(character)); \
    offset = character * sizeof((table)[0]); \
    __asm__("" : "=r"(offset) : "0"(offset)); \
    base = (uintptr_t)(table) - (first) * sizeof((table)[0]); \
    __asm__("" : "=r"(base) : "0"(base)); \
    (const uint8_t *)(offset + base); \
})
        switch (c) {
        case 'a' ... 'z': coords = MINI_CELL(mMiniLetterCoords, 'a'); break;
        case 'A' ... 'Z': coords = MINI_CELL(mMiniLetterCoords, 'A'); break;
        case '0' ... '9': coords = MINI_CELL(mMiniNumberCoords, '0'); break;
        case ':': coords = mMiniColonCoords; break;
        case '?': coords = mMiniQuestionCoords; break;
        case '!': coords = mMiniExclamationCoords; break;
        case '.': coords = mMiniPeriodCoords; break;
        case ',': coords = mMiniCommaCoords; break;
        case '\'': coords = mMiniSingleQuoteCoords; break;
        case '"': coords = mMiniQuoteCoords; break;
        case '-': coords = mMiniDashCoords; break;
        case '_': coords = mMiniUnderscoreCoords; break;
        default: coords = 0; break;
        }
#undef MINI_CELL
        height = 6;
    } else {
        coords = iTextGetCharUVCoords(c);
        height = 8;
    }

    __asm__("" : "=r"(coords) : "0"(coords));
    sprite[15] = height;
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
        if (mini)
            return spacing + 1;
        return spacing + 2;
    }
    __asm__ volatile("" : : : "$5");
    sprite[14] = 0;
    return 0;
}

/* iTextGetButton (SYPHON.MAP): decodes a '%' button token (%d %u %c/%o %sq/%se/%st %x %t %l1/%l2 %r1/%r2/%rl %%)
 * into the button glyph's font cell on a text sprite; returns the pen advance (width + 2) or 0. Ported from the
 * SF3 main-b draft. mButtonCoords/mPercentCoords from the MAP; mButtonDCoords/mButtonUCoords/mButtonRLCoords are
 * authored names (glyphs added after the prototype). */
int iTextGetButton(uint8_t *token, void *sprite_)
{
    typedef struct SfTextCharSprite {
        uint8_t pad[12];
        uint8_t u;
        uint8_t v;
        uint8_t w;
        uint8_t h;
    } SfTextCharSprite;
    extern uint8_t mButtonCoords[][3];
    extern uint8_t mPercentCoords[4];
    extern uint8_t mButtonDCoords[4];
    extern uint8_t mButtonUCoords[4];
    extern uint8_t mButtonRLCoords[4];
#define sprite ((SfTextCharSprite *)sprite_)
    uint8_t *uv = 0;

    switch (token[0]) {
    case 'd':
        uv = mButtonDCoords;
        break;
    case 'u':
        uv = mButtonUCoords;
        break;
    case 'c':
    case 'o':
        uv = mButtonCoords[5];
        break;
    case 's':
        switch (token[1]) {
        case 'q':
            uv = mButtonCoords[7];
            break;
        case 'e':
            uv = mButtonCoords[8];
            break;
        case 't':
            uv = mButtonCoords[11];
            break;
        }
        break;
    case 'x':
        uv = mButtonCoords[6];
        break;
    case 't':
        uv = mButtonCoords[4];
        break;
    case 'l':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[2];
            break;
        case '2':
            uv = mButtonCoords[0];
            break;
        }
        break;
    case 'r':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[3];
            break;
        case '2':
            uv = mButtonCoords[1];
            break;
        case 'l':
            uv = mButtonRLCoords;
            break;
        }
        break;
    case '%':
        uv = mPercentCoords;
        break;
    }
    if (uv) {
        uint8_t w = uv[2];
        uint8_t u = uv[0];
        uint8_t v = uv[1];
        sprite->h = 8;
        sprite->w = w;
        sprite->u = u;
        sprite->v = v;
        return w + 2;
    }
    return 0;
#undef sprite
}
