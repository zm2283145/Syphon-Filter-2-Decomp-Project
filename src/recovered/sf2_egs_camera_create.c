#include <stdint.h>

int32_t EGSCameraCreateRetail(const SfFrame *relative, const uint32_t *offset, uint32_t field,
                              uint32_t owner, uint16_t options, uint8_t mode,
                              uint32_t unused, void **output)
{
    typedef struct { uint32_t words[8]; } CameraParameters;
    extern const CameraParameters cameraDefaultParameters;
    extern int32_t EGSFrameCreate(void **frame, int32_t index);
    extern void cameraInitializeTransform(int32_t mode, void *target);
    uint32_t position[4];
    register const SfFrame *relativeFrame __asm__("$22") = relative;
    register const uint32_t *incomingOffset __asm__("$5") = offset;
    register uint32_t incomingField __asm__("$6") = field;
    register uint32_t incomingOwner __asm__("$7") = owner;
    register const uint32_t *delta __asm__("$18");
    register uint32_t fieldValue __asm__("$19");
    register uint32_t ownerValue __asm__("$20");
    register uint32_t optionValue __asm__("$21");
    register uint32_t modeValue __asm__("$23");
    void **result;
    register int32_t index __asm__("$16");
    register uint8_t *camera __asm__("$17");
    register uint32_t oldId __asm__("$3");
    register uint32_t nextId __asm__("$2");
    register int32_t signedId __asm__("$5");
    register int32_t byteOffset __asm__("$2");
    register uint8_t *cameraBase __asm__("$3");
    register int32_t success __asm__("$2");
    int32_t error;
    uint8_t *transform;

    (void)unused;
    __asm__ ("" : "=r"(relativeFrame) : "0"(relativeFrame));
    result = *(void **volatile *)&output;
    __asm__ ("" : "=r"(result) : "0"(result));
    optionValue = options;
    __asm__ ("" : "=r"(optionValue) : "0"(optionValue));
    oldId = gCameraID;
    __asm__ ("" : "=r"(oldId) : "0"(oldId), "r"(optionValue));
    modeValue = mode;
    __asm__ ("" : "=r"(modeValue) : "0"(modeValue), "r"(oldId));
    __asm__ ("" : "=r"(incomingOffset), "=r"(incomingOwner), "=r"(incomingField)
                : "0"(incomingOffset), "1"(incomingOwner), "2"(incomingField), "r"(modeValue));
    delta = incomingOffset;
    __asm__ ("" : "=r"(delta) : "0"(delta));
    ownerValue = incomingOwner;
    __asm__ ("" : "=r"(ownerValue) : "0"(ownerValue));
    fieldValue = incomingField;
    __asm__ ("" : "=r"(fieldValue) : "0"(fieldValue));
    __asm__ volatile ("" : "=r"(oldId) : "0"(oldId), "r"(delta), "r"(ownerValue), "r"(fieldValue));
    nextId = oldId + 1;
    index = oldId;
    __asm__ ("" : "=r"(nextId), "=r"(index) : "0"(nextId), "1"(index));
    gCameraID = nextId;
    __asm__ ("" : "=r"(index) : "0"(index) : "memory");
    byteOffset = (uint32_t)index << 16;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    signedId = byteOffset >> 16;
    __asm__ ("" : "=r"(signedId) : "0"(signedId));
    byteOffset = signedId * 480;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    cameraBase = (uint8_t *)gCameraArray;
    __asm__ ("" : "=r"(cameraBase), "=r"(byteOffset) : "0"(cameraBase), "1"(byteOffset));
    camera = (uint8_t *)((uint32_t)byteOffset + (uintptr_t)cameraBase);
    __asm__ ("" : "=r"(camera) : "0"(camera));
    error = EGSFrameCreate((void **)camera, signedId);
    if (error != 0)
        return error;

    *(uint32_t *)(camera + 0x14) = (uint32_t)-1;
    *(uint16_t *)(camera + 4) = fieldValue;
    camera[8] = optionValue;
    *(uint32_t *)(camera + 0xc) = ownerValue;
    camera[9] = index;
    camera[0xa] = modeValue;
    *(uint16_t *)(camera + 6) = 0;
    *(uint32_t *)(camera + 0x8c) = 0;
    *(uint32_t *)(camera + 0x90) = 0;
    *(uint32_t *)(camera + 0x94) = 0;
    *(uint32_t *)(camera + 0x98) = 0;
    *(uint32_t *)(camera + 0x9c) = 0;
    *(uint32_t *)(camera + 0xa0) = 0;
    camera[0x12] = 0;
    camera[0x11] = 0;
    camera[0x10] = 0;
    camera[0xf0] = 0;
    camera[0xe0] = 128;
    camera[0xe1] = 128;
    camera[0xe2] = 128;
    *(CameraParameters *)(camera + 0x68) = cameraDefaultParameters;
    transform = camera + 0x18;
    cameraInitializeTransform(0, transform);
    {
        register const SfFrame *baseFrame __asm__("$5") = relativeFrame;
        register SfFrame *cameraFrame __asm__("$4") = *(SfFrame **)camera;
        __asm__ ("" : "=r"(baseFrame), "=r"(cameraFrame) : "0"(baseFrame), "1"(cameraFrame));
        *(uint8_t **)(camera + 0x88) = transform;
        EGSFrameGetPosition(cameraFrame, baseFrame, position);
    }
    {
        register uint32_t component __asm__("$2");
        register uint32_t adjustment __asm__("$3");
        register const SfFrame *baseFrame __asm__("$5");
        component = position[0];
        adjustment = delta[0];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[0] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[1];
        adjustment = delta[1];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[1] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[2];
        adjustment = delta[2];
        __asm__ ("" : "=r"(component), "=r"(adjustment)
                    : "0"(component), "1"(adjustment) : "memory");
        baseFrame = relativeFrame;
        __asm__ ("" : "=r"(baseFrame) : "0"(baseFrame));
        position[2] = component + adjustment;
        EGSFrameSetPosition(*(SfFrame **)camera, baseFrame, position);
    }
    {
        register uint32_t maskedMode __asm__("$3") = modeValue & 0xff;
        __asm__ ("" : "=r"(maskedMode) : "0"(maskedMode));
        *result = camera;
        if (maskedMode == 11)
            *(uint32_t *)(camera + 0xf4) = EGSMemMalloc(7200);
        else
            *(uint32_t *)(camera + 0xf4) = 0;
    }
    {
        register int32_t sentinel __asm__("$3");
        __asm__ volatile ("" : : : "memory");
        success = 0;
        __asm__ volatile ("" : "=r"(success) : "0"(success));
        sentinel = -1;
        __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
        *(uint16_t *)(camera + 0x1a0) = sentinel;
    }
    *(uint32_t *)(camera + 0x1a4) = 0;
    *(uint16_t *)(camera + 0x1bc) = 0;
    *(uint32_t *)(camera + 0x1d0) = 0;
    camera[0x13c] = 0;
    *(uint32_t *)(camera + 0x1d4) = 0;
    return success;
}
