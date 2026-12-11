#include "sf/recovered.h"

void iInterfaceUpdateMarkers(uint8_t *hud)
{
    typedef union {
        int32_t packed;
        uint8_t component[4];
    } Color;
    typedef struct {
        int32_t text, playerId;
        uint32_t firstPoly[6], secondPoly[6];
    } Marker;
    typedef struct Link {
        Marker *marker;
        struct Link *previous, *next;
    } Link;
    typedef struct {
        int32_t id;
        uint8_t pad004[220];
        void **camera;
        uint8_t pad0e4[692];
        uint8_t hidden;
    } Player;
    typedef struct {
        uint8_t pad000[28];
        void *display;
        Player *player;
        uint8_t pad024[4];
        int32_t active;
        uint8_t pad02c[692];
        Link *markers;
        uint8_t pad2e4[2424];
        Color palette[3];
    } Interface;
    struct {
        Color flash, normal, spare[2], blend, unused1;
        Color savedSecondary, unused2, savedMain, unused3, savedAccent, unused4;
    } colors;
    extern void setupCamera(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void deletePoly(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void setHUDColor(Interface *, int32_t, int32_t, int32_t) __asm__("iInterfaceHUDColor");
    extern void removeMarker(Link **, Link *) __asm__("EGSListRemove");
    extern void positionMarker(Interface *, Marker *) __asm__("iInterfaceMoveMarker");
    extern int32_t markerTicks[] __asm__("gSystemTick");
    extern int32_t rcos(int32_t);
    register Interface *interface __asm__("$17") = (Interface *)hud;
    register Link *link __asm__("$19");
    Link *next;
    register Marker *marker __asm__("$18");
    register int32_t visible __asm__("$23");
    register int32_t currentPlayer __asm__("$22");
    int32_t first;
    register int32_t second __asm__("$16");
    register uint8_t *colorOut __asm__("$21");
    register Color *palette __asm__("$20");
    int32_t weight;

#define BLEND_COLOR(last) do {                                \
        register int32_t full __asm__("$10") = 256;            \
        register int32_t otherWeight __asm__("$9");           \
        register uint8_t *out __asm__("$3");                  \
        register uint8_t *base __asm__("$4");                 \
        register uint8_t *from __asm__("$5");                 \
        register uint8_t *end __asm__("$8");                  \
        __asm__ ("" : "=r"(full) : "0"(full));                 \
        otherWeight = full - weight;                          \
        __asm__ ("" : "=r"(otherWeight) : "0"(otherWeight));   \
        out = colorOut;                                       \
        from = colors.normal.component;                       \
        base = colors.flash.component;                        \
        if (last)                                             \
            __asm__ ("" : "=r"(out) : "0"(out));              \
        end = (last ? out : colorOut) + 3;                    \
        __asm__ ("" : "=r"(out), "=r"(base), "=r"(from), "=r"(end), "=r"(otherWeight) \
                    : "0"(out), "1"(base), "2"(from), "3"(end), "4"(otherWeight)); \
        colors.blend.component[3] = 0;                         \
        do {                                                  \
            register int32_t component __asm__("$2") = *base; \
            register int32_t bright __asm__("$6");            \
            register int32_t ordinary __asm__("$11");          \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            bright = weight * component;                      \
            __asm__ ("" : "=r"(bright) : "0"(bright));         \
            component = *from;                                \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            ordinary = otherWeight * component;              \
            __asm__ ("" : "=r"(ordinary) : "0"(ordinary));    \
            ++base;                                           \
            component = (bright + ordinary) >> 8;             \
            __asm__ ("" : "=r"(component) : "0"(component));  \
            *out++ = component;                               \
            if ((int32_t)out >= (int32_t)end)                  \
                break;                                        \
            ++from;                                           \
        } while (1);                                          \
    } while (0)

    __asm__ ("" : "=r"(interface) : "0"(interface));
    link = interface->markers;
    if (interface->player)
        setupCamera(*interface->player->camera);
    if (!link)
        return;
    colorOut = colors.blend.component;
    __asm__ ("" : "=r"(colorOut) : "0"(colorOut));
    while (link) {
        register int32_t markerOwner __asm__("$4");
        register int32_t showing __asm__("$2");
        marker = link->marker;
        __asm__ ("" : "=r"(marker) : "0"(marker));
        showing = TextIsStringShowing(marker->text);
        markerOwner = marker->playerId;
        __asm__ ("" : "=r"(markerOwner) : "0"(markerOwner));
        currentPlayer = markerOwner == interface->player->id;
        __asm__ ("" : "=r"(currentPlayer), "=r"(showing) : "0"(currentPlayer), "1"(showing));
        visible = showing;
        if (currentPlayer) {
            register int32_t color __asm__("$10");
            register int32_t phase __asm__("$4");
            if (!visible)
                goto fade;
            palette = interface->palette;
            __asm__ ("" : "=r"(palette) : "0"(palette));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = interface->palette[1].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            colors.savedSecondary.packed = color;
            colors.normal.packed = color;
            color = interface->palette[0].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedMain.packed = color;
            color = interface->palette[2].packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.savedAccent.packed = color;
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            first = colors.blend.packed;
            __asm__ ("" : "=r"(first) : "0"(first));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = markerTicks[0];
            __asm__ ("" : "=r"(phase) : "0"(phase));
            color = 255;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.flash.packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            colors.normal.packed = color;
            second = colors.blend.packed;
            __asm__ ("" : "=r"(second) : "0"(second));
            weight = (rcos(phase << 8) + 4096) >> 5;
            BLEND_COLOR(1);
            setHUDColor(interface, first, second, colors.blend.packed);
            color = colors.savedSecondary.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[1].packed = color;
            color = colors.savedMain.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[0].packed = color;
            color = colors.savedAccent.packed;
            __asm__ ("" : "=r"(color) : "0"(color));
            palette[2].packed = color;
        }
        if (visible && interface->active >= 0) {
            if (!currentPlayer || interface->player->hidden)
                goto show;
        }
fade:
        TextSetStringIntensity(marker->text, 0, 0, 0);
        if (marker->firstPoly[0]) {
            register uint32_t *poly __asm__("$16") = marker->firstPoly;
            __asm__ ("" : "=r"(poly) : "0"(poly));
            deletePoly(interface->display, poly);
            deletePoly(interface->display, marker->secondPoly);
        }
        next = link->next;
        if (!visible) {
            __asm__ ("" : "=r"(visible) : "0"(visible));
            if (currentPlayer) {
                setHUDColor(interface, interface->palette[1].packed,
                            interface->palette[0].packed, interface->palette[2].packed);
            }
            marker->playerId = 0;
            marker->text = -1;
            removeMarker(&interface->markers, link);
        }
        link = next;
        continue;
show:
        TextSetStringIntensity(marker->text, 128, 128, 128);
        positionMarker(interface, marker);
        link = link->next;
    }
#undef BLEND_COLOR
}
