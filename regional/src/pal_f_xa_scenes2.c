/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[36];
} gXAScenes2 = {
    0x53434532, "SCENES2F.XA;1", 0, 544, 15,
    {
        6240, 9312, 11328, 12928, 14240, 15328, 16288, 17184,
        18016, 18784, 19520, 20224, 20864, 21472, 22048, 22592,
        23104, 23616, 24096, 24544, 24992, 25408, 25824, 26208,
        26592, 26944, 27296, 27648, 27968, 28288, 28608, 28896,
        29184, 29472, 29760, 30048,
    },
};
