#include "sf/recovered.h"

void ObjectStopAmbientSoundCheck(int a, int b, int c)
{
    extern void ObjectStopSong(int, int, int, int, int);
    ObjectStopSong(a, b, c, -1, -1);
}
