#include "sf/recovered.h"

void OBJ_HELI_16F0(uint8_t *gobj, int32_t modeArg, uint8_t moveArg)
{
    extern int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force);
    extern void OBJ_HELI_16AC(int32_t index, int32_t *position,
                              int32_t value, int32_t mode, int32_t move);
    int32_t local[4], world[4];
    struct {
        int32_t mode, pad0;
        uint8_t move, pad1[7];
        SfFrame *frame;
        int32_t pad2;
    } state;
    int32_t value = 4096;
    register uint8_t *info __asm__("$3");
    register SfFrame *frame __asm__("$3");
    register int32_t kind __asm__("$4");
    register int32_t count __asm__("$22");
    register int32_t link __asm__("$18");
    register int32_t i __asm__("$19");
    register int32_t slot __asm__("$17");
    register int32_t id __asm__("$16");
    register int32_t finished __asm__("$2");
    register uint8_t *point __asm__("$8");
    register int32_t *loopWorld __asm__("$21");

    __asm__("" : "=r"(value) : "0"(value));
    state.mode = modeArg;
    state.move = moveArg;
    __asm__("" : : "m"(state) : "memory");
    info = *(uint8_t **)(gobj + 8);
    kind = gobj[38];
    __asm__("" : "=r"(info), "=r"(kind) : "0"(info), "1"(kind));
    frame = *(SfFrame **)(info + 12);
    state.frame = frame;
    if (kind != 17)
        value = 1024;
    count = OBJ_HELI_1668(gobj, state.mode);
    if (count != 0) {
        link = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72);
        __asm__("" : "=r"(link) : "0"(link));
        if (count > 0) {
            i = 1;
            __asm__("" : "=r"(i) : "0"(i), "r"(link));
            loopWorld = world;
            __asm__("" : "=r"(loopWorld) : "0"(loopWorld), "r"(i));
            slot = link * 4;
            __asm__("" : "=r"(slot) : "0"(slot));
            do {
                register uint32_t *input __asm__("$4") = (uint32_t *)local;
                register int32_t zero __asm__("$6");
                register SfAddress *objects __asm__("$2");
                register int32_t joint __asm__("$3");
                register int32_t option __asm__("$2");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t *output __asm__("$7");
                register SfFrame *parent __asm__("$5");
                register int32_t particleId __asm__("$4");
                register int32_t *position __asm__("$5");
                register int32_t callMode __asm__("$7");
                register int32_t callMove __asm__("$2");
                __asm__("" : "=r"(slot), "=r"(input) : "0"(slot), "1"(input) : "memory");
                objects = gGobjArray;
                __asm__ volatile("" : : "r"(objects));
                zero = 0;
                __asm__ volatile("" : "=r"(zero) : "0"(zero), "r"(objects));
                point = *(uint8_t **)(slot + (uintptr_t)objects);
                parent = state.frame;
                __asm__("" : "=r"(point), "=r"(parent) : "0"(point), "1"(parent));
                joint = *(int16_t *)(point + 2);
                id = *(uint16_t *)(gobj + 2);
                __asm__("" : "=r"(joint), "=r"(id) : "0"(joint), "1"(id));
                option = *(int16_t *)(gameObjectsInfo + joint * 76 + 74);
                __asm__ volatile("" : "=r"(option) : "0"(option));
                output = loopWorld;
                __asm__ volatile("" : "=r"(option), "=r"(output) : "0"(option), "1"(output));
                local[0] = option;
                y = *(int16_t *)(point + 4);
                __asm__ volatile("" : "=r"(y) : "0"(y));
                id &= 0xfff;
                __asm__ volatile("" : "=r"(y), "=r"(id) : "0"(y), "1"(id));
                local[1] = y;
                option = i & 0xf;
                __asm__("" : "=r"(option) : "0"(option));
                ++i;
                __asm__("" : "=r"(i) : "0"(i));
                id |= option << 12;
                id = (uint32_t)id << 16;
                __asm__("" : "=r"(id) : "0"(id));
                z = *(int16_t *)(point + 6);
                __asm__("" : "=r"(z) : "0"(z));
                id >>= 16;
                __asm__("" : "=r"(id), "=r"(z) : "0"(id), "1"(z));
                local[2] = z;
                EGSFrameTransformPoint(input, parent, (void *)(uintptr_t)zero, (uint32_t *)output);
                particleId = id;
                position = loopWorld;
                __asm__("" : "=r"(particleId), "=r"(position) : "0"(particleId), "1"(position) : "memory");
                callMode = state.mode;
                callMove = state.move;
                __asm__("" : "=r"(callMode), "=r"(callMove) : "0"(callMode), "1"(callMove));
                OBJ_HELI_16AC(particleId, position, value, callMode, callMove);
                {
                    register int32_t offset __asm__("$17") = 4 * (slot + link) - link;
                    register uint8_t *globalRecords __asm__("$2");
                    register uint8_t *records __asm__("$17");
                    __asm__("" : "=r"(offset) : "0"(offset) : "memory");
                    globalRecords = gameObjectsInfo;
                    __asm__("" : "=r"(offset), "=r"(globalRecords) : "0"(offset), "1"(globalRecords));
                    records = (uint8_t *)((uint32_t)offset * 4 + (uintptr_t)globalRecords);
                    __asm__("" : "=r"(records) : "0"(records));
                    finished = count < i;
                    link = *(int16_t *)(records + 72);
                    __asm__("" : "=r"(link), "=r"(finished) : "0"(link), "1"(finished));
                }
                slot = link * 4;
            } while (!finished);
        }
    } else {
        uint8_t *base;
        register int32_t mode __asm__("$7");
        register int32_t *fallbackWorld __asm__("$5") = world;
        __asm__ volatile("" : "=r"(fallbackWorld) : "0"(fallbackWorld) : "memory");
        base = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        mode = state.mode;
        __asm__("" : "=r"(mode) : "0"(mode));
        world[0] = *(int32_t *)(base + 20);
        world[1] = *(int32_t *)(base + 24);
        world[2] = *(int32_t *)(base + 28);
        world[1] = -world[1];
        OBJ_HELI_16AC(*(int16_t *)(gobj + 2), fallbackWorld, value, mode, state.move);
    }
}
