#include "sf/recovered.h"

void iSetupMpMain(void)
{
    typedef struct TitleDataView {
        uint8_t unknown[0x8004];
        int32_t mp_window;
    } TitleDataView;
    extern char *mStrings[];
    extern char mMpScoreString[32], mMpTimeString[32];
    extern TitleDataView *mData;
    char buffer[32];
    int window;

    sprintf(buffer, mStrings[45], 100);
    sprintf(mMpScoreString, mStrings[41], buffer);
    sprintf(buffer, mStrings[46], 100);
    sprintf(mMpTimeString, mStrings[42], buffer);
    window = TextAddWindow(-72, -27, 144, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->mp_window = window;
}
