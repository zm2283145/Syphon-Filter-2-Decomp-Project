/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[25];
} gXAScenes1 = {
    0x53434531, "SCENES1I.XA;1", 0, 377, 15,
    {
        8352, 11360, 13152, 14400, 15328, 16128, 16800, 17408,
        17952, 18464, 18944, 19392, 19840, 20256, 20640, 21024,
        21376, 21728, 22080, 22400, 22720, 23040, 23360, 23648,
        23936,
    },
};
