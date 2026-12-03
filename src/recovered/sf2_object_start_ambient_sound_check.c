#include "sf/recovered.h"

void ObjectStartAmbientSoundCheck(int a, int b, int c, int d, int e)
{
    extern void ObjectPlaySong(int, int, int, int, int, int, int);
    ObjectPlaySong(a, b, c, -1, -1, d, e);
}
