/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[36];
} gXAScenes2 = {
    0x53434532, "SCENES2.XA;1", 0, 544, 15,
    {
        6240, 9312, 11360, 12960, 14272, 15360, 16320, 17248,
        18080, 18880, 19616, 20320, 20960, 21600, 22208, 22784,
        23328, 23840, 24352, 24832, 25312, 25760, 26176, 26592,
        26976, 27360, 27712, 28064, 28416, 28768, 29088, 29408,
        29728, 30048, 30368, 30656,
    }
};
