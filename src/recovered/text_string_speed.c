#include "sf/recovered.h"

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

void TextRemoveString(uint32_t ticket)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        iTextRemoveString((SfTextStringView *)string);
        iMaybeTextUpdate();
    }
}

void TextMoveString(uint32_t ticket, int32_t x, int32_t y)
{
    uint8_t *string = iGetString(ticket);
    if (string) {
        iMoveString((SfTextStringView *)string, x, y);
    }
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

uint8_t *iGetString(uint32_t ticket)
{
    int32_t index = ticket & 0xFF;
    uint8_t *string = (uint8_t *)&mStringCache[index];
    if ((ticket >> 8) != string[0x15]) {
        return 0;
    }
    return index < 64 ? string : 0;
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
