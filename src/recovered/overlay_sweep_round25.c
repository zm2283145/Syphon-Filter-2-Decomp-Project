#include "sf/recovered.h"

/* Bulk sweep round 25: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* MovieResync: Calls StClearRing to resynchronise the streaming ring. */
void MovieResync(void)
{
    extern void StClearRing(void);
    StClearRing();
}
