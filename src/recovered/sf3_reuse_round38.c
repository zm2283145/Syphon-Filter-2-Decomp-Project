#include "sf/recovered.h"

void GameSysTableHook(void)
{
    sf2_game_sys_table_slot = (SfAddress)(uintptr_t)gameSysTable;
    __asm__ volatile ("" : : : "memory");
}
