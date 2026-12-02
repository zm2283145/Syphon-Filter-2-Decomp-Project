#include "sf/recovered.h"

/* Fifteen initialized pointers to 40-byte file-list records in BSS. */
extern uint8_t mFileList[][40];
uint8_t *mFilenameArray[15] = {
    mFileList[0], mFileList[1], mFileList[2], mFileList[3], mFileList[4],
    mFileList[5], mFileList[6], mFileList[7], mFileList[8], mFileList[9],
    mFileList[10], mFileList[11], mFileList[12], mFileList[13], mFileList[14],
};
