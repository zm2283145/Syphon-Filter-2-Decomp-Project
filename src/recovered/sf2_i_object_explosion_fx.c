#include "sf/recovered.h"

void iObjectExplosionFX(int object, int song, int intensity)
{
    extern char *gPlayerInfo;
    extern void SysPlaySong(int, int, int, int);
    extern int gExploShakeVector[];
    extern void GameCameraShakeStart(int, int, int, int, int *, int, int);
    int camera = *(int *)(*(char **)(gPlayerInfo + 0x20) + 0xe0);
    SysPlaySong(1, song, 0, object);
    GameCameraShakeStart(camera, 0, intensity, 1, gExploShakeVector, 0, 0);
}
