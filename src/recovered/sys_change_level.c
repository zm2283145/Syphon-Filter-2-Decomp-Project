#include "sf/recovered.h"

void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing)
{
    SfRectangleView rectangle = sf2_change_clear_rectangle;
    char sound_name[32];
    uint8_t sound_result[32];
    char fog_name[80];
    SfAddress heap;

    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    if ((uint32_t)level >= 43)
        level = 0;
    gContinueLevel[0] = 0;
    sf2_level_index[0] = (int16_t)level;
    if (level >= 23)
        sf2_change_multiplayer[0] = 1;
    else
        sf2_change_multiplayer[0] = 0;
    sprintf(fog_name, sf2_change_fog_format,
            (const char *)(uintptr_t)sf2_level_names[sf2_level_index[0]]);
    EGSFileOpenFog(fog_name);
    SysLoadOverlay(sf2_change_overlay_name, sf2_change_overlay_destination, 0);
    EGSMemSetHeap(gLevelStartHeap[0]);
    sprintf(sound_name, sf2_change_sound_format,
            (const char *)(uintptr_t)sf2_level_names[sf2_level_index[0]]);
    sf2_change_init_sound(sound_name, 0, sound_result, 0);
    heap = EGSMemGetHeap();
    gLevelPostSoundHeap[0] = heap;
    sf2_change_clear_heap(heap);
    if (pushing)
        SysStatePush(12);
    else
        SysHalt(4);
    gContinueLevel[0] = !no_continue;
}
