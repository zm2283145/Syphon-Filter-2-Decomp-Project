/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[25];
} gXAScenes1 = {
    0x53434531, "SCENES1G.XA;1", 0, 377, 15,
    {
        8320, 11360, 13184, 14368, 15264, 16096, 16832, 17504,
        18112, 18656, 19168, 19648, 20096, 20544, 20960, 21344,
        21728, 22080, 22432, 22784, 23136, 23456, 23776, 24096,
        24416,
    },
};
