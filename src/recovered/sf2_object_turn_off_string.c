#include "sf/recovered.h"

void ObjectTurnOffString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern void TextRemoveString(int32_t id);
    int32_t count = mHStringObjectInfo.count;
    uint8_t found;
    int32_t i, j, k;

    if (count > 0) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (mHStringObjectInfo.object_id[i] == object[1]) {
                if (mHStringObjectInfo.string_id[i] != -1)
                    TextRemoveString(mHStringObjectInfo.string_id[i]);
                found = 1;
            }
        }
        if (found) {
            count = --mHStringObjectInfo.count;
            for (j = i, k = i + 1; j < count; j++, k++) {
                mHStringObjectInfo.object_id[j] = mHStringObjectInfo.object_id[k];
                mHStringObjectInfo.string_id[j] = mHStringObjectInfo.string_id[k];
            }
            mHStringObjectInfo.object_id[count] = -1;
            mHStringObjectInfo.string_id[count] = -1;
        }
    }
}


