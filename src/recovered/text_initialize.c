#include "sf/recovered.h"

void TextInitialize(uint32_t value)
{
    SfOffset4 defaults = sf2_text_camera_defaults;
    SfTextWindowView *window = mWindowList;
    SfTextStringView *string = mStringCache;
    int32_t i;
    if (value) {
        EGSCameraCreate(0, &defaults, 1, &sf2_text_camera_parameter, 4, 4, 0,
                        &gTextCamera);
        *(uint16_t *)(uintptr_t)(gTextCamera + 6) |= 1;
    }
    mCurSpriteIndex = 0;
    mCurStringIndex = 0;
    mNextUpdate = 0xFFFFFFFFu;
    for (i = 0; i < 8; ++i, ++window) {
        window->width = window->height = window->x = window->y = 0;
        window->strings = 0;
        window->flags = 0;
        window->color[0] = window->color[1] = window->color[2] = 128;
        window->unknown_07 = 0;
        window->background = 0;
    }
    for (i = 0; i < 64; ++i, ++string) {
        string->count = 0;
        string->deadline_08 = 0;
        string->unknown_04 = 0;
        string->glyphs = 0;
        string->next = 0;
        string->flags = 0;
    }
    mPersistentText = 0;
    TextSpriteInitialize(mTextSpriteCache, 175);
}
