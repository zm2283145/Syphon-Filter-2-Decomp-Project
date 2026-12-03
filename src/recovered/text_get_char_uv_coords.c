#include "sf/recovered.h"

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