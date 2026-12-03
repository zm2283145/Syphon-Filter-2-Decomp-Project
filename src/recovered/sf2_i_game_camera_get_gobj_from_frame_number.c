#include "sf/recovered.h"

int iGameCameraGetGobjFromFrameNumber(char *camera, int number)
{
    extern int iGameCameraGetFrameFromFrameNumber(char *, int);
    int result = 0;
    int frame = iGameCameraGetFrameFromFrameNumber(camera, number);
    int first = 0;
    int second = 0;
    char *gobj = *(char **)(camera + 0xdc);
    if (gobj)
        first = *(int *)(*(char **)(gobj + 8) + 12);
    if (*(char **)(camera + 0xe0))
        second = *(int *)(*(char **)(*(char **)(camera + 0xe0) + 8) + 12);
    if (first && frame == first)
        result = (int)gobj;
    else if (second && frame == second)
        result = *(int *)(camera + 0xe0);
    return result;
}
