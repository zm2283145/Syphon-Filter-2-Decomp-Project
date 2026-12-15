#include "sf/recovered.h"

#define TITLE_DATA __attribute__((section(".data")))
typedef struct TitleMenuEntry {
    int32_t value;
    void *text;
    void *auxiliary;
} TitleMenuEntry;
extern uint8_t mSavePromptString[];
extern uint8_t mNamerPromptString[];
extern uint8_t *mFilenameLettersPointers[8];
uint8_t *mQueryString TITLE_DATA = 0;
TitleMenuEntry mQueryEntries[2] TITLE_DATA = {
    {0, &mQueryString, 0}, {0, 0, 0},
};
int32_t mQueryType TITLE_DATA = 0;
void (*mQueryCallback)(void) TITLE_DATA = 0;
TitleMenuEntry mSaveEntries[2] TITLE_DATA = {
    {0, mSavePromptString, 0}, {1, 0, 0},
};
TitleMenuEntry mNamerEntries[2] TITLE_DATA = {
    {0, mNamerPromptString, 0}, {5, mFilenameLettersPointers, 0},
};
TitleMenuEntry mChooserEntries[9] TITLE_DATA = {{0}};
int32_t mContinueToNextLevel TITLE_DATA = 0;
int32_t mTitleMode TITLE_DATA = 15;
int32_t mTitleModeStackDepth TITLE_DATA = 0;
int32_t mCurItem[2] TITLE_DATA = {0, 0};
void (*mCardSuccessCallback)(void) TITLE_DATA = 0;
void (*mCardFailedCallback)(void) TITLE_DATA = 0;
