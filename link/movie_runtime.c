#include <stdint.h>

struct {
    uint8_t location[4];
    int32_t size, end;
    uint8_t start[4];
} gMovieFileFake;
uint32_t gPartlyDecodedDataSize_LongWords, gDecodedDataSize_LongWords;
struct { int16_t x, y, w, h; } gMovieDrawArea, gStripOfMovieDrawArea;
int32_t mcRetries, mcLastResult, mcAcceptCount, mcAcceptRetry;
int32_t mcAcceptUnknown, mcAcceptEvent, mcNew, mcChannel;
uint32_t mcCallbackBackup, cardPatchReturn;
int32_t cardBadSectors[20];
int8_t cardSelection[15];
uint8_t cardFrame[128];
struct {
    int32_t type, size;
    uint16_t next;
    uint8_t name[22];
} cardDirectory[15];
