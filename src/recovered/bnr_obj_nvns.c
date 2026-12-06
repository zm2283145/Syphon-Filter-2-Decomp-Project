#include "sf/recovered.h"

/* OBJ_NVNS.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_nvns_* section symbols. */

/* AUTHORED name: OBJ_NVNS.BNR +0x01E8 (no SYPHON.MAP symbol). NPC special string and its kind nibble; bal callers +0x30, +0x9C. */
void OBJ_NVNS_01E8(int32_t id, int32_t *kind, SfAddress *string)
{
    extern SfAddress NPCGetSpecialString(int32_t id, int32_t a);
    SfAddress text = NPCGetSpecialString(id, 0);
    int32_t value;
    *string = text;
    if (text) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
        uint8_t *npc = *(uint8_t **)(gobj + 0x1C);
        if (npc)
            value = (int32_t)(*(uint32_t *)(npc + 12) << 20) >> 28;
        else
            value = ((int32_t)(*(uint32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28) << 28) >> 28) + 5;
    } else
        value = -1;
    *kind = value;
}
