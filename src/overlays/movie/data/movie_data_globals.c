#include "sf/recovered.h"

#define MOVIE_DATA __attribute__((section(".data")))
void *gMovieFile MOVIE_DATA = 0;
int32_t gMovieMinXOnScreen MOVIE_DATA = 0;
int32_t gMovieMinYOnScreen MOVIE_DATA = 0;
int32_t gEndFrameNumber MOVIE_DATA = -1;
void (*gEndOfMovieCallbackFunction)(void) MOVIE_DATA = 0;
int32_t gUserSpecifiedBufferRemaining MOVIE_DATA = 0;
int32_t gUserSpecifiedBufferSizeRemaining MOVIE_DATA = 0;
int32_t gNumDecodingBuffers MOVIE_DATA = 2;
void *gRingBuffer MOVIE_DATA = 0;
void *gPartlyDecodedDataBuffer[2] MOVIE_DATA = {0, 0};
void *gDecodedDataBuffer[2] MOVIE_DATA = {0, 0};
int32_t gRingBufferNumSectors MOVIE_DATA = 35;
int32_t gPartlyDecodedDataBufferIndex MOVIE_DATA = 0;
int32_t gDecodedDataBufferIndex MOVIE_DATA = 0;
int32_t gMovieOpenFlag MOVIE_DATA = 0;
int32_t gMovieFrameNumber MOVIE_DATA = 0;
uint8_t gMovieJustOpenedFlag MOVIE_DATA = 0;
uint8_t gStartOfMovieFlag MOVIE_DATA = 0;
uint8_t gEndOfFrameFlag MOVIE_DATA = 1;
uint8_t gEndOfMovieFlag MOVIE_DATA = 1;
uint8_t gPauseFlag MOVIE_DATA = 0;
uint8_t gLoopFlag MOVIE_DATA = 0;
uint8_t gMustStartStreamingFlag MOVIE_DATA = 0;
int32_t gMovieColorMode MOVIE_DATA = 0;
