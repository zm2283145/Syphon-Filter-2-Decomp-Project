#include "sf/recovered.h"

void iMenuDeleteSlider(uint8_t *widget)
{
    extern SfAddress menuDisplay_8011F9C4;
    extern void MenuCallee_800128D8(SfAddress display, uint8_t *item);
    SfAddress display = menuDisplay_8011F9C4;
    uint8_t *item;
    if (*(SfAddress *)(widget + 0)) {
        MenuCallee_800128D8(display, widget);
    }
    item = widget + 0x18;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
    item = widget + 0x30;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
    item = widget + 0x50;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
}
