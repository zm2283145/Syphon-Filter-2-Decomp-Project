#include "field_view.h"

/* Match the word alignment used by GCC 2.7.2 after the 90 accent bytes. */
extern const unsigned char palButtonAtlas[52] __attribute__((aligned(4)));
#include "../regional/src/pal_accents.c"

FIELD_VIEW(sf2_text_camera_defaults, palButtonAtlas, 36, 16);
