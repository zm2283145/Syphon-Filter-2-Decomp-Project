#include <stdint.h>

/* OBJ_HELI_127C reads the complete plane before replacing its normal.
 * The module file stores both vectors, including the two pad words. */
struct HeliVector { int32_t x, y, z, pad; };
struct { struct HeliVector point, normal; }
    OBJ_HELI_D_2010 __attribute__((section(".data"))) = {0};
_Static_assert(sizeof(OBJ_HELI_D_2010) == 32, "HELI plane extent");
