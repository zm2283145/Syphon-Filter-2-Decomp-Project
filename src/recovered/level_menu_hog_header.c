#include "sf/recovered.h"

extern uint32_t sf_level_menu_hog_header_word;

uint32_t LevelGetMenuHogHeader(void)
{
    return sf_level_menu_hog_header_word;
}
