#include "sf/recovered.h"

#include "sf/recovered.h"

/* ObjectInitData: SYPHON.MAP name. Level-start reset of the object module tables: targetable list, flashlight
 * special-light data, the ten looping object sound blocks (fans use mode 2 on levels 18/20, vehicles on levels
 * 4/11) and the string/sound/hanging-string object tables. */
void ObjectInitData(void)
{
    typedef struct { int count; int id[3]; } TargetableList;
    typedef struct { int count; int16_t a[8]; int16_t b[8]; int16_t c[8]; uint8_t on[8]; int mode[8]; } SoundTable;
    typedef struct { int count; int16_t a[4]; int16_t b[4]; int c[4]; } StringTable;
    typedef struct { int count; int a[4]; int b[4]; } HStringInfo;
    extern uint8_t gNotKilledByMovingObject;
    extern TargetableList mObjectTargetableList;
    extern uint32_t mFlashlightData[];
    extern uint32_t mFallingCatwalkSndData[];
    extern uint32_t mFallingDebrisSndData[];
    extern uint32_t mFanSndData[];
    extern uint32_t mGenSndData[];
    extern uint32_t mSmallFireSndData[];
    extern uint32_t mMedFireSndData[];
    extern uint32_t mSirenSndData[];
    extern uint32_t mTgtSpecialSndData[];
    extern uint32_t mVehicleSndData[];
    extern uint32_t mWaterSndData[];
    extern SoundTable gObjectSoundTable;
    extern StringTable gObjectStringTable;
    extern HStringInfo mHStringObjectInfo;
    extern int16_t gSysInfo;
    extern void iObjectFlashlightShow(void);
    extern void iObjectFlashlightHide(void);
    int i;

    gNotKilledByMovingObject = 1;
    mObjectTargetableList.count = 0;
    for (i = 0; i < 3; i++) {
        mObjectTargetableList.id[i] = -1;
    }
    ObjectSpecialLightDataInit(mFlashlightData, (uint32_t)iObjectFlashlightShow, (uint32_t)iObjectFlashlightHide, 0);
    ObjectSoundBlockInit(mFallingCatwalkSndData);
    ObjectSoundBlockInit(mFallingDebrisSndData);
    if (gSysInfo == 18 || gSysInfo == 20) {
        mFanSndData[0] = 2;
    }
    ObjectSoundBlockInit(mFanSndData);
    ObjectSoundBlockInit(mGenSndData);
    ObjectSoundBlockInit(mSmallFireSndData);
    ObjectSoundBlockInit(mMedFireSndData);
    ObjectSoundBlockInit(mTgtSpecialSndData);
    ObjectSoundBlockInit(mSirenSndData);
    if (gSysInfo == 4 || gSysInfo == 11) {
        mVehicleSndData[0] = 2;
    }
    ObjectSoundBlockInit(mVehicleSndData);
    ObjectSoundBlockInit(mWaterSndData);
    gObjectSoundTable.count = 0;
    for (i = 0; i < 8; i++) {
        gObjectSoundTable.a[i] = -1;
        gObjectSoundTable.b[i] = -1;
        gObjectSoundTable.c[i] = 0;
        gObjectSoundTable.on[i] = 0;
        gObjectSoundTable.mode[i] = 4;
    }
    gObjectStringTable.count = 0;
    for (i = 0; i < 4; i++) {
        gObjectStringTable.a[i] = 0;
        gObjectStringTable.b[i] = 0;
        gObjectStringTable.c[i] = 0;
    }
    mHStringObjectInfo.count = 0;
    for (i = 0; i < 4; i++) {
        mHStringObjectInfo.a[i] = -1;
        mHStringObjectInfo.b[i] = -1;
    }
}


