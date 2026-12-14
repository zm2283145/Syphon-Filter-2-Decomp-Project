/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[25];
} gXAScenes1 = {
    0x53434531, "SCENES1.XA;1", 0, 377, 15,
    {
        8352, 11360, 13120, 14368, 15296, 16096, 16768, 17376,
        17920, 18432, 18912, 19360, 19808, 20224, 20608, 20992,
        21344, 21696, 22048, 22368, 22688, 23008, 23328, 23648,
        23936,
    }
};
