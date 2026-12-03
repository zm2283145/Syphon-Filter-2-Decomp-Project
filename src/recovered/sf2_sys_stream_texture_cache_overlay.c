#include "sf/recovered.h"

/* SysStreamTextureCacheOverlay: SYPHON.MAP name. Streams \BIN\<name>;1 into the texture-cache overlay area
 * (_SN_OVL_tcache_org, _SN_OVL_tcache_size bytes: the MAP's overlay linker symbols) unless that overlay is already
 * loaded (tcOverlay), in which case the callback runs at once. The cached name is cleared until the stream completes
 * (first character zeroed, the rest copied). Ported from the SF3 match. */
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback)
{
    extern char tcOverlay_l[] __asm__("tcOverlay");
    extern char _SN_OVL_tcache_org[];
    extern char _SN_OVL_tcache_size[];
    char path[56];

    DrawSync(0);
    sprintf(path, "\\BIN\\%s;1", name);
    if (!strcmp(name, tcOverlay_l)) {
        ((void (*)(int))callback)(0);
        return;
    }
    StreamOverlay(path, (SfAddress)_SN_OVL_tcache_org, (uint32_t)_SN_OVL_tcache_size, (uint8_t)name[0] | 0xFF000000,
                  callback);
    strcpy(tcOverlay_l + 1, name + 1);
    tcOverlay_l[0] = 0;
}