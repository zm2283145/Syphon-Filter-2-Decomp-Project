#include "sf/recovered.h"

void PlayerCameraModeCAS(int16_t actorIndex, int32_t event)
{
    typedef union {
        int32_t n[4];
        uint32_t u[4];
    } CameraVector;
    extern uint8_t *gPlayerInfo, *gOtherPlayerInfo;
    extern const CameraVector D_80109E58, D_80109E68, D_80109E78;
    extern void JoystickSetCamtrollerModeHang(uint8_t *, uint8_t, uint8_t);
    extern void EGSDisplayDeleteAnim(void *, void *);
    extern void EGSDisplayAddAnim(void *, void *);
    extern void CameraSetTarget(uint8_t *, void *);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *, CameraVector *, CameraVector *, CameraVector *, uint8_t);
    extern void gameCameraSetFollowSpringiness(uint8_t *, CameraVector *, void *, CameraVector *, CameraVector *, uint8_t);
    extern void GameCameraPushStackValue(uint8_t *, int32_t, int32_t, uint8_t);
    extern void GameCameraPopStackValue(uint8_t *, int32_t, uint8_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void JoystickSetCamtrollerModeInteraction(uint8_t *, int32_t, uint8_t *, CameraVector *, void *, uint32_t);
    extern void MovementGobjRequestTeleport(uint8_t *, void *);
    extern void movementExecuteResetFunction_ByDirection(void (*)(uint8_t *, void *), uint8_t *, CameraVector *, CameraVector *, int32_t);
    extern void JoystickCameraRequestCutToBehind(uint8_t *);
    struct {
        CameraVector position, maxAcceleration, springiness, mask;
        CameraVector anchor, offset, forward, normal;
    } frame;
    register uint8_t *actor __asm__("$16");
    register uint8_t *target __asm__("$17");
    register uint8_t *camera __asm__("$18");
    register uint8_t *turnContext __asm__("$19");
    register int32_t mode __asm__("$6");
    register int32_t eventArg __asm__("$5") = event;
    register int32_t eventIndex __asm__("$5");
    register uint8_t *info __asm__("$5");
    register int32_t index __asm__("$4") = actorIndex;

#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define W32(base, offset) (*(int32_t *)((base) + (offset)))
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define CAMERA_EVENT(value) case ((value) - 27)
    actor = (uint8_t *)gGobjArray[index];
    __asm__("move\t%0,%1" : "=r"(mode) : "r"(eventArg), "r"(actor));
    info = PTR(actor, 32);
    turnContext = info + 228;
    if (index < 0 || (actor != gPlayerInfo && actor != gOtherPlayerInfo))
        return;
    __asm__("" : "=r"(info), "=r"(turnContext) : "0"(info), "1"(turnContext));
    camera = PTR(info, 224);
    KEEP(camera);
    eventIndex = mode - 27;
    KEEP(eventIndex);
    switch (eventIndex) {
    CAMERA_EVENT(28):
    CAMERA_EVENT(29):
    CAMERA_EVENT(32):
    CAMERA_EVENT(94):
        __asm__("" : : "r"(eventIndex));
        JoystickSetCamtrollerModeHang(actor, 1, 0);
        break;
    CAMERA_EVENT(33):
    CAMERA_EVENT(34):
    CAMERA_EVENT(63):
    CAMERA_EVENT(69):
        __asm__("" : : "r"(eventIndex));
        JoystickSetCamtrollerModeHang(actor, 0, 0);
        break;
    CAMERA_EVENT(27): {
        register uintptr_t tag __asm__("$5") = *(uintptr_t *)(actor + 16);
        register uint32_t low __asm__("$2");
        register uint32_t bit __asm__("$4");
        register uint32_t byteOffset __asm__("$2");
        register uint32_t mask __asm__("$3");
        register uint32_t flags __asm__("$2");
        __asm__("" : : "r"(tag) : "$4");
        low = tag & 3;
        bit = 36;
        if (low) {
            low *= 8;
            KEEP(low);
            bit = low + 36;
            tag &= ~3U;
        }
        __asm__("" : "=r"(bit), "=r"(tag) : "0"(bit), "1"(tag));
        byteOffset = ((int32_t)bit >> 5);
        bit &= 31;
        mask = 1;
        __asm__("" : "=r"(byteOffset), "=r"(bit), "=r"(mask) : "0"(byteOffset), "1"(bit), "2"(mask));
        flags = ((uint32_t *)tag)[byteOffset];
        KEEP(flags);
        mask <<= bit;
        KEEP(mask);
        if (flags & mask)
            EGSDisplayDeleteAnim(PTR(PTR(PTR(actor, 32), 224), 0), PTR(actor, 8));
        break;
    }
    CAMERA_EVENT(123): {
        register int32_t yes __asm__("$16");
        frame.position = D_80109E58;
        frame.maxAcceleration = D_80109E68;
        frame.springiness = D_80109E78;
        __asm__("" : : "m"(frame.springiness));
        yes = 1;
        frame.mask.n[0] = yes;
        frame.mask.n[1] = 0;
        frame.mask.n[2] = 0;
        *(CameraVector *)(camera + 176) = frame.position;
        *(CameraVector *)(camera + 196) = frame.mask;
        camera[212] = 1;
        CameraSetTarget(PTR(camera, 164) + 2592, camera + 168);
        frame.mask.n[0] = yes;
        frame.mask.n[1] = yes;
        frame.mask.n[2] = yes;
        gameCameraSetFollowMaxAcceleration(camera, &frame.maxAcceleration, &frame.maxAcceleration, &frame.mask, yes);
        gameCameraSetFollowSpringiness(camera, &frame.springiness, 0, &frame.springiness, &frame.mask, yes);
        GameCameraPushStackValue(camera, 0, 1, 0);
        GameCameraPushStackValue(camera, 0, 3, 0);
        break;
    }
    CAMERA_EVENT(124):
        GameCameraPopStackValue(camera, 1, 0);
        GameCameraPopStackValue(camera, 3, 0);
        EGSDisplayAddAnim(PTR(PTR(PTR(actor, 32), 224), 0), PTR(actor, 8));
        PTR(actor, 8)[8] &= 0xEF;
        break;
    CAMERA_EVENT(131): {
        int32_t targetIndex;
        register int16_t *facing __asm__("$3");
        register int32_t targetY __asm__("$9");
        uint8_t *targetInfo = PTR(actor, 32);
        targetIndex = W32(targetInfo, 20);
        if (targetIndex == -1) {
            CASRequestAction(S16(actor, 2), 117);
            break;
        }
        if (W32(PTR(targetInfo, 224), 308) == 13)
            goto cutBehind;
        target = (uint8_t *)gGobjArray[targetIndex];
        frame.anchor = *(CameraVector *)PTR(target, 12);
        facing = (int16_t *)PTR(PTR(target, 8), 12);
        {
            register uint32_t *from __asm__("$4");
            register uint32_t *to __asm__("$5");
            register int32_t component __asm__("$2");
            register int32_t z __asm__("$3");
            component = facing[2];
            __asm__("la\t%0,%1" : "=r"(from) : "m"(frame.forward), "r"(component));
            frame.forward.n[0] = component;
            component = facing[5];
            __asm__("la\t%0,%1" : "=r"(to) : "m"(frame.normal), "r"(component));
            frame.forward.n[1] = component;
            __asm__("" : : "m"(frame.forward.n[1]));
            z = facing[8];
            __asm__("" : "=r"(component), "=r"(z) : "0"(component), "1"(z));
            frame.forward.n[1] = -component;
            frame.forward.n[2] = z;
            GTEMath_VectorNormal(from, to);
        }
        if (target != gPlayerInfo && target != gOtherPlayerInfo)
            npcCrouchRelease(target);
        frame.offset.n[0] = EGSMathFIXMul(frame.normal.n[0], 160);
        frame.offset.n[1] = EGSMathFIXMul(frame.normal.n[1], 160);
        {
            register int32_t offsetZ __asm__("$2") = EGSMathFIXMul(frame.normal.n[2], 160);
            register uint8_t *setupActor __asm__("$4");
            register int32_t setupFlag __asm__("$5");
            register uint8_t *setupTarget __asm__("$6");
            register CameraVector *setupPosition __asm__("$7");
            register int32_t anchorX __asm__("$3");
            register int32_t offsetX __asm__("$8");
            register int32_t originalY __asm__("$9");
            register int32_t adjustedY __asm__("$3");
            register int32_t adjustedZ __asm__("$8");
            register uint32_t setupStyle __asm__("$2");
            __asm__("" : "=r"(offsetZ) : "0"(offsetZ) : "memory");
            setupActor = actor;
            setupFlag = 1;
            setupTarget = target;
            __asm__("" : "=r"(setupActor), "=r"(setupFlag), "=r"(setupTarget) : "0"(setupActor), "1"(setupFlag), "2"(setupTarget));
            anchorX = frame.anchor.n[0];
            offsetX = frame.offset.n[0];
            originalY = frame.anchor.n[1];
            __asm__("" : "=r"(anchorX), "=r"(offsetX), "=r"(originalY) : "0"(anchorX), "1"(offsetX), "2"(originalY));
            setupPosition = &frame.position;
            KEEP(setupPosition);
            frame.offset.n[2] = offsetZ;
            __asm__("" : : "m"(frame.offset.n[2]));
            frame.position.n[0] = anchorX + offsetX;
            __asm__("" : : "m"(frame.position.n[0]));
            adjustedY = originalY + frame.offset.n[1];
            adjustedZ = frame.anchor.n[2] + offsetZ;
            __asm__("" : "=r"(adjustedY), "=r"(adjustedZ) : "0"(adjustedY), "1"(adjustedZ));
            targetY = originalY + 320;
            KEEP(targetY);
            setupStyle = 1;
            __asm__("" : "=r"(setupStyle) : "0"(setupStyle));
            frame.position.n[1] = adjustedY;
            frame.position.n[2] = adjustedZ;
            __asm__("" : : "m"(frame.position));
            frame.position.n[1] = targetY;
            JoystickSetCamtrollerModeInteraction(setupActor, setupFlag, setupTarget, setupPosition, turnContext, setupStyle);
        }
        frame.normal.n[0] = -frame.normal.n[0];
        frame.normal.n[1] = -frame.normal.n[1];
        frame.normal.n[2] = -frame.normal.n[2];
        frame.offset.n[0] = EGSMathFIXMul(frame.normal.n[0], 64);
        frame.offset.n[1] = EGSMathFIXMul(frame.normal.n[1], 64);
        frame.offset.n[2] = EGSMathFIXMul(frame.normal.n[2], 64);
        frame.position.n[0] = frame.anchor.n[0] + frame.offset.n[0];
        frame.position.n[1] = frame.anchor.n[1] + frame.offset.n[1];
        frame.position.n[2] = frame.anchor.n[2] + frame.offset.n[2];
        __asm__("" : : "m"(frame.position));
        frame.position.n[1] = frame.anchor.n[1];
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, actor, &frame.position, &frame.forward, 0);
        break;
cutBehind:
        JoystickSetCamtrollerModeInteraction(actor, 0, 0, 0, turnContext, 1);
        JoystickCameraRequestCutToBehind(actor);
        break;
    }
    }
#undef KEEP
#undef CAMERA_EVENT
#undef W32
#undef S16
#undef PTR
}
