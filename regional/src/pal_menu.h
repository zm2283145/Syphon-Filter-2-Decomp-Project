/* PAL MENU allocates the sprite lists consecutively in its packet area.
 * TextSpriteInitialize takes a list and its number of 16-byte entries.
 * Locale-specific label lengths move the later lists, geometry and stream buffer.
 */
#if defined(SF_MENU_EN)
#define MENU_FIRST_GLYPHS 46
#define MENU_LAST_GLYPHS 25
#define MENU_ROUNDS_FONT 0x56a8
#define MENU_ROUNDS_PREFIX 6
#elif defined(SF_MENU_FR)
#define MENU_FIRST_GLYPHS 49
#define MENU_LAST_GLYPHS 29
#define MENU_ROUNDS_FONT 0x5678
#define MENU_ROUNDS_PREFIX 12
#elif defined(SF_MENU_DE) || defined(SF_MENU_ES)
#define MENU_FIRST_GLYPHS 51
#if defined(SF_MENU_DE)
#define MENU_LAST_GLYPHS 29
#else
#define MENU_LAST_GLYPHS 34
#endif
#define MENU_ROUNDS_FONT 0x56b8
#define MENU_ROUNDS_PREFIX 10
#elif defined(SF_MENU_IT)
#define MENU_FIRST_GLYPHS 44
#define MENU_LAST_GLYPHS 32
#define MENU_ROUNDS_FONT 0x5638
#define MENU_ROUNDS_PREFIX 11
#else
#error Unknown PAL MENU language
#endif

#ifdef SF_MENU_DE
#define MENU_LEFT 61
#define MENU_WIDTH 114
#else
#define MENU_LEFT 65
#define MENU_WIDTH 90
#endif

#ifdef SF_MENU_EN
#define MENU_OPTION_Y (-42)
#else
#define MENU_OPTION_Y (-34)
#endif

enum {
    MENU_FIRST_FONT = 0x3b88,
    MENU_BODY_GLYPHS = 400,
    MENU_BODY_FONT = MENU_FIRST_FONT + 16 * MENU_FIRST_GLYPHS,
    MENU_LAST_FONT = MENU_BODY_FONT + 16 * MENU_BODY_GLYPHS,
    MENU_POLYS = MENU_LAST_FONT + 16 * MENU_LAST_GLYPHS,
    MENU_LINES = MENU_POLYS + 0x1020,
    MENU_STREAM = MENU_LINES + 0x2a4,
    MENU_PICTURE = MENU_STREAM + 0x17000,
    MENU_SPRITES = MENU_PICTURE + 0x58,
    MENU_PACKET_BYTES = MENU_PICTURE + 0x11c8
};
