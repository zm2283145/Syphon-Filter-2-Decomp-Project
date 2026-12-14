#include <stdint.h>

struct {
    int16_t count, pad;
    int32_t keys[7];
    uint32_t lists[7];
} D_80168AA8;
_Static_assert(sizeof(D_80168AA8) == 0x3c, "seven fire lists before IR filename");
char *InitGlobal_80168AE4;
uint16_t shadowTexture_80169798[32][16];
struct {
    int32_t count;
    int16_t song[8];
    uint8_t channel[8], periodic[8];
} mLevelInitSounds;
struct {
    int32_t count;
    int16_t ids[8], ids2[8];
    uint8_t a[8], b[8];
} D_8016A3D0;
