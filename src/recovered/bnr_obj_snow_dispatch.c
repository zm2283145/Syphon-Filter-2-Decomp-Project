#include "sf/recovered.h"

/* AUTHORED name: OBJ_SNOW.BNR +0x0000; message dispatcher. */
void OBJ_SNOW_0000(uint8_t *message)
{
    typedef struct { int32_t x, y, z, pad; } Wind;
    extern uint8_t *D_8011F804;
    extern int16_t D_8011F83C;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F82C;
    extern uint8_t D_8011F828;
    extern uint8_t externalWindFlag;
    extern Wind particleWind;
    extern uint8_t OBJ_SNOW_D_0E50;
    extern const Wind OBJ_SNOW_D_0E28;
    extern void OBJ_SNOW_07B4(uint8_t *group);
    extern void OBJ_SNOW_0330(int32_t id);
    extern void OBJ_SNOW_0774(void);
    extern void OBJ_SNOW_069C(void);
    register int32_t infoIndex __asm__("$2") = *(int16_t *)(message + 8);
    int32_t command = *(uint16_t *)message;
    register uint8_t *infoBase __asm__("$4") = gameObjectsInfo;
    uint8_t *info;
    register int32_t objectID __asm__("$3");

    __asm__ volatile ("" : "=r"(infoIndex) : "0"(infoIndex), "r"(infoBase));
    info = infoBase + infoIndex * 76;
    __asm__ volatile ("" : : "r"(info) : "memory");
    objectID = *(int32_t *)(message + 8);

    if (command == 9) {
        if (sf2_level_index[0] != 17)
            OBJ_SNOW_07B4(D_8011F804);
    } else if (command == 24) {
        register int32_t senderID __asm__("$4") = *(int32_t *)(message + 4);
        register SfAddress *senders __asm__("$2") = (SfAddress *)gGobjArray;
        register uintptr_t senderOffset __asm__("$3");
        uint8_t *sender;
        uint32_t *senderState;

        __asm__ volatile ("" : "=r"(senderID) : "0"(senderID), "r"(senders));
        senderOffset = senderID * sizeof(SfAddress);
        sender = (uint8_t *)(uintptr_t)*(SfAddress *)(senderOffset + (uintptr_t)senders);
        senderState = *(uint32_t **)(sender + 0x1c);

        if ((!senderState || (*senderState & 0x80)) && D_8011F83C &&
            !((gExeTick + objectID) & 31))
            OBJ_SNOW_0330(senderID);
    } else if (command == 4) {
        OBJ_SNOW_0774();
        D_8011F83C = 0;
        info[0x24] = 0;
    } else if (command == 39) {
        **(uint32_t **)(message + 12) = info[0x24];
    } else if (command == 40) {
        int32_t signal;
        info[0x24] = **(uint32_t **)(message + 12);
        signal = info[0x24] ? 5 : 4;
        SysPostMessage(signal, 5, *(int32_t *)(message + 8), *(int32_t *)(message + 8), 0, 0, 0, 0);
    } else if (command == 2) {
        OBJ_SNOW_D_0E50 = infoBase[objectID * 76 + 0x4a] & 1;
        if (!OBJ_SNOW_D_0E50) {
            struct { Wind vector; int32_t reserved[2]; } wind;
            wind.vector = OBJ_SNOW_D_0E28;
            __asm__ volatile ("" : : "m"(wind));
            externalWindFlag = 1;
            particleWind.x = wind.vector.x;
            particleWind.y = wind.vector.y;
            particleWind.z = wind.vector.z;
        }
        D_8011F6B0 = *(int32_t *)(message + 8);
        if (sf2_level_index[0] != 17)
            command = 5;
    }

    if (command == 5) {
        info[0x24] = 1;
        D_8011F83C = 1;
        OBJ_SNOW_069C();
        if (D_8011F804)
            *(int16_t *)(D_8011F804 + 0x28) = D_8011F6B0;
        command = 25;
    }
    if (command == 25) {
        register int32_t first __asm__("$3") = *(volatile int32_t *)(message + 8);
        register uint8_t *settings __asm__("$5") = *(uint8_t * volatile *)&gameObjectsInfo;
        register int32_t second __asm__("$4") = *(volatile int32_t *)(message + 8);
        register uintptr_t scaledFirst __asm__("$2");
        register uint8_t *firstInfo __asm__("$2");
        register int32_t primary __asm__("$3");
        register int32_t secondary __asm__("$2");
        __asm__ volatile ("" : "=r"(first), "=r"(second) : "0"(first), "1"(second), "r"(settings));
        scaledFirst = first * 19;
        __asm__ volatile ("" : "=r"(scaledFirst) : "0"(scaledFirst), "r"(settings));
        firstInfo = (uint8_t *)((scaledFirst << 2) + (uintptr_t)settings);
        __asm__ volatile ("" : "=r"(firstInfo) : "0"(firstInfo));
        primary = *(uint16_t *)(firstInfo + 0x4a);
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        secondary = *(uint16_t *)(settings + second * 76 + 0x4a);
        __asm__ volatile ("" : "=r"(primary), "=r"(secondary) : "0"(primary), "1"(secondary));
        primary &= 2;
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        primary = !primary;
        __asm__ volatile ("" : "=r"(primary) : "0"(primary));
        primary <<= 1;
        secondary &= 2;
        __asm__ volatile ("" : "=r"(secondary) : "0"(secondary), "r"(primary));
        secondary = !secondary;
        __asm__ volatile ("" : "=r"(secondary) : "0"(secondary));
        secondary <<= 1;
        D_8011F82C = primary;
        D_8011F828 = secondary;
    }
}
