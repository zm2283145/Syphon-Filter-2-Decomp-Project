#include <stdint.h>
#include "field_view.h"

struct {
    int16_t count, pad;
    int32_t keys[7];
    uint32_t lists[7];
} D_80168AA8;
_Static_assert(sizeof(D_80168AA8) == 0x3c, "seven fire lists before IR filename");
char *InitGlobal_80168AE4;
uint32_t InitGlobal_80168AE8[21][12], InitGlobal_80168ED8[42][6];
uint32_t InitGlobal_801692C8[44][6], InitGlobal_801696E8[12];
uint32_t InitGlobal_80169718[5][6];
FIELD_VIEW(D_80169728, InitGlobal_80169718, 16, 104);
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

/* Briefing screen PlasmaInit(10, 32, 26) and PlasmaRun alternate two pixel planes. */
struct {
    uint8_t type, flags, width, height;
    uint8_t x, y, range_x, range_y;
    int32_t speed;
    uint8_t pixels[2][32][10];
} D_80169BC0;
_Static_assert(sizeof(D_80169BC0) == 652, "briefing plasma storage");
