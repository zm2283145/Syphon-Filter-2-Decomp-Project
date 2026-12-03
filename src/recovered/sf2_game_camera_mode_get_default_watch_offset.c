#include "sf/recovered.h"

void GameCameraModeGetDefaultWatchOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 1), offset);
}
