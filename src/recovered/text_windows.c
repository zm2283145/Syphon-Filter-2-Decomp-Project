#include "sf/recovered.h"

void TextSetWindowJustification(uint32_t index, int32_t justification)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        switch (justification) {
        case 0:
            window->flags |= 4;
            window->flags &= ~8u;
            break;
        case -1:
            window->flags &= ~4u;
            window->flags &= ~8u;
            break;
        case 1:
            window->flags &= ~4u;
            window->flags |= 8;
            break;
        }
    }
}

void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
    }
}

void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (window) {
        window->color[0] = (uint8_t)color0;
        window->color[1] = (uint8_t)color1;
        window->color[2] = (uint8_t)color2;
    }
}

uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    uint8_t *previous = 0;
    if (window) {
        previous = (uint8_t *)(uintptr_t)window->background;
        window->background = (SfAddress)(uintptr_t)packet;
        window->flags |= 0x24;
        EGSDisplayBuildPoly4F(packet, 0, 0, 0, 0, 0);
        *(uint16_t *)(packet + 4) = 7;
    }
    return previous;
}

uint32_t iTextRemoveWindow(SfTextWindowView *window)
{
    SfListNode *node;
    if ((SfAddress)(uintptr_t)window >=
        (SfAddress)(uintptr_t)(mWindowList + 8))
        return 0;
    if (window->strings) {
        node = (SfListNode *)(uintptr_t)window->strings;
        do {
            iTextRemoveString((SfTextStringView *)(uintptr_t)node->value);
            node = (SfListNode *)(uintptr_t)node->next;
        } while (node);
    } else
        window->flags &= ~1u;
    return 1;
}

uint32_t TextRemoveWindow(uint32_t index)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    iMaybeTextUpdate();
    if (window)
        return (uint8_t)iTextRemoveWindow(window);
    return 0;
}

uint32_t TextRemoveWindowNow(uint32_t index)
{
    SfTextWindowView *window = sf2_text_window_for_index(index);
    if (!window)
        return 0;
    while (window->strings) {
        iTextDeleteString((SfTextStringView *)(uintptr_t)
            ((SfListNode *)(uintptr_t)window->strings)->value);
        EGSListRemove(&window->strings,
                      (SfListNode *)(uintptr_t)window->strings);
    }
    window->flags &= ~1u;
    if (window->background &&
        *(uint32_t *)(uintptr_t)window->background != 0)
        EGSDisplayDeletePoly(gTextCamera,
                             (uint8_t *)(uintptr_t)window->background);
    iMaybeTextUpdate();
    return 1;
}

int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height)
{
    SfTextWindowView *window = mWindowList;
    int32_t index;
    for (index = 0; index < 8; ++index, ++window) {
        if (window->x == x && window->y == y &&
            window->width == width && window->height == height) {
            SfListNode *node;
            window->flags |= 3;
            if (window->strings) {
                node = (SfListNode *)(uintptr_t)window->strings;
                do {
                    SfTextStringView *string =
                        (SfTextStringView *)(uintptr_t)node->value;
                    if (gSystemTick[0] >= string->deadline_08) {
                        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
                        iTextDeleteString(string);
                        EGSListRemove(&window->strings, node);
                        node = next;
                    } else
                        node = (SfListNode *)(uintptr_t)node->next;
                } while (node);
            }
            window->unknown_07 = 0;
            return index;
        }
    }
    window = mWindowList;
    index = 0;
    /* Retail reads the next slot's flags before checking the index bound. */
    while ((window->flags & 1) && index < 8) {
        ++window;
        ++index;
    }
    if (index >= 8)
        return -1;
    window->color[0] = window->color[1] = window->color[2] = 0x80;
    window->x = (int16_t)x;
    window->y = (int16_t)y;
    window->width = (int16_t)width;
    window->height = (int16_t)height;
    window->background = 0;
    window->unknown_07 = 0;
    window->flags = 3;
    return index;
}
