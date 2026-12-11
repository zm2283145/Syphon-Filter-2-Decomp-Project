#include "sf/recovered.h"

/* AUTHORED name: OBJ_EFX2.BNR +0x0370; bounded particle emission. */
void OBJ_EFX2_0370(uint8_t *object)
{
    extern int32_t ratan2(int32_t z, int32_t x);
    extern void InitCallee_8002D3A8(int16_t id, SfAddress *first, SfAddress *second);
    extern int32_t ParticleFindFloor(int32_t y);
    extern void ParticleInitEmitterPoint(void *point);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticleStart(int32_t count, int32_t kind, int32_t mode);
    extern uint8_t *gPlayerInfo[];
    extern int32_t particleInitFlag;
    extern int16_t cosTable[];
    int32_t origin[4];
    SfOffset4 playerPosition;
    int32_t trackerPosition[4];
    struct {
        SfAddress first, second;
        union { int32_t initial; volatile int32_t current; } difference;
    } state;
    uint8_t *player;
    uint8_t *tracker;
    uint8_t *group;
    uint8_t *particle;
    int32_t *position;
    int32_t shiftSetting;
    int32_t height;
    int32_t velocityShift;
    int32_t targetAngle;
    int32_t angle;
    int32_t shade;
    register int32_t emitFlags __asm__("$7");
    register int32_t emitterIndex __asm__("$3");
    register int32_t particleCount __asm__("$4");
    register int32_t particleKind __asm__("$5");

    if (!(object[0] & 0x40))
        return;

    shiftSetting = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x28);
    player = gPlayerInfo[0];
    tracker = *(uint8_t **)(*(uint8_t **)(player + 0x20) + 0xe0);
    position = (int32_t *)(**(uint8_t ***)tracker + 0x14);
    trackerPosition[0] = position[0];
    trackerPosition[1] = position[1];
    trackerPosition[2] = position[2];
    trackerPosition[1] = -trackerPosition[1];
    playerPosition = **(SfOffset4 **)(player + 0xc);
    trackerPosition[0] = (trackerPosition[0] + (int32_t)playerPosition.word[0]) >> 1;
    trackerPosition[2] = (trackerPosition[2] + (int32_t)playerPosition.word[2]) >> 1;

    position = (int32_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0xc) + 0x14);
    origin[0] = position[0];
    origin[1] = position[1];
    origin[2] = position[2];
    origin[1] = -origin[1];
    velocityShift = 12 - shiftSetting;
    targetAngle = ratan2(origin[2] - trackerPosition[2], trackerPosition[0] - origin[0]);
    InitCallee_8002D3A8(*(int16_t *)(object + 2), &state.first, &state.second);
    if (state.second)
        height = *(int16_t *)(*(uint8_t **)((uintptr_t)state.second + 4) + 10);
    else
        height = ParticleFindFloor(origin[1]);

    ParticleInitEmitterPoint(origin);
    ParticleInitLifeColor(1, 0);
    emitFlags = 0x200d03;
    __asm__ volatile ("" : "=r"(emitFlags) : "0"(emitFlags));
    emitterIndex = *(int16_t *)(object + 2);
    __asm__ volatile ("" : "=r"(emitterIndex) : "0"(emitterIndex));
    particleKind = 7;
    __asm__ volatile ("" : "=r"(emitterIndex), "=r"(particleKind) : "0"(emitterIndex), "1"(particleKind));
    particleCount = *(int16_t *)(gameObjectsInfo + emitterIndex * 76 + 0x4a);
    particleInitFlag = emitFlags;
    group = ParticleStart(particleCount, particleKind, 1);
    if (!group)
        return;

    particle = *(uint8_t **)group;
    group[0x2e] = 20;
    *(int16_t *)(group + 0x26) = height;
    if (!particle)
        return;

    do {
        register int16_t *detail __asm__("$18") = (int16_t *)(particle + 0x30);
        register int32_t delta __asm__("$2");
        register int32_t ageDelta __asm__("$3");
        register int32_t lifetime __asm__("$2");
        int32_t wrapped;
        int32_t withinAngle;
        int32_t sample = rand();
        __asm__ volatile ("" : "=r"(sample) : "0"(sample), "r"(detail));
        angle = sample & 0xfff;
        wrapped = (angle - targetAngle) & 0xfff;
        withinAngle = wrapped <= 2048;
        __asm__ volatile ("" : "=r"(withinAngle) : "0"(withinAngle));
        state.difference.initial = wrapped;
        if (!withinAngle) {
            __asm__ volatile ("" ::: "memory");
            state.difference.current = wrapped - 4096;
        }
        delta = state.difference.current;
        if (delta < 0)
            delta = -delta;
        state.difference.current = delta;
        if (delta > 1024 && (rand() & 3)) {
            angle = (angle + 2048) & 0xfff;
            state.difference.current = 2048 - state.difference.current;
        }
        ageDelta = state.difference.current;
        __asm__ volatile ("" : "=r"(ageDelta) : "0"(ageDelta));
        lifetime = ageDelta < 512 ? (ageDelta >> 7) + 6 : 255;
        __asm__ volatile ("" : "=r"(lifetime) : "0"(lifetime));
        *(int16_t *)(particle + 0x24) = lifetime;
        shade = (2047 - state.difference.current) >> 3;
        if (shade < 128)
            shade = 128;
        *(uint32_t *)(particle + 0x20) =
            (*(uint32_t *)(particle + 0x20) & 0xff000000) |
            (((shade << 16) + (shade << 8) + shade) & 0xffffff);
        *(int32_t *)(particle + 0x10) = cosTable[(uint32_t)angle >> 7] >> velocityShift;
        *(int32_t *)(particle + 0x14) = (rand() & 0x3fff) - 20000;
        *(int32_t *)(particle + 0x18) = -cosTable[((angle + 1024) >> 7) & 31] >> velocityShift;
        detail[3] = 3;
        particle = *(uint8_t **)(particle + 0xc);
    } while (particle);
}
