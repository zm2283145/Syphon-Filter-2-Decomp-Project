#include "field_view.h"

_Static_assert(sizeof(mModes) == 15 * 32 && sizeof(TitleModeEntry) == 32 &&
               __builtin_offsetof(TitleModeEntry, update) == 24 &&
               __builtin_offsetof(TitleModeEntry, leave) == 28 &&
               __builtin_offsetof(TitleModeEntry, flags) == 0, "TITLE mode fields");
FIELD_VIEW(D_80156C0C, mModes, 24, 4);
FIELD_VIEW(D_80156C10, mModes, 28, 4);
FIELD_VIEW(D_80156C74, mModes, 128, 4);
