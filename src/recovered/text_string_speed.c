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
