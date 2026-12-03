#include "sf/recovered.h"

int32_t TextAddString(uint32_t id, SfAddress text, uint32_t flags, int32_t duration)
{
    extern int32_t iTextAddStringCommon(SfTextWindowView *window, SfAddress text, uint32_t flags, int32_t duration, uint16_t *x, uint16_t *y);
    uint16_t x;
    uint16_t y;
    SfTextWindowView *window = sf2_text_window_for_index(id);
    int32_t ticket;
    uint8_t *string;
    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    ticket = iTextAddStringCommon(window, text, flags, duration, &x, &y);
    if (ticket != -1) {
        string = iGetString(ticket);
        *(SfAddress *)(string + 24) = 0;
        EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
        if (window->flags & 4) {
            string[0x14] |= 8;
            *(int16_t *)(string + 14) += window->width / 2;
            iPlaceString((SfTextStringView *)string);
        } else if (window->flags & 8) {
            string[0x14] |= 0x40;
            *(int16_t *)(string + 14) += window->width;
            iPlaceString((SfTextStringView *)string);
        }
    }
    return ticket;
}

void TextActivateAllWindows(uint32_t activate)
{
    SfTextWindowView *window = mWindowList;
    int32_t i;
    SfListNode *node;
    uint8_t *string;
    typedef struct SfTextCharView { uint32_t word[4]; } SfTextCharView;
    SfTextCharView *character;
    for (i = 0; i < 9; i++, window++) {
        if (i == 8 || (window->flags & 1)) {
            if (i < 8) {
                node = (SfListNode *)(uintptr_t)window->strings;
                if ((uint8_t)activate) {
                    window->flags |= 2;
                } else {
                    window->flags &= ~2;
                }
            } else {
                node = (SfListNode *)(uintptr_t)mPersistentText;
            }
            for (; node; node = (SfListNode *)(uintptr_t)node->next) {
                string = (uint8_t *)(uintptr_t)node->value;
                character = (SfTextCharView *)(*(uint8_t **)string + *(uint16_t *)(string + 12) * 16);
                if ((uint8_t)activate) {
                    string[0x14] &= ~0x10;
                    while (*(SfTextCharView **)string < character--) {
                        if (character->word[0] == 0x80000000) {
                            EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        }
                    }
                } else {
                    string[0x14] |= 0x10;
                    while (*(SfTextCharView **)string < character--) {
                        EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        character->word[0] = 0x80000000;
                    }
                }
            }
        }
    }
    if ((uint8_t)activate) {
        iMaybeTextUpdate();
    }
}

int16_t *iTextWindowRect(SfTextWindowView *window)
{
    /* sf_text_window_rect: authored name for the function-static RECT that the MAP lists as "rect.448". */
    extern int16_t sf_text_window_rect[4];
    extern int16_t *iTextStringRect(uint8_t *string, int32_t all);
    SfListNode *node = (SfListNode *)(uintptr_t)window->strings;
    int16_t *rect;
    uint8_t *first = (uint8_t *)(uintptr_t)node->value;
    if (node) {
        rect = iTextStringRect(first, 1);
        sf_text_window_rect[0] = rect[0];
        sf_text_window_rect[1] = rect[1];
        sf_text_window_rect[2] = rect[2];
        sf_text_window_rect[3] = rect[3];
        while ((node = (SfListNode *)(uintptr_t)node->next) != 0) {
            rect = iTextStringRect((uint8_t *)(uintptr_t)node->value, 1);
            if (rect[0] < sf_text_window_rect[0]) {
                sf_text_window_rect[2] += sf_text_window_rect[0] - rect[0];
                sf_text_window_rect[0] = rect[0];
            }
            if (rect[1] < sf_text_window_rect[1]) {
                sf_text_window_rect[3] += sf_text_window_rect[1] - rect[1];
                sf_text_window_rect[1] = rect[1];
            }
            if (rect[0] + rect[2] > sf_text_window_rect[0] + sf_text_window_rect[2]) {
                sf_text_window_rect[2] = rect[0] + rect[2] - sf_text_window_rect[0];
            }
            if (rect[1] + rect[3] > sf_text_window_rect[1] + sf_text_window_rect[3]) {
                sf_text_window_rect[3] = rect[1] + rect[3] - sf_text_window_rect[1];
            }
        }
        sf_text_window_rect[0] -= 3;
        sf_text_window_rect[1] -= 2;
        sf_text_window_rect[2] += 7;
        sf_text_window_rect[3] += 4;
    } else {
        sf_text_window_rect[3] = 0;
        sf_text_window_rect[2] = 0;
        sf_text_window_rect[1] = 0;
        sf_text_window_rect[0] = 0;
    }
    return sf_text_window_rect;
}
