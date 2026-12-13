#include "sf/recovered.h"

void OBJ_VEH_0BBC(uint8_t *obj, int32_t path, int32_t attackerId)
{
#define PTR(p,off) (*(uint8_t **)((p) + (off)))
#define WORD(p,off) (*(int32_t *)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define INFO(off) (*(int16_t *)(gameObjectsInfo + ID * 76 + (off)))
    typedef struct { int32_t lift, scale; } Impulse;
    extern Impulse OBJ_VEH_D_2948[8];
    extern uint8_t *gPlayerInfo[], *gPlayer2Info[];
    extern void OBJ_VEH_08C4(uint8_t *, int32_t);
    extern void OBJ_VEH_24C4(uint8_t *);
    extern void OBJ_VEH_0B1C(uint8_t *, uint8_t *, int32_t *);
    extern int32_t OBJ_VEH_09C8(uint8_t *, int32_t);
    extern void OBJ_VEH_0A48(uint8_t *);
    extern void OBJ_VEH_0A68(uint8_t *, int32_t);
    extern void ObjectExplosion(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectMedFireSndStart(uint8_t *);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int32_t, int32_t (*)(), void (*)());
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void MovementAddGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern int32_t rand(void);
    SfSpVec spin, position, origin;
    Impulse table[8];
    Impulse *impulse;
    int32_t source, index, bits, x, z, id;

    register int32_t attacker __asm__("$18");
    register int32_t sourceId __asm__("$6") = attackerId;

    {
        uint8_t *frame = PTR(PTR(obj, 8), 12);
        int32_t y, z;
        register int32_t first __asm__("$2") = WORD(frame, 20);
        __asm__("" : "=r"(first), "=r"(sourceId) : "0"(first), "1"(sourceId));
        attacker = sourceId;
        __asm__("" : "=r"(attacker), "=r"(first) : "0"(attacker), "1"(first));
        position.x = first;
        y = WORD(frame, 24);
        position.y = y;
        __asm__ volatile("" : : "m"(position.y));
        z = WORD(frame, 28);
        position.y = -y;
        position.z = z;
    }
    obj[0] |= 128;
    OBJ_VEH_08C4(obj, 3);
    if (*(uint32_t *)(obj + 4) & 0xf00)
        OBJ_VEH_24C4(obj);
    ObjectExplosion(&position.x, 4096, attacker);
    if (!(obj[1] & 128) && (INFO(74) & 2)) {
        OBJ_VEH_0B1C(gPlayerInfo[0], obj, &position.x);
        if (gMultiPlayerFlag)
            OBJ_VEH_0B1C(gPlayer2Info[0], obj, &position.x);
    }
    ParticleFireShow(ID, &position.x, 2730, 2);
    SysPlaySong(0, 17, obj, 0);
    source = INFO(72);
    if (source != -1) {
        uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[source];
        other[0] |= 64;
        ObjectMedFireSndStart(other);
    }
    ObjectHierarchialPartsProcessing(obj, attacker, ObjectVehiclePartsCheck, OBJ_VEH_0A68);
    MovementAddGobj(obj);
    {
        register uint32_t flags __asm__("$2") = obj[0];
        register uint8_t *model __asm__("$3") = PTR(obj, 8);
        int32_t y, z;
        __asm__("" : "=r"(flags), "=r"(model) : "0"(flags), "1"(model));
        obj[0] = flags | 8;
        model = PTR(model, 12);
        origin.x = WORD(model, 20);
        y = WORD(model, 24);
        origin.y = y;
        __asm__ volatile("" : : "m"(origin.y));
        z = WORD(model, 28);
        origin.y = -y;
        origin.z = z;
        *(SfSpVec *)(PTR(obj, 12) + 64) = origin;
    }
    ObjectRemoveAndIgnoreBulletHoles(obj);
    ObjectHierarchialPartsProcessing(obj, 0, OBJ_VEH_09C8, OBJ_VEH_0A48);
    __builtin_memcpy(table, OBJ_VEH_D_2948, sizeof(table));
    MovementBasicInfoReset((uint32_t *)PTR(obj, 12), 0);
    MovementBasicInfoReset((uint32_t *)(PTR(obj, 12) + 128), 0);
    index = rand() & 3;
    if (!((0xc001c >> sf2_level_index[0]) & 1))
        index += 4;
    {
        register int32_t offset __asm__("$3") = index * sizeof(Impulse);
        register uint8_t *base __asm__("$2");
        __asm__("" : "=r"(offset) : "0"(offset) : "$2");
        base = (uint8_t *)table;
        __asm__("" : "=r"(base), "=r"(offset) : "0"(base), "1"(offset));
        impulse = (Impulse *)(base + offset);
    }
    spin.x = spin.z = 0;
    spin.y = impulse->lift;
    WORD(PTR(obj, 12), 112) += spin.x;
    WORD(PTR(obj, 12), 116) += spin.y;
    WORD(PTR(obj, 12), 120) += spin.z;
    bits = rand();
    x = (bits & 1) ? 1 : -1;
    z = (bits & 2) ? 1 : -1;
    spin.x = x * 2896;
    spin.y = 0;
    spin.z = z * 2896;
    {
        int32_t scaled = EGSMathFIXMul(spin.x, impulse->scale);
        int32_t factor = impulse->scale;
        spin.x = scaled;
        spin.y = EGSMathFIXMul(spin.y, factor);
    }
    spin.z = EGSMathFIXMul(spin.z, impulse->scale);
    PTR(obj, 12)[257] = 7;
    WORD(PTR(obj, 12), 240) += spin.x;
    WORD(PTR(obj, 12), 244) += spin.y;
    WORD(PTR(obj, 12), 248) += spin.z;
    id = ID;
    SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
#undef INFO
#undef ID
#undef WORD
#undef PTR
}
