#include <stdint.h>
#include "field_view.h"

/* Six slots are selected by the final six entries of npcList. The two
 * 44-byte lights alternate on the low bit of the frame counter. */
struct FnpcTail {
    uint32_t slots[6][59];
    int32_t facing[6][4], secondary[6][4];
    int16_t height[6];
    uint8_t pad[4];
    uint32_t lights[2][11];
} OBJ_FNPC_D_1BD8 = {0};
#define FNPC_FIELD(symbol, member, start, width) \
    _Static_assert(__builtin_offsetof(struct FnpcTail, member) == start, #member); \
    _Static_assert(sizeof(OBJ_FNPC_D_1BD8.member) == width, #member); \
    FIELD_VIEW(symbol, OBJ_FNPC_D_1BD8, start, width)
FNPC_FIELD(OBJ_FNPC_D_2160, facing, 1416, 96);
FNPC_FIELD(OBJ_FNPC_D_21C0, secondary, 1512, 96);
FNPC_FIELD(OBJ_FNPC_D_2220, height, 1608, 12);
FNPC_FIELD(OBJ_FNPC_D_2230, lights, 1624, 88);
_Static_assert(sizeof(struct FnpcTail) == 1712, "FNPC file tail");
