#include "sf/recovered.h"

int ObjectSndGenStart(int a, int b, uint8_t *obj)
{
    extern uint8_t *gameObjectsInfo;
    extern short ObjectPlaySong(int song, int volume, int loop, int a, int b, uint8_t *obj, int c);
    int handle = obj[1] & 0x7F;

    if (handle == 0) {
        int song = (short)ObjectPlaySong((gameObjectsInfo + *(short *)(obj + 2) * 76)[42], *(short *)((gameObjectsInfo + *(short *)(obj + 2) * 76) + 74), 1, a, b, obj[38] != 17 ? obj : 0, 0);
        if (song != -1) {
            obj[1] = (obj[1] & 0x80) | (song & 0x7F);
        }
        handle = song;
    }
    return handle;
}
