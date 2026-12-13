#include "sf/recovered.h"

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
