#include "field_view.h"

_Static_assert(sizeof(TitleMenuEntry) == 12 &&
               __builtin_offsetof(TitleMenuEntry, text) == 4 &&
               __builtin_offsetof(TitleMenuEntry, auxiliary) == 8, "TITLE entry fields");
FIELD_VIEW(D_80156B28, mQueryEntries, 12, 4);
FIELD_VIEW(D_80156B2C, mQueryEntries, 16, 4);
FIELD_VIEW(D_80156B68, mNamerEntries, 20, 4);
FIELD_VIEW(D_80156BE8, mCurItem, 4, 4);
