/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[36];
} gXAScenes2 = {
    0x53434532, "SCENES2G.XA;1", 0, 544, 15,
    {
        6592, 9568, 11648, 13248, 14560, 15680, 16704, 17632,
        18496, 19296, 20064, 20768, 21472, 22112, 22720, 23328,
        23904, 24448, 24960, 25472, 25952, 26432, 26880, 27328,
        27744, 28128, 28512, 28896, 29248, 29600, 29952, 30304,
        30624, 30944, 31264, 31584,
    },
};
