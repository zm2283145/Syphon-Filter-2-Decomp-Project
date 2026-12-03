#include "sf/recovered.h"

void ObjectSndGenStop(int object, unsigned char *sound)
{
    extern void SysStopSong(int, int);
    int song = sound[1] & 0x7f;
    if (song) {
        SysStopSong(object, song);
        sound[1] &= 0x80;
    }
}
