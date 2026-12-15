#include "sf/recovered.h"

/* Field meanings are provisional; the MAP identifies the table's owner. */
typedef struct TitleCheatKeys {
    uint32_t leading;
    uint16_t count;
    uint16_t flags;
    uint32_t disabled[3];
    uint32_t limits[2];
    uint32_t reserved[2];
    uint8_t sequence[9];
    uint8_t pad[3];
} TitleCheatKeys;

TitleCheatKeys mTitleCheatKeys = {
    0x11E60000u,
    10, 0x8040,
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu},
    {10, 10},
    {0, 0},
    {3, 4, 0, 2, 1, 5, 6, 7, 8},
    {0, 0, 0},
};
