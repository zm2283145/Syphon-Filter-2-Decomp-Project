#include "sf/recovered.h"

void menu_04AC4(void)
{
    typedef struct {
        int32_t type;
        const void *label;
        uint32_t action;
    } Entry;
    extern volatile uint32_t cheatFlags __asm__("gCheatInfo");
    extern uint8_t hardDifficulty __asm__("gDifficultyHard");
    extern Entry entries[] __asm__("menuItems_8014B1F8");
    extern int32_t entryCount __asm__("D_8014AF1C");
    extern const char title0[], title1[], title2[], title3[], title4[];
    extern const char group0[], group1[], group2[];
    extern const char *description0[], *description1[], *description2[];
    extern const void *rowValue0, *rowValue1, *rowValue2;
    extern const void *hardValue0, *hardValue1;
    extern char groupText0[], groupText1[], groupText2[];
    extern char *append(char *, const char *) __asm__("strcat");
    extern uint32_t length(const char *) __asm__("strlen");
    uint32_t flags = cheatFlags;
    register uint32_t groupFlags __asm__("$2");
    Entry *next = entries;
    char *text, *group2Base;

#define APPEND_ENTRY(typeValue, labelValue) \
    do { next->type = (typeValue); next->label = (labelValue); ++next; } while (0)
#define APPEND_DESCRIPTION(flagValue, descriptionValue) \
    do { if (cheatFlags & (flagValue)) append(text, (descriptionValue)); } while (0)

    if (flags & 1) {
        next->type = 0;
        ++next;
        entries[0].label = title0;
    }
    if (flags & 2)
        APPEND_ENTRY(0, title1);
    if (cheatFlags & 4)
        APPEND_ENTRY(3, title2);
    if (cheatFlags & 8)
        APPEND_ENTRY(0, title3);
    if (cheatFlags & 16)
        APPEND_ENTRY(0, title4);

    /* Each group starts with a fresh flag load and a separately bound output pointer. */
    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    text = groupText0;
    __asm__ ("" : "=r"(text) : "0"(text));
    text[0] = '\0';
    if (groupFlags & 0x20)
        append(text, description0[0]);
    APPEND_DESCRIPTION(0x40, description0[1]);
    APPEND_DESCRIPTION(0x80, description0[2]);
    if (text[0]) {
        APPEND_ENTRY(0, group0);
        next->type = 1;
        groupText0[length(text) - 2] = '\0';
        next->label = &rowValue0;
        ++next;
    }

    text[100] = '\0';
    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    text += 100;
    if (groupFlags & 0x200)
        append(text, description1[0]);
    APPEND_DESCRIPTION(0x1000, description1[1]);
    APPEND_DESCRIPTION(0x100, description1[2]);
    APPEND_DESCRIPTION(0x400, description1[3]);
    APPEND_DESCRIPTION(0x8000, description1[4]);
    APPEND_DESCRIPTION(0x20000, description1[5]);
    APPEND_DESCRIPTION(0x2000, description1[7]);
    APPEND_DESCRIPTION(0x4000, description1[8]);
    APPEND_DESCRIPTION(0x10000, description1[9]);
    APPEND_DESCRIPTION(0x800, description1[6]);
    group2Base = groupText1;
    __asm__ ("" : "=r"(group2Base) : "0"(group2Base));
    if (group2Base[0]) {
        APPEND_ENTRY(0, group1);
        next->type = 1;
        groupText1[length(group2Base) - 2] = '\0';
        next->label = &rowValue1;
        ++next;
    }

    group2Base[100] = '\0';
    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    text = group2Base + 100;
    if (groupFlags & 0x40000)
        append(text, description2[0]);
    APPEND_DESCRIPTION(0x80000, description2[1]);
    APPEND_DESCRIPTION(0x100000, description2[2]);
    APPEND_DESCRIPTION(0x200000, description2[3]);
    if (group2Base[100]) {
        APPEND_ENTRY(0, group2);
        next->type = 1;
        groupText2[length(text) - 2] = '\0';
        next->label = &rowValue2;
        ++next;
    }
    if (hardDifficulty) {
        const void *label = &hardValue0;
        __asm__ ("" : "=r"(label) : "0"(label));
        APPEND_ENTRY(0, label);
        label = &hardValue1;
        __asm__ ("" : "=r"(label) : "0"(label));
        APPEND_ENTRY(0, label);
    }

    entryCount = next - entries;
#undef APPEND_DESCRIPTION
#undef APPEND_ENTRY
}
