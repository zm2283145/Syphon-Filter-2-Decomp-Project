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

/* Provisional name: gate a pending menu state on the current active flag. */
void MenuSetPendingStateIfActive(void)
{
    extern uint32_t menuActive;
    extern uint32_t menuPendingState;
    if (menuActive)
        menuPendingState = 10;
}

#include <string.h>
void MenuFunction_05004(int32_t index, char *name)
{
    extern uint8_t menuNames_8012F624[];
    extern char menuExtension_801424E4[4];
    extern void MenuCallee_800F8258(char *dest, const char *source);
    char *cursor;
    int32_t marker;
    int32_t count;
    SfAddress source = *(SfAddress *)(menuNames_8012F624 + index * 36);
    MenuCallee_800F8258(name, (const char *)(uintptr_t)source);
    count = 0;
    if (*name == '.') {
        goto found_extension;
    }
    marker = '.';
    cursor = name;
    do {
        ++cursor;
        ++count;
    } while (*cursor != marker);
found_extension:
    ++count;
    memcpy(name + count, menuExtension_801424E4, 4);
}

/* menu_05098: Chained menu picture loader. For an index below 34 it uploads the picture already streamed into the work buffer (MenuGlobal_80114920+0x5F9C) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 34 and above it copies the buffer into the palette area, runs iMenuSetupTextPointers over the 34 entries and sets flag 0x40. */
void menu_05098(uint32_t index)
{
    struct HogName { int32_t word[3]; };
    extern uint8_t *MenuGlobal_80114920;
    extern uint32_t MenuGlobal_8014AC44;
    extern uint16_t POSITION;
    extern uint16_t D_8013E6AA;
    extern struct HogName D_801424E8;
    extern char D_801424F4[];
    extern int32_t MenuFunction_01F44(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iMenuSetupTextPointers(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80114920;
    uint8_t *buffer = base + 0x5f9c;
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 34) {
        sprite = base + 0x1cff4 + index * 44;
        first = MenuFunction_01F44(0);
        texture[0] = buffer;
        EGSTextureCreate(texture);
        EGSTextureCreateSprite(texture, sprite, POSITION + 0x27, D_8013E6AA - 0x56, 0, 0);
        EGSTextureLoad(texture);
        *(int32_t *)(sprite + 0x24) = 3;
        DrawSync(0);
        if (MenuGlobal_8014AC44 & 0x40)
            return;
        index++;
        do {
            id = MenuFunction_01F44(index);
            if (id != first) {
                if (id == 0x17)
                    *(struct HogName *)name = D_801424E8;
                else
                    MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)buffer, 0x17000, index, (SfAddress)menu_05098);
            } else
                ok = StreamHogBlock(D_801424F4, (SfAddress)buffer, 0x17000, -1, (SfAddress)menu_05098);
            if (!ok)
                return;
            index++;
        } while (id != first);
    } else {
        EGSMiscMemcpy(base + 0xaf0, buffer, 0x9c4);
        iMenuSetupTextPointers(0x22, base + 0x3200, base + 0xaf0);
        MenuGlobal_8014AC44 |= 0x40;
    }
}

/* menu_05284: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014B128 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader at 0x801471E8 as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void menu_05284(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80114920;
    extern uint32_t MenuGlobal_8014AC44;
    extern uint32_t D_8014AC48;
    extern int32_t D_8014AFBC;
    extern uint8_t D_8014B4E8[];
    extern char D_801424F4[];
    extern int32_t WeaponGetNextID(uint8_t *gobj, int32_t id);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void D_801471E8(uint32_t index);
    uint8_t *player = gPlayerInfo;
    Ent *e = mGenericMenuEntries;
    int32_t first;
    int32_t id;
    int32_t i;
    int32_t ok;
    uint8_t *sprite;
    char name[20];

    first = WeaponGetNextID(player, 0);
    id = first;
    if (WeaponNumAvailable(player)) {
        do {
            e->a = 0;
            e->b = gUseMsgs[gWeaponInfo[id].msg];
            e->c = &MenuSource_8014B128[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014AFBC = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014AC44 & 0x40)) {
            sprite = MenuGlobal_80114920 + 0x1cff4;
            D_8014AC48 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014AC44 &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80114920 + 0x5f9c), 0x17000, 0, (SfAddress)D_801471E8);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_801424F4, (SfAddress)(MenuGlobal_80114920 + 0x5f9c), 0x17000, -1, (SfAddress)D_801471E8))
            MenuGlobal_8014AC44 |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014B4E8;
        mGenericMenuEntries[0].c = MenuSource_8014B128;
        D_8014AFBC = 1;
    }
}

void MenuFunction_05500(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + 0x1CF9C;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1CFC4) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + 0x1CFF0) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}

/* menu_05598: Streamed-picture completion callback for the two-slot picture view. It builds a texture sprite for slot index (88-byte records at MenuGlobal_80114920+0x1CF9C) from the work buffer, marks it state 6, duplicates the 44-byte sprite record into the second half, and offsets the copy (x +0x100, width -0x100, the halfword at +0xC +2) while the first half gets width 0x100. It then syncs, loads the texture and calls MenuFunction_05500(1). */
void menu_05598(int32_t index)
{
    typedef struct {
        int32_t w0;
        int16_t x;
        int16_t h6;
        int16_t w;
        int16_t ha;
        int16_t hc;
        int16_t he;
        int32_t pad[5];
        int32_t state;
        int32_t w28;
    } Sprite;
    extern uint8_t *MenuGlobal_80114920;
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, void *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    extern void MenuFunction_05500(int32_t arg);
    uint8_t *base = MenuGlobal_80114920;
    Sprite *s;
    uint8_t *texture[12];

    texture[0] = base + 0x5f9c;
    s = (Sprite *)(base + 0x1cf9c + index * 88);
    EGSTextureCreate(texture);
    EGSTextureCreateSprite(texture, s, 0, 0, 0, 0);
    s[0].state = 6;
    s[1] = s[0];
    s[0].w = 0x100;
    s[1].hc += 2;
    s[1].x += 0x100;
    s[1].w -= 0x100;
    DrawSync(0);
    EGSTextureLoad(texture);
    MenuFunction_05500(1);
}

void iPreinitializeMap(void)
{
    typedef struct {
        int32_t count;
        const uint32_t *markers;
        void (*position)(const int32_t *, int16_t *);
        int32_t (*selectMap)(void);
    } MenuMap;
    typedef struct {
        uint8_t pad_00[8];
        int16_t x, y;
        uint8_t pad_0c[32];
    } MapSprite;
    typedef struct {
        uint32_t link;
        int16_t priority;
        uint8_t pad_06[10];
        uint32_t points[4];
    } MapQuad;
    typedef struct {
        int32_t word[4];
    } MapPosition;
    extern int32_t mapTextLines[];
    extern int16_t mapLevel;
    extern const MenuMap mapTable[];
    extern uint8_t *mapPacketBase;
    extern uint32_t mapFlags, mapStreamingFlags, playerMapLocation;
    extern uint8_t *mapPlayer[];
    extern char mapPictureFormat[];
    extern int8_t mapPointerOffsets[][6];
    extern void menu_05598(int32_t);
    extern void loadMapPicture(int32_t) __asm__("MenuFunction_05500");
    extern void flushMapStream(int32_t) __asm__("FlushAllStreamRequests");
    extern uint32_t sf_func_801425F0(int32_t);
    extern void iDrawInstructions(int32_t, int32_t);
    extern void InterfacePlaceQuad(uint8_t *, uint8_t *, uint32_t, int32_t, int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    struct {
        char name[16];
        int16_t center[2];
        uint32_t pad_14;
        MapPosition position;
        int32_t pointer[6];
        uint8_t pad_40[8];
    } scratch;
    register uint8_t *camera __asm__("$21") = (uint8_t *)gTextCamera;
    register uint8_t *base __asm__("$19");
    register const MenuMap *map __asm__("$20");
    register int32_t i __asm__("$17");
    register int32_t selected __asm__("$16");
    register MapQuad *pointer __asm__("$18");
    register int32_t angle __asm__("$2");
    const int8_t *offsets;
    register int32_t *positionArg __asm__("$4");
    register int32_t drawArgument __asm__("$4");
    register int32_t instructionMode __asm__("$4");
    register int32_t pointerCount __asm__("$5");

    {
        register int32_t *line __asm__("$16");
        __asm__("" : "=r"(camera) : "0"(camera));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        line = mapTextLines;
        do {
            register int32_t lineId __asm__("$4") = *line;
            register int32_t red __asm__("$5");
            register int32_t green __asm__("$6");
            register int32_t blue __asm__("$7");
            red = 0;
            green = 0;
            blue = 0;
            __asm__("" : "=r"(lineId), "=r"(red), "=r"(green), "=r"(blue)
                    : "0"(lineId), "1"(red), "2"(green), "3"(blue));
            line++;
            i++;
            TextSetStringIntensity(lineId, red, green, blue);
        } while ((uint32_t)i < 6);
    }
    {
        register int32_t a __asm__("$4") = 0;
        register int32_t b __asm__("$5") = 0;
        InterfaceSetMode(a, b);
    }
    {
        register int32_t level __asm__("$2") = mapLevel;
        register const MenuMap *table __asm__("$3");
        register int32_t offset __asm__("$2");
        __asm__("" : "=r"(level) : "0"(level));
        table = mapTable;
        __asm__("" : "=r"(level), "=r"(table) : "0"(level), "1"(table));
        offset = level * sizeof(*map);
        map = (const MenuMap *)(offset + (uintptr_t)table);
    }
    if (map->position) {
        if (map->selectMap)
            selected = map->selectMap();
        else
            selected = 1;
    } else {
        selected = 0;
    }

    base = mapPacketBase;
    drawArgument = -1;
    if (mapFlags & 0x80)
        goto draw_loaded_map;
    {
        register uint32_t spriteOffset __asm__("$2") = 0x1cf9c;
        register MapSprite *sprite __asm__("$3");
        __asm__("" : "=r"(spriteOffset) : "0"(spriteOffset));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        sprite = (MapSprite *)(base + spriteOffset);
        __asm__("" : "=r"(sprite), "=r"(i) : "0"(sprite), "1"(i));
        do {
            sprite->y = 0;
            sprite->x = 0;
            sprite++;
        } while (++i < 2);
        flushMapStream(drawArgument);
        sprintf(scratch.name, mapPictureFormat, selected);
        {
            register int32_t result __asm__("$2") =
                StreamHogBlock(scratch.name, (SfAddress)(uintptr_t)(base + 0x5f9c),
                               0x17000, 0, (SfAddress)(uintptr_t)menu_05598);
            drawArgument = 0;
            if (result)
                goto draw_loaded_map;
            mapStreamingFlags |= 0x80;
            positionArg = scratch.position.word;
            goto draw_pointer;
        }
    }
draw_loaded_map:
    loadMapPicture(drawArgument);
    positionArg = scratch.position.word;

draw_pointer:
    {
        register uint8_t *player __asm__("$16");
        register MapPosition *position __asm__("$2");
        register void (*transform)(const int32_t *, int16_t *) __asm__("$3");
        register uint32_t mask __asm__("$4");
        register volatile uint32_t *playerLocation __asm__("$5");
        register int32_t x __asm__("$7"), y __asm__("$6");
        register int32_t first __asm__("$6"), second __asm__("$7");
        register int32_t third __asm__("$8"), fourth __asm__("$9");
        __asm__("" : "=r"(positionArg) : "0"(positionArg), "m"(scratch.pad_40[7]));
        player = mapPlayer[0];
        position = *(MapPosition *volatile *)(player + 12);
        transform = ((const volatile MenuMap *)map)->position;
        __asm__("" : "=r"(position), "=r"(transform) : "0"(position), "1"(transform), "r"(player));
        first = position->word[0];
        second = position->word[1];
        third = position->word[2];
        fourth = position->word[3];
        __asm__("" : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                : "0"(first), "1"(second), "2"(third), "3"(fourth));
        scratch.position.word[0] = first;
        scratch.position.word[1] = second;
        scratch.position.word[2] = third;
        scratch.position.word[3] = fourth;
        __asm__("" : : "m"(scratch.position) : "$5");
        transform(positionArg, scratch.center);
        mask = ~0x00c00000u;
        playerLocation = &playerMapLocation;
        __asm__("" : "=r"(mask), "=r"(playerLocation) : "0"(mask), "1"(playerLocation));
        {
            register uint32_t location __asm__("$2") = *playerLocation;
            x = scratch.center[0];
            __asm__("" : "=r"(location), "=r"(x) : "0"(location), "1"(x));
            location &= mask;
            *(uint32_t *)playerLocation = location;
            if (x > 0) {
                __asm__("" : "=r"(location) : "0"(location));
                *playerLocation = (location & mask) | 0x00800000;
            }
        }
        y = scratch.center[1];
        if (y < 0) {
            register uint32_t location __asm__("$2") = *playerLocation;
            register uint32_t flags __asm__("$3");
            register uint32_t encoded __asm__("$2");
            __asm__("" : "=r"(location) : "0"(location));
            flags = location & mask;
            __asm__("" : "=r"(flags) : "0"(flags));
            encoded = location << 8;
            __asm__("" : "=r"(encoded) : "0"(encoded));
            encoded >>= 30;
            *playerLocation = flags | ((encoded | 1) << 22);
        }
        {
            register uint32_t location __asm__("$3") = *playerLocation;
            register uint32_t verticalMask __asm__("$4") = ~0x003fc000u;
            register uint32_t field __asm__("$2");
            __asm__("" : "=r"(location), "=r"(verticalMask) : "0"(location), "1"(verticalMask));
            location &= ~0x00003ff0u;
            __asm__("" : "=r"(location) : "0"(location));
            field = (x & 1023) << 4;
            location |= field;
            location &= verticalMask;
            __asm__("" : "=r"(location) : "0"(location));
            field = (y & 255) << 14;
            location |= field;
            *playerLocation = location;
        }
        {
            uint8_t *frame = *(uint8_t **)(*(uint8_t **)(player + 8) + 12);
            register int32_t horizontal __asm__("$5") = *(int16_t *)(frame + 4);
            register int32_t vertical __asm__("$4");
            __asm__("" : "=r"(horizontal) : "0"(horizontal));
            scratch.position.word[0] = horizontal;
            vertical = -*(int16_t *)(frame + 16);
            __asm__("" : "=r"(vertical) : "0"(vertical));
            scratch.position.word[1] = vertical;
            angle = ratan2(vertical, horizontal);
            __asm__("" : "=r"(angle) : "0"(angle));
            angle += 256;
        }
    }
    pointerCount = 0;
    if (angle < 0) {
        angle += 4096;
        if (angle < 0)
            angle += 511;
    }
    {
        register const int8_t (*table)[6] __asm__("$4");
        register int32_t index __asm__("$2");
        register int32_t tableOffset __asm__("$3");
        __asm__("" : "=r"(angle) : "0"(angle));
        index = angle >> 9;
        __asm__("" : "=r"(index) : "0"(index));
        table = mapPointerOffsets;
        __asm__("" : "=r"(table) : "0"(table));
        tableOffset = index * sizeof(*table);
        tableOffset += (uintptr_t)table;
        offsets = (const int8_t *)(uintptr_t)tableOffset;
    }
    {
        typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
        register const int8_t *offset __asm__("$3") = offsets;
        register uint8_t *xy __asm__("$4") = (uint8_t *)&scratch;
        __asm__("" : "=r"(offset), "=r"(xy), "=r"(pointerCount)
                : "0"(offset), "1"(xy), "2"(pointerCount));
        do {
            ((PointerField *)xy)->xy = *offset++;
            xy += 4;
        } while (++pointerCount < 6);
    }

    {
        register uint32_t quadOffset __asm__("$2") = 0x1d2b4;
        __asm__("" : "=r"(quadOffset) : "0"(quadOffset));
        pointer = (MapQuad *)(base + quadOffset);
    }
    EGSDisplayBuildPoly4F((uint8_t *)pointer, 0x005cffff, 0, 0, 0, 0);
    EGSDisplayBuildPoly4F((uint8_t *)(pointer + 1), 0, 0, 0, 0, 0);
    ((MapQuad *)(base + 0x1d2b4))->priority = 1;
    ((MapQuad *)(base + 0x1d2d4))->priority = 2;
    {
        register uint8_t *view __asm__("$17") = (uint8_t *)&scratch;
        register MapQuad *quad __asm__("$16");
        __asm__("" : "=r"(view) : "0"(view));
        quad = pointer;
        __asm__("" : "=r"(view), "=r"(quad) : "0"(view), "1"(quad));
        do {
            typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
            register int32_t j __asm__("$6") = 0;
            register uint8_t *field __asm__("$5") = view;
#define MAP_XY(x, y) (((uint32_t)(x) & 0xffff) | ((uint32_t)(y) << 16))
            quad->points[0] = MAP_XY(scratch.center[0] + scratch.pointer[2],
                                    scratch.center[1] + scratch.pointer[3]);
            quad->points[1] = MAP_XY(scratch.center[0] + scratch.pointer[0],
                                    scratch.center[1] + scratch.pointer[1]);
            quad->points[2] = MAP_XY((uint16_t)scratch.center[0], (uint16_t)scratch.center[1]);
            quad->points[3] = MAP_XY(scratch.center[0] + scratch.pointer[4],
                                    scratch.center[1] + scratch.pointer[5]);
            __asm__("" : "=r"(field), "=r"(j) : "0"(field), "1"(j));
            do {
                register int32_t val __asm__("$2") = ((PointerField *)field)->xy;
                __asm__("" : "=r"(val) : "0"(val));
                if (val > 0)
                    ((PointerField *)field)->xy = val + 1;
                else if (val < 0)
                    ((PointerField *)field)->xy = val - 1;
                field += 4;
            } while (++j < 6);
            if (!quad->link)
                EGSDisplayAddPoly(camera, (uint8_t *)quad);
        } while ((int32_t)(uintptr_t)++quad < (int32_t)(uintptr_t)(pointer + 2));
    }

    {
        register int32_t group __asm__("$22");
        register uint32_t lineOffset __asm__("$18");
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        group = 3;
        __asm__("" : "=r"(group) : "0"(group));
        lineOffset = 0x5f68;
        __asm__("" : "=r"(group), "=r"(lineOffset) : "0"(group), "1"(lineOffset));
        do {
            register uint8_t *line __asm__("$16") = base + lineOffset;
            EGSDisplayBuildLineF(line, 0x00f0b4b4, 0x04000400, 0x04000400);
            EGSDisplayAddPoly(camera, line);
            *(int16_t *)(line + 4) = group;
            lineOffset += 24;
        } while (++i < 2);
    }

    {
        register uint32_t visible __asm__("$23");
        register uint32_t visibilityResult __asm__("$2");
        register int32_t outline __asm__("$22");
        register int32_t count __asm__("$16") = map->count;
        instructionMode = 9;
        if (count <= 0)
            goto draw_instructions;
        i = 0;
        visibilityResult = sf_func_801425F0(instructionMode);
        __asm__("" : "=r"(count) : "0"(count), "r"(visibilityResult));
        visible = visibilityResult;
        if (count > 0) {
            outline = 2;
            __asm__("" : "=r"(outline), "=r"(visible), "=r"(i)
                    : "0"(outline), "1"(visible), "2"(i));
            do {
                register const uint32_t *markers __asm__("$2") = map->markers;
                register uint32_t markerOffset __asm__("$3");
                register uint32_t marker __asm__("$16"), packed __asm__("$16");
                register uint32_t quadIndex __asm__("$2");
                register uint32_t quadBase __asm__("$3");
                MapQuad *quad;
                __asm__("" : "=r"(markers) : "0"(markers));
                markerOffset = i * 4;
                marker = *(const uint32_t *)((const uint8_t *)markers + markerOffset);
                if (!(((int32_t)visible >> (marker & 15)) & 1))
                    goto next_marker;
                quadBase = 0x1d2f4;
                __asm__("" : "=r"(quadBase) : "0"(quadBase));
                quadIndex = (i << 6) + quadBase;
                quad = (MapQuad *)(base + quadIndex);
                EGSDisplayBuildPoly4F((uint8_t *)quad, 0x00c08000, 0, 0, 0, 0);
                EGSDisplayBuildPoly4F((uint8_t *)(quad + 1), 0, 0, 0, 0, 0);
                quad[1].priority = outline;
                if ((marker & 0x003ffff0) == 0x001509c0)
                    goto default_pos;
                {
                    register int32_t x __asm__("$3"), y __asm__("$2");
                    x = (int32_t)(marker << 18) >> 22;
                    x &= 65535;
                    __asm__("" : "=r"(x) : "0"(x));
                    y = (int32_t)(marker << 10) >> 24;
                    y = (uint32_t)y << 16;
                    packed = (uint32_t)x | (uint32_t)y;
                }
                goto draw_marker;
default_pos:
                packed = 0x04000400;
draw_marker:
                InterfacePlaceQuad((uint8_t *)quad, camera, packed, 1, 1);
                InterfacePlaceQuad((uint8_t *)(quad + 1), camera, packed, 2, outline);
next_marker:
                i++;
            } while (i < map->count);
        }
        __asm__ volatile("" : : "r"(visible));
        instructionMode = 9;
    }
#undef MAP_XY
draw_instructions:
    __asm__("" : "=r"(instructionMode) : "0"(instructionMode));
    iDrawInstructions(instructionMode, 10);
}

/* menu_05C94: Objectives menu list builder. Writes a header entry (D_8014B610) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_8014B614 header before the first) and failed ones (active and failed; a D_8014B618 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014B4E8 placeholder is used. The entry count is stored in D_8014AFFC. */
void menu_05C94(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x88]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern Obj *gObjectives;
    extern uint8_t D_8014B610[];
    extern uint8_t D_8014B614[];
    extern uint8_t D_8014B618[];
    extern uint8_t D_8014B4E8[];
    extern int32_t D_8014AFFC;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014B128;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8014B610;
    e++;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && !(gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_8014B614;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_8014B618;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->a = 1;
        e++;
        mGenericMenuEntries[1].b = D_8014B4E8;
        mGenericMenuEntries[1].c = src;
    }
    D_8014AFFC = e - mGenericMenuEntries;
}

/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014B128[];
    extern uint8_t *gObjectives;
    extern char *D_8014B61C;
    extern char *D_8014B620;
    extern char *D_8014B4E8;
    extern int32_t D_8014B01C;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014B128;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_8014B61C;
    e->data = src;
    src += 4;
    e++;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && !(*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            e->type = 1;
            e->text = (char **)(gObjectives + 0xe0) + i;
            e->data = src;
            src += 8;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && (*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            if (n == 0) {
                e->type = 0;
                e->text = &D_8014B620;
                e->data = src;
                src += 4;
                e++;
            }
            e->type = 1;
            e->text = (char **)(gObjectives + 0xe0) + i;
            e->data = src;
            src += 8;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->type = 1;
        e->text = &D_8014B4E8;
        e->data = src;
        e++;
    }
    D_8014B01C = e - mGenericMenuEntries;
}

/* Bulk sweep round 11: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* menu_06178: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void menu_06178(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern int32_t D_8014B03C;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80114920 + 13672) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014B128[i];
        }
        m[3].c = &MenuSource_8014B128[3];
        m[3].a = 0;
        D_8014B03C = 4;
        m[3].b = &gBriefings[4];
    }
}

/* menu_06204: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80120906. Counterpart of iLeaveCentering. */
void menu_06204(void)
{
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t D_8014B1D8[];
    extern char *D_8014B634;
    extern int32_t MenuGlobal_8014B1B4;
    extern uint16_t gScreenOffset[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80120906;
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    uint32_t i;
    int32_t string;
    int16_t *rect;
    uint8_t **menu;
    uint8_t *base;
    uint8_t *poly;

    InterfaceSetMode(0, 1);
    iDrawInstructions(10, 10);
    for (i = 0; i < 6; i++)
        TextSetStringIntensity(D_8014B1D8[i], 0, 0, 0);
    menu = MenuGlobal_80114920;
    string = TextAddPersistentString(D_8014B634, *menu + 0x3568, 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + 0x1d538;
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[0x1d547] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014B1B4 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80120906 |= 1;
}
