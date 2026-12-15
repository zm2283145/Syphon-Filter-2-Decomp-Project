#include "field_view.h"

/* Consumer names describe the retail uses of this provisional data layout. */
_Static_assert(sizeof(mTitleCheatKeys) == 48 &&
               __builtin_offsetof(TitleCheatKeys, disabled) == 8 &&
               __builtin_offsetof(TitleCheatKeys, limits) == 20 &&
               __builtin_offsetof(TitleCheatKeys, reserved) == 28 &&
               __builtin_offsetof(TitleCheatKeys, sequence) == 36, "TITLE input fields");
FIELD_VIEW(titleDemoMovieIndex, mTitleCheatKeys, 8, 4);
FIELD_VIEW(titlePreviousButtons, mTitleCheatKeys, 12, 8);
FIELD_VIEW(titleButtonRepeat, mTitleCheatKeys, 20, 8);
FIELD_VIEW(D_80157100, mTitleCheatKeys, 28, 8);
FIELD_VIEW(D_80157108, mTitleCheatKeys, 36, 9);
