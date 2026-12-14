/* Compiled with multi_textures.c: ParticleStart reads descriptor 1's pointer. */
_Static_assert(__builtin_offsetof(MultiTexture, field2) + sizeof(MultiTexture) == 20,
               "second texture descriptor pointer");
__asm__(".globl gHwayTexture_8011468C\n"
        ".set gHwayTexture_8011468C, gMultiTextures + 20\n"
        ".size gHwayTexture_8011468C, 4");
#include "field_view.h"
FIELD_VIEW(flareTextures, gMultiTextures, 32, 4);
