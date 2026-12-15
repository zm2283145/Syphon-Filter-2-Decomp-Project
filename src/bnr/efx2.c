#include "sf/recovered.h"

/* AUTHORED name: OBJ_EFX2.BNR +0x0000; message dispatcher. */
void OBJ_EFX2_0000(uint8_t *message)
{
    extern void OBJ_EFX2_0284(uint8_t *object);
    extern void OBJ_EFX2_0370(uint8_t *object);
    extern void EFFECTS2ObjInit(uint8_t *object, uint32_t mode);
    extern void ObjectSoundBlockLoopStart(int *block, int32_t channel, int32_t sound,
                                          int16_t *object);
    extern void ObjectSoundBlockLoopStop(int *block, uint8_t *object);
    extern void ObjectPlaySong(int32_t type, int32_t id, int32_t channel, int32_t mode,
                               int32_t song, uint8_t *object, int32_t flags);
    extern void ObjectStopSong(int32_t type, int32_t id, int32_t channel, int32_t mode,
                               int32_t song);
    extern int mWaterSndData[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t index = *(int16_t *)(object + 2);
    uint32_t command = *(uint16_t *)message;
    register uintptr_t scaledIndex __asm__("$2") = index * 19;
    register uintptr_t infoBase __asm__("$3") = (uintptr_t)gameObjectsInfo;
    register uint8_t *info __asm__("$2");
    uint32_t type;
    int32_t songID;
    uint8_t flags;

    __asm__ volatile ("" : "=r"(scaledIndex) : "0"(scaledIndex), "r"(infoBase));
    info = (uint8_t *)((scaledIndex << 2) + infoBase);
    type = info[0x2a];
    songID = *(int16_t *)(info + 0x4a);

    if (command == 9) {
        if (type == 82)
            OBJ_EFX2_0284(object);
        else if (type == 83 && (object[0] & 2))
            OBJ_EFX2_0370(object);
    } else if (command == 5) {
        flags = object[0] | 0x40;
        object[0] = flags;
        if (type == 82)
            ObjectPlaySong(82, songID, 1, 0, 13, object, 0);
        else if (type == 83 && (flags & 2))
            ObjectSoundBlockLoopStart(mWaterSndData, 0, 49, (int16_t *)object);
        else
            return;
        goto show;
    } else if (command == 4) {
        flags = object[0];
        object[0] = flags & 0xbf;
        if (type == 82) {
            register int32_t kind __asm__("$4") = 82;
            register int32_t id __asm__("$5") = songID;
            register int32_t channel __asm__("$6") = 1;
            register int32_t mode __asm__("$7") = 0;
            __asm__ volatile ("" : "=r"(kind), "=r"(id), "=r"(channel), "=r"(mode)
                                  : "0"(kind), "1"(id), "2"(channel), "3"(mode));
            ObjectStopSong(kind, id, channel, mode, 13);
        } else if (type == 83) {
            if (flags & 2)
                ObjectSoundBlockLoopStop(mWaterSndData, object);
        } else
            return;
        object[0x24] &= 0xbf;
    } else if (command == 16 || command == 18) {
        if (type == 83) {
            flags = object[0];
            if (!(flags & 2)) {
                flags |= 2;
                object[0] = flags;
                if (flags & 0x40) {
                    ObjectSoundBlockLoopStart(mWaterSndData, 0, 49, (int16_t *)object);
                    OBJ_EFX2_0370(object);
                }
show:
                object[0x24] |= 0x40;
            }
        }
    } else if (command == 39) {
        if (type == 83)
            **(uint32_t **)(message + 12) = object[0];
    } else if (command == 40) {
        if (type == 83)
            object[0] = **(uint32_t **)(message + 12);
    } else if (command == 2) {
        EFFECTS2ObjInit(object, type);
    }
}

/* OBJ_EFX2.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_efx2_* section symbols. */

/* AUTHORED name: OBJ_EFX2.BNR +0x0284 (no SYPHON.MAP symbol). EFX2 random-offset helper */
void OBJ_EFX2_0284(uint8_t *gobj)
{
    extern int rand(void);
    extern uint8_t *sf_func_80071F0C(int32_t *pos, int32_t a, int32_t color);
    int32_t v[3];
    int32_t *p;
    uint8_t *part;
    if ((gobj[0] & 0x40) && !(rand() & 7)) {
        p = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x14);
        v[0] = p[0];
        v[1] = p[1];
        v[2] = p[2];
        v[1] = -v[1];
        {
            int32_t *pv = v;
            part = sf_func_80071F0C(pv, 0, (((rand() & 0x30) + 0xCF) << 16) | 0x9696);
        }
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x4A))
            *(uint32_t *)(part + 8) |= 0x8000;
    }
}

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
