/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[36];
} gXAScenes2 = {
    0x53434532, "SCENES2I.XA;1", 0, 544, 15,
    {
        6240, 9312, 11360, 12960, 14272, 15360, 16320, 17248,
        18080, 18848, 19584, 20288, 20928, 21536, 22144, 22720,
        23264, 23776, 24288, 24768, 25216, 25664, 26080, 26496,
        26880, 27264, 27616, 27968, 28320, 28672, 28992, 29312,
        29632, 29952, 30240, 30528,
    },
};
