#include "sf/recovered.h"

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
