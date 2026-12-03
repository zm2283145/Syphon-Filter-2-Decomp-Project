#include "sf/recovered.h"

/* StringInteractObjectsRemaining / StringObjectiveObjectsRemaining: SYPHON.MAP names; "objects remaining"
   sub-objective messages (two message slots in mStringSubObjectiveInfo). gcc-2.7.2-psx. */

void StringInteractObjectsRemaining(char *buffer, char *plural, char *singular, int32_t count)
{
    typedef struct SfSubObjectiveString {
        int32_t string_00;
        char *format_04;
    } SfSubObjectiveString;
    extern SfSubObjectiveString mStringSubObjectiveInfo[];
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    int32_t slot = 2;
    int32_t i;

    sprintf(buffer, count < 2 ? singular : plural, count);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].string_00))
            slot = i;
        else if (mStringSubObjectiveInfo[i].format_04 == plural)
            TextRemoveString(mStringSubObjectiveInfo[i].string_00);
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].format_04 = plural;
        mStringSubObjectiveInfo[slot].string_00 = InterfaceMessage(0, buffer, 0);
    }
}

void StringObjectiveObjectsRemaining(char *buffer, const char *none, const char *many, const char *one, int32_t done, int32_t total)
{
    int32_t remaining = total;
    if (done != total) {
        remaining -= done;
    }
    if (remaining == total)
        sprintf(buffer, none, remaining);
    else if (remaining < 2)
        sprintf(buffer, one, remaining);
    else
        sprintf(buffer, many, remaining);
}

