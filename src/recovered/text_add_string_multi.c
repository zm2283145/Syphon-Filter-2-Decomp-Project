#include "sf/recovered.h"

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