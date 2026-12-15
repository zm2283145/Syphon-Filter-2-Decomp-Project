#include "field_view.h"

_Static_assert(sizeof(mTitleMpMode) == 7 * 4 && sizeof(mMpPositions) == 2 * 4,
               "TITLE multiplayer mode and position slots");
FIELD_VIEW(D_80157004, mTitleMpMode, 4, 4);
FIELD_VIEW(D_80157008, mTitleMpMode, 8, 4);
FIELD_VIEW(D_80157020, mMpPositions, 4, 4);
