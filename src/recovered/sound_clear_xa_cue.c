#include "sf/recovered.h"

void snd_ClearXACue(void)
{
    typedef struct SfXACueView {
        uint32_t word_00;
        uint32_t active_04;
        uint32_t word_08[6];
    } SfXACueView;
    extern SfXACueView TheCue[];
    extern SfXACueView *CueNextRead;
    extern SfXACueView *CueNextWrite;
    int32_t i;
    for (i = 7; i >= 0; i--) {
        TheCue[i].active_04 = 0;
    }
    CueNextRead = TheCue;
    CueNextWrite = TheCue;
}
