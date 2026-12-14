/* snd_RegisterXABlockWithLoc writes baseSector. snd_PlayXAStream
 * uses baseSector directly for chunk zero, then offsets[chunk - 1]. */
struct {
    unsigned int tag;
    char filename[128];
    unsigned int baseSector, streamCount, streamsPerChunk;
    unsigned int offsets[15];
} gXATrash = {
    0x54524153, "TRASH.XA;1", 0, 240, 15,
    {
        480, 1088, 1632, 2272, 2880, 3424, 4032, 4608,
        5152, 5856, 6496, 7104, 7584, 8128, 8608,
    }
};
