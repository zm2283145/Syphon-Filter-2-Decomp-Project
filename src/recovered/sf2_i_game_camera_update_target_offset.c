#include "sf/recovered.h"

void iGameCameraUpdateTargetOffset(void)
{
    typedef struct SfCameraOffset16 { int word[4]; } SfCameraOffset16;
    extern SfCameraOffset16 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    SfCameraOffset16 offsets[7];
    offsets[1] = sf_iGameCameraUpdateTargetOffset_default_8010940c;
}
