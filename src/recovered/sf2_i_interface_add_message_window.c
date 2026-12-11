#include "sf/recovered.h"

int32_t iInterfaceAddMessageWindow(char *iface)
{
    int32_t left, right, center, leftOfWindow, top, y, window;

    right = *(int32_t *)(iface + 20);
    left = *(int32_t *)(iface + 12);
    center = (right + left - 210) / 2;
    leftOfWindow = center < left;
    top = *(int32_t *)(iface + 8) - 8;
    y = *(int32_t *)(iface + 24) + top;
    if (leftOfWindow)
        y -= 20;
    center += *(int32_t *)(iface + 4);
    window = TextAddWindow(center, y, 210, 60);
    TextSetWindowBackground(window, (uint8_t *)iface + 704);
    *(int32_t *)(iface + 700) = window;
    return window;
}
