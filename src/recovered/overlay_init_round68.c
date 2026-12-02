#include "sf/recovered.h"

int32_t SpriteSetupInterface(uint8_t *object)
{
    extern SfAddress spriteInterfaceTable_80168954[];
    extern int32_t InitCallee_80165DE8(uint8_t *object, SfAddress image, void *out);
    extern int32_t InitCallee_8002576C(void *out);
    extern void InitCallee_80165E48(void *out, int32_t index);
    extern void InitCallee_80165D48(void *out);
    uint8_t scratch[0x30];
    int32_t index;
    SfAddress *table;
    int32_t status = 0;
    index = 0;
    table = spriteInterfaceTable_80168954;
    for (; index < 0x43; index++) {
        status = InitCallee_80165DE8(object, *table, scratch);
        if ((uint8_t)status) {
            if (InitCallee_8002576C(scratch)) {
                status = 0;
            }
            InitCallee_80165E48(scratch, index);
            if (index == 0) {
                InitCallee_80165D48(scratch);
            }
        }
        ++table;
    }
    return (uint8_t)status;
}
