/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[25];
} gXAScenes1 = {
    0x53434531, "SCENES1S.XA;1", 0, 377, 15,
    {
        8352, 11360, 13152, 14368, 15264, 16064, 16736, 17344,
        17888, 18400, 18880, 19328, 19744, 20160, 20544, 20896,
        21248, 21600, 21952, 22272, 22592, 22912, 23232, 23552,
        23840,
    },
};
