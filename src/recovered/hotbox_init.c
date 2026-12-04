#include "sf/recovered.h"

/* HotboxInit: SYPHON.MAP name by position (SF2 0x800A2E64, same 224-byte size, between FlushStreamRequests and HotboxCallback). Walks the sector's rotated boxes: type-1 boxes with the high bit set start an NPC hotbox generator (NPCInitHotBoxGenerator), type-2 boxes have their relative data offset (+0x44) relocated to an absolute address. */

void HotboxInit(int32_t sector)
{
    typedef struct SfHotboxRotBox {
        uint8_t type_00;
        uint8_t pad_01[67];
        int32_t data_44;
    } SfHotboxRotBox;

    extern void EGSDisplayGetSectorRotBoxList(int32_t sector, uint32_t *count, SfHotboxRotBox **list);

    extern void NPCInitHotBoxGenerator(int32_t id);
    uint32_t count;
    SfHotboxRotBox *list;
    uint32_t i;

    EGSDisplayGetSectorRotBoxList(sector, &count, &list);
    for (i = 0; i < count; i++) {
        SfHotboxRotBox *box = &list[i];
        int32_t type = box->type_00;

        if (type == 1 && (box->data_44 & 0x80000000))
            NPCInitHotBoxGenerator(box->data_44 & 0x7FFFFFFF);
        if (type == 2 && !(box->data_44 & 0x80000000))
            box->data_44 = (int32_t)((uint8_t *)box + (box->data_44 + 68));
    }
}
