#include "sf/recovered.h"

extern SfAddress sf_level_permanent_hog_word;
uint32_t sf_level_model_lookup_call_view(SfAddress header, uint32_t value,
                                         uint32_t *output);

uint32_t LevelGetModel(uint32_t value, uint32_t *output)
{
    uint32_t result =
        sf_level_model_lookup_call_view(sf_level_permanent_hog_word, value,
                                        output);

    if (result)
        *output = 0;
    return result;
}
