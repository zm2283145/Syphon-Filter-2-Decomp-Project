#include "sf/recovered.h"

/* ssGobjUseTerrainModel: SYPHON.MAP name by position (follows ssModelOpCallback, precedes ssSectorOp as in SF2; SF3 body is 188 B, SF2's 276 B has an extra EGSDebugAssert path). Points a gobj's model record at a terrain sector model: copies the 32-byte header, stores the kseg0 HMD pointer (id -1 at +2) and sets model flags 0x09000000 / clears 0x04000000. Index-first address keeps retail's addu order. */

void ssGobjUseTerrainModel(uint16_t id, int32_t index)
{
    typedef struct SfTmModel32 {
        int32_t word[8];
    } SfTmModel32;

    typedef struct SfTmModel {
        SfTmModel32 head_00;
        uint8_t *hmd_20;
        uint8_t *hmd2_24;
        uint32_t flags_28;
    } SfTmModel;

    extern uint8_t *gTerrSector;
    uint8_t **entry = (uint8_t **)((uint32_t)(index << 6) + (uint32_t)gTerrSector);
    SfTmModel *src = *(SfTmModel **)(*entry + 16);
    uint8_t *hmd = (uint8_t *)((uint32_t)src->hmd_20 | 0x80000000);
    SfTmModel *model = *(SfTmModel **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 16);

    *(int16_t *)(hmd + 2) = -1;
    model->hmd_20 = hmd;
    model->head_00 = (*(SfTmModel **)(*entry + 16))->head_00;
    model->flags_28 = (model->flags_28 & ~0x04000000) | 0x09000000;
}