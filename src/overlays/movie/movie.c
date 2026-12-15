#include "sf/recovered.h"

int32_t movieResetStreaming(void)
{
    extern SfFileSlot *gMovieFile;
    extern int32_t gEndFrameNumber;
    extern uint8_t gMustStartStreamingFlag;
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void StClearRing(void);
    extern void MovieClose(void);
    int32_t result = EGSFileRewind(gMovieFile);

    if (result != 0) {
        MovieClose();
        return result;
    }
    StSetMask(1, 1, gEndFrameNumber);
    StClearRing();
    gMustStartStreamingFlag = 1;
    return 0;
}

int32_t movieStartStreaming(void)
{
    extern void StClearRing(void);
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void EGSFileStreamPlay(void *, int32_t, int32_t);
    extern int32_t gEndFrameNumber;
    extern void *gMovieFile;
    extern uint8_t gMustStartStreamingFlag;

    StClearRing();
    StSetMask(0, 1, gEndFrameNumber);
    EGSFileStreamPlay(gMovieFile, 0, 0);
    gMustStartStreamingFlag = 0;
    return 0;
}

int32_t movieJustOpenedInitialization(const uint16_t *movieHeader, int32_t clipX, int32_t clipY,
    uint32_t *memory, int32_t bytesRemaining, int32_t count, int32_t movieMode, void *drawRect,
    void *stripRect, uint32_t **decoded, uint32_t *decodedSize, uint32_t **partial,
    uint32_t *partialWords)
{
    typedef struct { int16_t x, y, width, height; } MovieRect;
    extern void MovieGetEnvironment(const void **environment);
    extern void MovieClose(void);
    const void *environment;
    MovieRect clip;
    register uint32_t *buffer __asm__("$17");
    register int32_t remaining __asm__("$18") = bytesRemaining;
    register int32_t mode __asm__("$22") = movieMode;
    register MovieRect *draw __asm__("$20") = drawRect;
    register MovieRect *strip __asm__("$21") = stripRect;
    register const uint16_t *incomingHeader __asm__("$4") = movieHeader;
    register const uint16_t *header __asm__("$19");
    register uint32_t *decodedWords __asm__("$23") = decodedSize;
    register int32_t available __asm__("$4");
    register int32_t extent __asm__("$3");
    register int32_t component __asm__("$2");
    register uint32_t sliceWords __asm__("$2");
    register int32_t rgb24 __asm__("$2");
    register int32_t x __asm__("$16");
    int32_t i, y;

    __asm__ ("" : "=r"(remaining), "=r"(mode), "=r"(draw), "=r"(strip)
                : "0"(remaining), "1"(mode), "2"(draw), "3"(strip));
    __asm__ ("" : "=r"(incomingHeader) : "0"(incomingHeader), "r"(strip));
    header = incomingHeader;
    __asm__ ("" : "=r"(header) : "0"(header));
    x = clipX;
    y = clipY;
    buffer = memory;
    __asm__ ("" : "=r"(x), "=r"(y), "=r"(buffer) : "0"(x), "1"(y), "2"(buffer));
    MovieGetEnvironment(&environment);
    __asm__ ("" : "=r"(mode), "=r"(draw), "=r"(strip), "=r"(decodedWords)
                : "0"(mode), "1"(draw), "2"(strip), "3"(decodedWords));
    __asm__ ("" : "=r"(buffer), "=r"(remaining) : "0"(buffer), "1"(remaining));
    clip = *(const MovieRect *)environment;
    component = clip.width;
    __asm__ ("" : "=r"(component) : "0"(component));
    available = component - x;
    component = header[8];
    __asm__ ("" : "=r"(component), "=r"(available) : "0"(component), "1"(available));
    extent = component;
    if (available < 0)
        available = 0;
    __asm__ ("" : "=r"(available), "=r"(extent) : "0"(available), "1"(extent));
    if (available < extent)
        extent = available;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    draw->width = extent;
    component = (uint32_t)extent << 16;
    __asm__ ("" : "=r"(component) : "0"(component));
    extent = component >> 16;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    if (mode == 1)
        draw->width = (extent * 24) / 16;
    else
        draw->width = extent;

    {
        register int32_t vertical __asm__("$6");
        component = clip.height;
        __asm__ ("" : "=r"(component) : "0"(component));
        vertical = component - y;
        __asm__ ("" : "=r"(vertical) : "0"(vertical) : "memory");
        component = ((const volatile uint16_t *)header)[9];
        __asm__ ("" : "=r"(component), "=r"(vertical) : "0"(component), "1"(vertical));
        extent = component;
        if (vertical < 0)
            vertical = 0;
        __asm__ ("" : "=r"(vertical), "=r"(extent) : "0"(vertical), "1"(extent));
        if (vertical < extent)
            extent = vertical;
        __asm__ ("" : "=r"(extent) : "0"(extent));
        draw->height = extent;
    }

    extent = 16;
    rgb24 = 1;
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    strip->width = extent;
    if (mode == rgb24)
        strip->width = 24;
    component = draw->height;
    __asm__ ("" : "=r"(component) : "0"(component));
    if (component < 0)
        component += 15;
    component &= 0xfff0;
    __asm__ ("" : "=r"(component) : "0"(component));
    strip->height = component;

    rgb24 = 1;
    __asm__ ("" : "=r"(rgb24) : "0"(rgb24) : "memory");
    extent = ((const volatile uint16_t *)header)[9];
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    if (mode == rgb24) {
        sliceWords = extent * 12;
        goto set_decoded_size;
    }
    if (0) {
exhausted:
        MovieClose();
        return 31;
    }
    sliceWords = extent * 8;
set_decoded_size:
    *decodedWords = sliceWords;
    __asm__ ("" : : : "memory");
    for (i = 0; i < 2; ++i) {
        uint32_t words;
        decoded[i] = buffer;
        words = *decodedWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }

    *partialWords = header[3] * 1710;
    for (i = 0; i < count; ++i) {
        uint32_t words;
        partial[i] = buffer;
        words = *partialWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }
    return 0;
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/* ===== movieGetFrameFromStream (MOVIE.OVL 0x66C) =====
 * MOVIE.OVL +0x66C (0x801427BC), 528 bytes. Ported from the matched SF3 movieGetFrameFromStream (SF3 MOVIE.OVL +0x66C);
 * name from the January SYPHON.MAP. Divide trap checks need --expand-div. */
typedef struct { unsigned short id; unsigned short type; unsigned short secCount; unsigned short nSectors; unsigned long frameCount; } StHeader; int movieGetFrameFromStream(unsigned long **addr, StHeader **header)
{
    typedef struct {
        unsigned char loc[4];
        unsigned int size;
        int end;
        unsigned char startLoc[4];
    } MovieStream;

    extern MovieStream *gMovieFile;
    extern int gEndFrameNumber;
    extern unsigned int gMovieFrameNumber;
    extern unsigned char gMovieJustOpenedFlag;
    extern unsigned char gEndOfMovieFlag;
    extern unsigned int D_80146724;
    extern unsigned int D_80146728;
    extern int StGetNext(unsigned long **addr, StHeader **header);

    unsigned int i;
    int r;
    unsigned int frame;
    unsigned int limit = 300000;

    if (D_80146728 == D_80146724 && gMovieJustOpenedFlag == 0)
        gEndOfMovieFlag = 1;
    if (gEndOfMovieFlag == 0) {
        r = 1;
        i = 0;
        while (r == 1) {
            if (i++ >= limit)
                break;
            r = StGetNext(addr, header);
        }
        if (r == 1 || (*header)->type != 0x8001 || (*header)->secCount != 0)
            gEndOfMovieFlag = 1;
        if (gEndOfMovieFlag == 0) {
            if (gMovieJustOpenedFlag == 0) {
                frame = (*header)->frameCount;
                if (D_80146724 < frame || D_80146728 >= frame)
                    gEndOfMovieFlag = 1;
            } else if (gEndFrameNumber > 0) {
                D_80146724 = gEndFrameNumber;
            } else {
                D_80146724 = gMovieFile->size / ((*header)->nSectors << 11);
            }
        }
    }
    if (gEndOfMovieFlag == 0)
        frame = (*header)->frameCount;
    else
        frame = 0;
    D_80146728 = frame;
    gMovieFrameNumber = frame;
    return 0;
}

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

/* SF3 retail BIN/MOVIE.OVL +0x994 (runtime 0x801472E4). Name from the SF2
 * SYPHON.MAP counterpart movieDrawDecodedStripOfMovieFrame (MOVIE map slot,
 * SF3 +0x404 from SF2), the DecDCTout callback installed by MovieOpen.
 * Rebuilt from SF3 retail; D_8014199C lies outside the MOVIE data block. */
void movieDrawDecodedStripOfMovieFrame(void)
{
typedef struct MovieRect { short x, y, w, h; } MovieRect;
extern int gMovieColorMode;
extern int D_8014199C;
extern MovieRect gMovieDrawArea;
extern MovieRect gStripOfMovieDrawArea[];
extern unsigned int *gDecodedDataBuffer[];
extern int gDecodedDataBufferIndex;
extern unsigned int gDecodedDataSize_LongWords;
extern unsigned char gEndOfFrameFlag;
extern void StCdInterrupt(void);
extern void DecDCTout(unsigned int *output, unsigned int size);
extern int DrawSync(int mode);
extern int LoadImage(MovieRect *rect, unsigned int *p);


    if (gMovieColorMode == 1 && D_8014199C == gMovieColorMode) {
        StCdInterrupt();
        D_8014199C = 0;
    }
    if (gStripOfMovieDrawArea->x + gStripOfMovieDrawArea->w * 2 <= gMovieDrawArea.x + gMovieDrawArea.w) {
        DecDCTout(gDecodedDataBuffer[gDecodedDataBufferIndex], gDecodedDataSize_LongWords);
    } else {
        DrawSync(0);
        gEndOfFrameFlag = 1;
    }
    gDecodedDataBufferIndex = gDecodedDataBufferIndex == 0;
    LoadImage(gStripOfMovieDrawArea, gDecodedDataBuffer[gDecodedDataBufferIndex]);
    gStripOfMovieDrawArea->x += gStripOfMovieDrawArea->w;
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

int32_t MovieSetDoubleDecodeBuffers(uint8_t requested)
{
    extern int32_t gNumDecodingBuffers;

    if (requested == 1) {
        gNumDecodingBuffers = 2;
    } else {
        gNumDecodingBuffers = 1;
    }
    return 1;
}

int32_t MovieSetStreamBufferNumSectors(int32_t sectorCount)
{
    extern int32_t movieStreamBufferSectorCount;
    movieStreamBufferSectorCount = sectorCount;
    return 0;
}

/* ===== MovieOpen (MOVIE.OVL 0xD10) =====
 * MOVIE.OVL +0xD10 (0x80142E60), 584 bytes. Ported from the matched SF3 MovieOpen (SF3 MOVIE.OVL +0xD10). */
int MovieOpen(int startSector, int endSector, int minX, int minY, int endFrame,
    int callback, int buffer, int bufferSize)
{
    typedef struct { unsigned char minute, second, sector, track; } CdlLOC;

    typedef struct {
        CdlLOC loc;
        int size;
        int end;
        CdlLOC startLoc;
    } MovieStream;

    extern MovieStream gMovieFileFake;
    extern MovieStream *gMovieFile;
    extern int gMovieMinXOnScreen, gMovieMinYOnScreen, gEndFrameNumber;
    extern int gEndOfMovieCallbackFunction, gUserSpecifiedBufferRemaining;
    extern int gUserSpecifiedBufferSizeRemaining;
    extern int gRingBuffer, gRingBufferNumSectors, gPartlyDecodedDataBufferIndex;
    extern unsigned char gMovieOpenFlag;
    extern char gMovieJustOpenedFlag, gStartOfMovieFlag, gEndOfFrameFlag;
    extern char gEndOfMovieFlag, gPauseFlag, gMustStartStreamingFlag;
    extern int gMovieColorMode;

    extern int MovieClose(void);
    extern void StClearRing(void);
    extern void DecDCTReset(int mode);
    extern void DecDCToutCallback(void (*fn)());
    extern void movieDrawDecodedStripOfMovieFrame();
    extern void DecDCTvlcBuild3(void);
    extern void StSetStream(int mode, int start, int end, int func1, int func2);
    extern void StSetRing(int buffer, int sectors);

    int r;
    int pos;

    gMovieFile = &gMovieFileFake;
    CdIntToPos(startSector, (uint8_t *)&gMovieFileFake.loc);
    CdIntToPos(startSector, (uint8_t *)&gMovieFileFake.startLoc);
    gMovieFileFake.end = endSector;
    gMovieFileFake.size = (endSector - startSector) << 11;
    if (minX < 0 || minY < 0)
        return 1;
    if (gMovieOpenFlag != 0) {
        r = MovieClose();
        if (r != 0) {
            MovieClose();
            return r;
        }
    }
    gMovieMinXOnScreen = minX;
    gMovieMinYOnScreen = minY;
    gEndFrameNumber = endFrame;
    if (endFrame <= 0)
        gEndFrameNumber = -1;
    gEndOfMovieCallbackFunction = callback;
    gUserSpecifiedBufferRemaining = buffer;
    gUserSpecifiedBufferSizeRemaining = bufferSize;
    gPartlyDecodedDataBufferIndex = 0;
    gMovieJustOpenedFlag = 1;
    gStartOfMovieFlag = 1;
    gEndOfFrameFlag = 1;
    gEndOfMovieFlag = 0;
    gPauseFlag = 0;
    gMustStartStreamingFlag = 1;
    EGSDeviceGraphicsGetColorMode((uint32_t *)&gMovieColorMode);
    DecDCTvlcBuild3();
    pos = gUserSpecifiedBufferRemaining;
    gRingBuffer = pos;
    gUserSpecifiedBufferRemaining = pos + (gRingBufferNumSectors << 11);
    gUserSpecifiedBufferSizeRemaining -= gRingBufferNumSectors << 11;
    if (gUserSpecifiedBufferSizeRemaining < 0) {
        MovieClose();
        return 0x1F;
    }
    StSetRing(pos, gRingBufferNumSectors);
    StClearRing();
    StSetStream(gMovieColorMode == 1, 1, gEndFrameNumber, 0, 0);
    DecDCTReset(0);
    DecDCToutCallback(movieDrawDecodedStripOfMovieFrame);
    gMovieOpenFlag = 1;
    return 0;
}

/* Bulk sweep round 25: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* MovieResync: Calls StClearRing to resynchronise the streaming ring. */
void MovieResync(void)
{
    extern void StClearRing(void);
    StClearRing();
}

int32_t MovieRewind(void)
{
    extern uint8_t movieOpenFlag;
    extern uint32_t movieStateWord;
    extern uint8_t movieFlag19;
    extern uint8_t movieFlag1A;
    extern uint8_t movieFlag1B;
    extern uint8_t movieFlag1C;
    extern uint8_t movieFlag1E;
    extern int32_t movieRewindStream(uint32_t state);
    extern void movieClearDecoder(uint32_t mode);
    extern int32_t MovieClose(void);
    int32_t result;

    if (!movieOpenFlag)
        return 28;

    movieFlag19 = 1;
    movieFlag1A = 1;
    movieFlag1B = 0;
    movieFlag1C = 0;
    movieFlag1E = 1;
    result = movieRewindStream(movieStateWord);
    if (result) {
        MovieClose();
        return result;
    }
    movieClearDecoder(0);
    return 0;
}

/* MOVIE overlay routine (agent ovl-b). Function/global names are SYPHON.MAP
 * names; movieCdErrorText is authored (unnamed rodata). */
int32_t MoviePlayNextFrame(void)
{
    struct SF2CdErrorText {
        char text[7];
    };
    extern uint8_t gMovieOpenFlag;
    extern uint8_t gMustStartStreamingFlag;
    extern uint8_t gPauseFlag;
    extern uint8_t gStartOfMovieFlag;
    extern uint8_t gEndOfMovieFlag;
    extern uint8_t gMovieJustOpenedFlag;
    extern uint8_t gLoopFlag;
    extern SfAddress gEndOfMovieCallbackFunction;
    extern SfAddress gMovieFile;
    extern const struct SF2CdErrorText movieCdErrorText;
    extern int32_t movieStartStreaming(void);
    extern int32_t movieResetStreaming(SfAddress file);
    extern int32_t movieStepA_GetFrame(void);
    extern int32_t movieStepB_DrawFrame(void);
    extern int32_t MovieWaitTillFinishDrawFrame(void);
    extern int32_t MovieRewind(void);
    extern int32_t MoviePause(void);
    extern void MovieClose(void);
    extern void SysStopMovie(void);
    int32_t result;
    int32_t tries;
    if (!gMovieOpenFlag)
        return 28;
    if (gMustStartStreamingFlag && !gPauseFlag) {
        result = movieStartStreaming();
        if (result)
            goto close;
        gMustStartStreamingFlag = 0;
    }
    if (gStartOfMovieFlag && !gPauseFlag) {
        for (tries = 0; tries < 10; tries++) {
            gEndOfMovieFlag = 0;
            result = movieStepA_GetFrame();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
            result = movieResetStreaming(gMovieFile);
            if (result)
                goto close;
            result = movieStartStreaming();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
        }
        MovieClose();
        SysStopMovie();
        *(struct SF2CdErrorText *)cdError = movieCdErrorText;
started:
        gStartOfMovieFlag = 0;
        gMovieJustOpenedFlag = 0;
    }
    result = movieStepB_DrawFrame();
    if (result)
        goto close;
    if (!gPauseFlag) {
        result = movieStepA_GetFrame();
        if (result)
            goto close;
    }
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    if (!gEndOfMovieFlag)
        return 0;
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    result = MovieRewind();
    if (result)
        goto close;
    if (!gLoopFlag) {
        result = MoviePause();
        if (result)
            goto close;
    }
    gEndOfMovieFlag = 0;
    if (gEndOfMovieCallbackFunction && !gLoopFlag) {
        gEndOfMovieCallbackFunction = 0;
        MovieClose();
    }
    return 0;
close:
    MovieClose();
    return result;
}

/* MovieWaitTillFinishDrawFrame: January SYPHON.MAP name (128 bytes, directly before MoviePause in the map and in retail).
 * Returns 28 when no movie is open; otherwise spins a bounded busy-wait for the end-of-frame flag and then forces it set. */
int32_t MovieWaitTillFinishDrawFrame(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t movieFlag1A;
    uint32_t count = 0;
    uint32_t limit;
    int32_t done;

    if (movieOpenFlag == 0)
        return 28;
    if (movieFlag1A == 0) {
        limit = 1000000;
        done = 0;
        while (!done) {
            if (count++ > limit)
                break;
        }
        if (movieFlag1A == 0)
            movieFlag1A = 1;
    }
    return 0;
}

int32_t MoviePause(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t moviePausedFlag;
    extern uint32_t movieStreamWord;
    extern void moviePauseDisplay(int32_t mode);
    extern void moviePauseStream(int32_t mode, int32_t zero, uint32_t state);
    extern void movieSyncStream(void);

    if (!movieOpenFlag)
        return 28;
    if (moviePausedFlag)
        return 0;
    moviePauseDisplay(1);
    moviePauseStream(1, 0, movieStreamWord);
    movieSyncStream();
    moviePausedFlag = 1;
    return 0;
}

int32_t MovieClose(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t movieState[];
    extern void movieStopInput(void);
    extern void movieStopStream(void);
    extern void movieClearDecoder(uint32_t mode);
    extern void movieClearOutput(uint32_t mode);
    extern void movieFreeState(uint8_t *state);

    if (movieOpenFlag) {
        movieStopInput();
        movieStopStream();
        movieClearDecoder(0);
        movieClearOutput(0);
        movieFreeState(movieState);
        movieOpenFlag = 0;
    }
    return 0;
}
