#include "sf/recovered.h"

void ObjectStopSong(int a, int b, int c, int owner, int song)
{
    extern void ObjectGetSong(int, int, int, int *, int *);
    extern void SysStopSong(int, int);
    extern void SysSoundStopPeriodicSong(int, int);
    ObjectGetSong(a, b, c, &owner, &song);
    if (owner != 0 || song != 13) {
        if (song != -1)
            SysStopSong(owner, song);
    } else {
        SysSoundStopPeriodicSong(0, 13);
    }
}
