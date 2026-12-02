#include "sf/recovered.h"

void iExecuteMpOptions(int player)
{
    extern int32_t mCurItem[];
    extern void iKillCursor(int);
    extern void iTitlePushMode(int);
    extern uint8_t *mData;
    extern int iCardCheckError(int);
    extern uint8_t mSettingsExist;
    extern void *mSettingsFile;
    extern void iQuery(void *, int, int, void (*)(int));
    extern void iLoadSettings(int);

    if (mCurItem[player] == 6) {
        int32_t state;
        iKillCursor(0);
        iKillCursor(1);
        iTitlePushMode(14);
        state = *(int32_t *)(mData + 0x9A7C);
        if (state == 1)
            goto one;
        if (state == 0)
            goto zero;
        if (state == 2)
            goto two;
        goto zero;
one:
        iCardCheckError(1);
        goto done;
two:
        iCardCheckError(2);
        goto done;
zero:
        if (mSettingsExist)
            goto settings;
        iQuery(mSettingsFile, 2, 0, iLoadSettings);
        goto done;
settings:
        iLoadSettings(1);
done:
        ;
    }
}
