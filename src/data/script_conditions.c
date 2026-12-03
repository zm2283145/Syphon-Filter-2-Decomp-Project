/* Level-script condition table (see docs/LEVEL_SCRIPTS.md): handler and two argument kinds.
 * Retail .data 0x801150FC-0x8011527C. Name from the prototype SYPHON.MAP; handler names are
 * prototype MAP names of the routines placed in retail; layout authored. */

typedef struct ScriptCondition {
    void *field0;
    short field1a;
    short field1b;
} ScriptCondition;

extern void ssXAIsDone();
extern void ssXAIsPlaying();
extern void ssNpcIsEnabled();
extern void ssNpcIsAlive();
extern void ssVarIsEqual();
extern void ssTimerIsEqual();
extern void ssObjectiveIsCompleted();
extern void ssObjectiveIsEnabled();
extern void ssVarIsZero();
extern void ssGeneratorIsEmpty();
extern void ssGeneratorIsInactive();
extern void ssGeneratorIsDead();
extern void ssVarIsGreaterThan();
extern void ssVarIsLessThan();
extern void ssGabeIsNear();
extern void ssObjectiveIsFailed();
extern void ssParameterIsFailed();
extern void ssNpcIsIncapacitated();
extern void ssVarIsNonZero();
extern void ssBoxIsInUse();
extern void ssNpcIsDead();
extern void ssNpcTargetIsLOS();
extern void ssProbIsPct();
extern void ssNpcIsActive();
extern void ssGabeIsRunning();
extern void ssGabeIsCrouching();
extern void ssGabeIsWalking();
extern void ssGabeIsClimbing();
extern void ssDATAIsEqual();
extern void ssTHISIsEqual();
extern void ssHARD();
extern void ssNpcIsDown();
extern void ssModelIsLoaded();
extern void ssWeaponIsEqual();
extern void ssCheatIsEnabled();
extern void func_800B0B14();

ScriptCondition ssCondArray[48] = {
    { ssXAIsPlaying, 11, 255 },
    { ssXAIsDone, 11, 255 },
    { ssNpcIsEnabled, 0, 255 },
    { ssNpcIsAlive, 0, 255 },
    { ssVarIsEqual, 4, 254 },
    { ssTimerIsEqual, 10, 254 },
    { ssObjectiveIsCompleted, 13, 255 },
    { ssVarIsZero, 4, 255 },
    { ssGeneratorIsEmpty, 1, 255 },
    { ssGeneratorIsInactive, 1, 255 },
    { ssGeneratorIsDead, 1, 255 },
    { ssVarIsGreaterThan, 4, 254 },
    { ssVarIsLessThan, 4, 254 },
    { ssGabeIsNear, 0, 254 },
    { ssObjectiveIsEnabled, 13, 255 },
    { ssObjectiveIsFailed, 13, 255 },
    { ssParameterIsFailed, 14, 255 },
    { ssNpcIsIncapacitated, 0, 255 },
    { ssVarIsNonZero, 4, 255 },
    { ssBoxIsInUse, 3, 255 },
    { ssDATAIsEqual, 26, 255 },
    { ssNpcIsDead, 0, 255 },
    { ssNpcTargetIsLOS, 0, 255 },
    { ssProbIsPct, 254, 255 },
    { ssNpcIsActive, 0, 255 },
    { ssGabeIsRunning, 255, 255 },
    { ssGabeIsWalking, 255, 255 },
    { ssGabeIsCrouching, 255, 255 },
    { ssDATAIsEqual, 27, 255 },
    { ssTHISIsEqual, 0, 255 },
    { ssHARD, 255, 255 },
    { ssNpcIsDown, 0, 255 },
    { ssDATAIsEqual, 18, 255 },
    { ssModelIsLoaded, 28, 255 },
    { ssGabeIsClimbing, 255, 255 },
    { ssDATAIsEqual, 254, 255 },
    { ssWeaponIsEqual, 4, 16 },
    { ssCheatIsEnabled, 36, 255 },
    { func_800B0B14, 255, 255 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
