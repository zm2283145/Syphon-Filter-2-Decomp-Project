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
