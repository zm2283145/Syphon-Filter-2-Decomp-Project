#include "sf/recovered.h"

void FaceListGobjInit(void *gobj)
{
    /* Internal init-overlay helpers identified by their retail call targets. */
    extern void FaceListGobjStageOne(void *gobj);
    extern void FaceListGobjStageTwo(void *gobj);
    FaceListGobjStageOne(gobj);
    FaceListGobjStageTwo(gobj);
}

/* The two 32-bit fields in the sniper's attached state start at +0x25C. */
void SniperGobjInit(uint8_t *gobj)
{
    volatile SfAddress *slot = (volatile SfAddress *)(gobj + 0x20);
    *(int32_t *)(uintptr_t)(*slot + 0x25C) = 0x33B;
    *(int32_t *)(uintptr_t)(*slot + 0x260) = 0x33B;
}

void NIGHTVISIONObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNightVisionGobjID;
    gNightVisionGobjID = id;
    gobj[0x27] = 0;
    gobj[0x24] &= 0xFD;
}

void NIGHTVISIONSTRINGSObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    gNPCNightVisionStringsGobjID = id;
    gobj[0x27] = 0;
}
