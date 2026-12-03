#include "sf/recovered.h"

/* MOVIE overlay routines (agent ovl-b). Function/global names are SYPHON.MAP
 * names. */

int32_t movieVLCDecodeFrame(uint32_t *frame, uint32_t *output)
{
    extern uint32_t gPartlyDecodedDataSize_LongWords;
    extern uint32_t DecDCTBufSize(uint32_t *frame);
    extern int32_t StFreeRing(uint32_t *frame);
    extern void DecDCTvlc3(uint32_t *frame, uint32_t *output);
    if (gPartlyDecodedDataSize_LongWords < DecDCTBufSize(frame)) {
        StFreeRing(frame);
        return 31;
    }
    DecDCTvlc3(frame, output);
    return StFreeRing(frame) == 1 ? 38 : 0;
}

int32_t movieStartDCTDecompressAndDrawFrame(uint32_t *input, uint32_t size, int32_t mode,
                                            int32_t *index, uint32_t **outputs)
{
    extern void DecDCTReset(int32_t mode);
    extern void DecDCTin(uint32_t *input, int32_t mode);
    extern void DecDCTout(uint32_t *output, uint32_t size);
    DecDCTReset(1);
    DecDCTin(input, mode == 1);
    DecDCTout(outputs[*index], size);
    *index = *index == 0;
    return 0;
}
int32_t movieStepB_DrawFrame(void)
{
    struct SF2MovieRect {
        int16_t x, y, w, h;
    } clip;
    extern int32_t gMovieMinXOnScreen;
    extern int32_t gMovieMinYOnScreen;
    extern struct SF2MovieRect gMovieDrawArea;
    extern struct SF2MovieRect gStripOfMovieDrawArea;
    extern uint32_t *gPartlyDecodedDataBuffer[];
    extern int32_t gPartlyDecodedDataBufferIndex;
    extern uint32_t gDecodedDataSize_LongWords;
    extern int32_t gMovieColorMode;
    extern int32_t gDecodedDataBufferIndex;
    extern uint32_t *gDecodedDataBuffer[];
    extern uint8_t gEndOfFrameFlag;
    extern int32_t movieStartDCTDecompressAndDrawFrame(uint32_t *input, uint32_t size,
        int32_t mode, int32_t *index, uint32_t **outputs);
    extern void MovieClose(void);
    SfAddress environment;
    int32_t result;
    EGSDeviceGraphicsGetDrawingEnvironment(&environment);
    clip = *(struct SF2MovieRect *)environment;
    gStripOfMovieDrawArea.x = gMovieDrawArea.x = clip.x + gMovieMinXOnScreen;
    gStripOfMovieDrawArea.y = gMovieDrawArea.y = clip.y + gMovieMinYOnScreen;
    gEndOfFrameFlag = 0;
    result = movieStartDCTDecompressAndDrawFrame(
        gPartlyDecodedDataBuffer[gPartlyDecodedDataBufferIndex], gDecodedDataSize_LongWords,
        gMovieColorMode, &gDecodedDataBufferIndex, gDecodedDataBuffer);
    if (result) {
        MovieClose();
        return result;
    }
    return 0;
}
int32_t movieStepA_GetFrame(void)
{
    struct SF2MovieRect {
        int16_t x, y, w, h;
    };
    extern uint8_t gEndOfMovieFlag;
    extern uint8_t gMovieJustOpenedFlag;
    extern int32_t gMovieMinXOnScreen;
    extern int32_t gMovieMinYOnScreen;
    extern int32_t gUserSpecifiedBufferRemaining;
    extern int32_t gUserSpecifiedBufferSizeRemaining;
    extern int32_t gNumDecodingBuffers;
    extern int32_t gMovieColorMode;
    extern struct SF2MovieRect gMovieDrawArea;
    extern struct SF2MovieRect gStripOfMovieDrawArea;
    extern uint32_t *gDecodedDataBuffer[];
    extern uint32_t gDecodedDataSize_LongWords;
    extern uint32_t *gPartlyDecodedDataBuffer[];
    extern uint32_t gPartlyDecodedDataSize_LongWords;
    extern int32_t gPartlyDecodedDataBufferIndex;
    extern int32_t movieGetFrameFromStream(uint32_t **frame, uint32_t **header);
    extern int32_t movieJustOpenedInitialization(uint32_t *header, int32_t x, int32_t y,
        int32_t remaining, int32_t sizeRemaining, int32_t buffers, int32_t colorMode,
        struct SF2MovieRect *drawArea, struct SF2MovieRect *stripArea,
        uint32_t **decoded, uint32_t *decodedSize, uint32_t **partly,
        uint32_t *partlySize);
    extern int32_t movieVLCDecodeFrame(uint32_t *frame, uint32_t *output);
    extern void MovieClose(void);
    uint32_t *frame;
    uint32_t *header;
    int32_t result;
    result = movieGetFrameFromStream(&frame, &header);
    if (result)
        goto close;
    if (gEndOfMovieFlag)
        return 0;
    if (gMovieJustOpenedFlag) {
        result = movieJustOpenedInitialization(header, gMovieMinXOnScreen, gMovieMinYOnScreen,
            gUserSpecifiedBufferRemaining, gUserSpecifiedBufferSizeRemaining,
            gNumDecodingBuffers, gMovieColorMode, &gMovieDrawArea, &gStripOfMovieDrawArea,
            gDecodedDataBuffer, &gDecodedDataSize_LongWords, gPartlyDecodedDataBuffer,
            &gPartlyDecodedDataSize_LongWords);
        if (result)
            goto close;
    }
    result = movieVLCDecodeFrame(frame, gPartlyDecodedDataBuffer[gPartlyDecodedDataBufferIndex]);
    if (result == 0)
        return 0;
close:
    MovieClose();
    return result;
}