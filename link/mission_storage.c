/* Image-specific zero-initialized mission slots; never shared across OVLs. */
#include <stdint.h>

#if defined(SF_MISSION_COLO)
uint32_t mColoShake[17];
uint32_t mColoSmokeState;
#elif defined(SF_MISSION_DISCO)
uint32_t mDiscoState_1008;
#elif defined(SF_MISSION_GARAGE)
uint8_t SF2Mission_GarageFlag;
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
int32_t mTrainDropRetries_1C04;
#else
#error Select a reviewed mission storage layout
#endif
