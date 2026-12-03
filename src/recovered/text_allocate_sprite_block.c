#include "sf/recovered.h"

/* iTextAllocateSpriteBlock: SYPHON.MAP name; finds count free 16-byte sprite cache slots, wrapping once; ported from SF3 main-b. gcc-2.7.2-psx. */

uint8_t *iTextAllocateSpriteBlock(int32_t count)
{
    typedef struct SfTextSpriteBlock {
        int32_t used_00;
        int32_t opaque_04[3];
    } SfTextSpriteBlock;

    int32_t cur = mCurSpriteIndex;
    int32_t wrapped = 0;
    int32_t start = cur;
    SfTextSpriteBlock *block;
    int32_t i;

    do {
        if (count + cur >= 175) {
            if (wrapped)
                return 0;
            wrapped = 1;
            cur = 0;
        }
        block = &((SfTextSpriteBlock *)mTextSpriteCache)[cur];
        for (i = count - 1; i >= 0; i--) {
            if (block[i].used_00) {
                int32_t next = cur + i + 1;
                int32_t end = next + count;
                if (cur < start && next >= start)
                    return 0;
                cur = next;
                if (end >= 175 && start < count)
                    return 0;
                block = 0;
                break;
            }
        }
    } while (block == 0);
    mCurSpriteIndex = cur + count;
    return (uint8_t *)block;
}
