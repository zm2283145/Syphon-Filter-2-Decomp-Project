/* Image-specific zero-initialized mission slots; never shared across OVLs. */
#include <stdint.h>

/* GameCameraShakeStart uses the caller's record for a negative magnitude.
 * Its independent camera pool advances by 68 bytes. */
struct CameraShake {
    uint8_t active, pad[3];
    int32_t magnitude, duration, amplitude[4];
    uint32_t frame;
    uint8_t ownFrame[20];
    int32_t position[3], hasParent;
};
_Static_assert(sizeof(struct CameraShake) == 68, "camera shake stride");

#if defined(SF_MISSION_ARENA1)
int32_t arena1Word_8014C9A8, mRandXAFlags, mDeadGobj;
#elif defined(SF_MISSION_COLO)
struct CameraShake mColoShake;
uint32_t mColoSmokeState, mColoState_C964;
int32_t mColoShakeOrigin[4];
uint8_t colo_fixed_origin, mColoTimerRunning;
#elif defined(SF_MISSION_DISCO)
uint32_t mDiscoState_1008;
#elif defined(SF_MISSION_GARAGE)
uint8_t SF2Mission_GarageFlag;
int32_t garageSourceIndex, garageSecondaryIndex;
uint8_t garageByte_8014C920, garagePathStart, garagePathEnd, garageModeFlag;
uint8_t garageFacingFlag, garageDelayCount;
int16_t garageDamageAmount;
uint32_t garagePathData, garagePathPose[4];
#elif defined(SF_MISSION_HWAY)
uint32_t mHwayLights_1DE8[5][11], mHwayPolys_2840[72][12];
uint32_t mHwayFrames_18F8[72][3], mHwayLights_1C58[9][11], mHwayFrames_1EC8[9];
/* iHwayUpdate visits 72 items. The interrupt initializes the position
 * and direction vectors at the same index, each with a 16-byte stride. */
int32_t mHwayDirections_1F40[72][4], mHwayPositions_23C0[72][4];
int32_t mHwayLightId_1EF0[9], mHwayLightState_1F18[9];
uint8_t mHwayFlag_1EC4, mHwayFlag_1EC5;
__asm__(".globl mHwayLight_1E98\n.set mHwayLight_1E98, mHwayLights_1DE8 + 176\n"
        ".size mHwayLight_1E98, 44\n"
        ".globl mHwayPlayerFrame_1E9C\n.set mHwayPlayerFrame_1E9C, mHwayLights_1DE8 + 180\n"
        ".size mHwayPlayerFrame_1E9C, 4");
#elif defined(SF_MISSION_LABS1)
uint32_t mLabs1Tick_258;
int16_t mLabs1Speed_25C, mLabs1Size_25E, mLabs1Shade_260, mLabs1Value_262;
#elif defined(SF_MISSION_MOSCOW3)
struct Moscow3LightEntry {
    int16_t object, active, x, z;
};
struct Moscow3LightEntry mMoscow3Lights[4];
int32_t moscow3SavedX, moscow3SavedZ;
int16_t numRemainingLights, mMoscow3ActorIndex;
uint8_t moscow3MovedTarget;
#elif defined(SF_MISSION_RAIN)
int16_t OBJ_RAIN_D_0F80, OBJ_RAIN_D_0F88;
#elif defined(SF_MISSION_TRAIN)
struct CameraShake mTrainShake_1BC0;
int32_t mTrainDropRetries_1C04;
#elif defined(SF_MISSION_TRAIN2)
struct CameraShake mShakeInfo;
#else
#error Select a reviewed mission storage layout
#endif
