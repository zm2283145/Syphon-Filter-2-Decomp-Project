/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[25];
} gXAScenes1 = {
    0x53434531, "SCENES1F.XA;1", 0, 377, 15,
    {
        8352, 11392, 13152, 14336, 15232, 16032, 16672, 17248,
        17760, 18240, 18688, 19136, 19552, 19936, 20320, 20672,
        21024, 21344, 21664, 21984, 22272, 22560, 22848, 23136,
        23424,
    },
};
