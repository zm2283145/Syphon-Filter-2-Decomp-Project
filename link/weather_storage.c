#include <stdint.h>
#include "field_view.h"

struct Vector { int32_t x, y, z, pad; };
_Static_assert(sizeof(struct Vector) == 16, "weather vector width");

#if defined(OBJ_RAIN)
struct {
    uint32_t prefix[8];
    struct Vector wind, spread, direction, mask;
} rainVectors = {{0}, {0}, {1023, 1023, 1023, 0}, {0, 4096, 0, 0}, {15, 0, 15, 0}};
FIELD_VIEW(OBJ_RAIN_D_0F30, rainVectors, 32, 16);
FIELD_VIEW(OBJ_RAIN_D_0F40, rainVectors, 48, 16);
FIELD_VIEW(OBJ_RAIN_D_0F50, rainVectors, 64, 16);
FIELD_VIEW(OBJ_RAIN_D_0F60, rainVectors, 80, 16);
void (*OBJ_RAIN_D_0F70)(void *, void *) = 0;
uint8_t OBJ_RAIN_D_0F74 = 0, OBJ_RAIN_D_0F78 = 0, OBJ_RAIN_D_0FA0 = 0;
int16_t OBJ_RAIN_D_0F80 = 0, OBJ_RAIN_D_0F88 = 0;
#elif defined(OBJ_SNOW)
struct {
    uint32_t prefix[9];
    struct Vector direction, mask;
} snowVectors = {{0}, {0}, {0x3FF0, 0x7FE0, 0x3FF0, 0}};
FIELD_VIEW(OBJ_SNOW_D_0E28, snowVectors, 36, 16);
FIELD_VIEW(OBJ_SNOW_D_0E38, snowVectors, 52, 16);
uint8_t OBJ_SNOW_D_0E50 = 0;
#endif
