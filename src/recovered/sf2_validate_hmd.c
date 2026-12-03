#include "sf/recovered.h"

int ValidateHMD(int index)
{
    SfAddress gobj = gGobjArray[index];
    int valid = 0;
    if (gobj != 0)
        valid = *(int *)(gobj + 12) != 0;
    return valid;
}
