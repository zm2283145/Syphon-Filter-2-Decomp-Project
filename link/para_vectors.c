#include <stdint.h>
#include "field_view.h"

/* Three vector copies. The final one extends 8 bytes beyond the tracked
 * 72-byte data unit, through file offset 0x2AA7. Only used as link support. */
struct ParaVector { int32_t x, y, z, pad; };
struct {
    uint32_t prefix[8];
    struct ParaVector drift, zero, up;
} paraVectors = {{0}, {0, 0x1D400, 0, 0}, {0}, {0, 0x1000, 0, 0}};
_Static_assert(sizeof(paraVectors) == 80, "PARA vector extent");
FIELD_VIEW(OBJ_PARA_D_2A78, paraVectors, 32, 16);
FIELD_VIEW(OBJ_PARA_D_2A88, paraVectors, 48, 16);
FIELD_VIEW(OBJ_PARA_D_2A98, paraVectors, 64, 16);
