#include <stdint.h>

struct {
    uint8_t location[4];
    int32_t size, end;
    uint8_t start[4];
} gMovieFileFake;
uint32_t gPartlyDecodedDataSize_LongWords, gDecodedDataSize_LongWords;
struct { int16_t x, y, w, h; } gMovieDrawArea, gStripOfMovieDrawArea;
int32_t mcRetries, mcLastResult, mcAcceptCount, mcAcceptRetry;
int32_t mcAcceptUnknown, mcAcceptEvent, mcNew;
int32_t mcSyncCommand, mcSyncResult;
struct {
    int32_t command, result, step, channels;
    int32_t channel, reserved[13], flags[2];
    uint32_t status[2];
} mcState;
_Static_assert(__builtin_offsetof(typeof(mcState), channel) == 16, "channel view");
__asm__(".globl mcChannel\n.set mcChannel, mcState + 16\n.size mcChannel, 4");
struct { uint32_t handles[8], flags[8]; } cardEvents;
uint32_t cardUserState[20];
uint32_t mcCallbackBackup, cardPatchReturn;
int32_t cardBadSectors[20];
int8_t cardSelection[15];
uint8_t cardFrame[128];
struct {
    int32_t type, size;
    uint16_t next;
    uint8_t name[22];
} cardDirectory[15];
