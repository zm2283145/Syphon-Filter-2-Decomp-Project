#include "sf/recovered.h"

void SysLoadTextureCacheOverlay(char *name, uint32_t flags)
{
    if (!name) {
        sf2_texture_overlay_name[0] = 0;
    } else if (strcmp(name, sf2_texture_overlay_name)) {
        SysLoadOverlay(name, sf2_texture_cache_base, (uint8_t)flags);
        strcpy(sf2_texture_overlay_name, name);
    }
}
