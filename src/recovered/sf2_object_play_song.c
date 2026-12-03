#include "sf/recovered.h"

/* ObjectPlaySong: SYPHON.MAP name (adapted from SF3 main-a's match). Looks up bank/song with ObjectGetSong; bank 0 song 13
 * plays the periodic song, song -1 plays nothing, and bank 0 song 42 plays without its source object when gSysInfo[0]
 * is 7. Returns the voice from SysPlaySong (or the song id). */
int16_t ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t bank, int32_t song, int32_t source, int32_t flags)
{
    extern int16_t gSysInfo[];
    extern void ObjectGetSong(int32_t a, int32_t b, int32_t c, int32_t *bank, int32_t *song);
    extern int32_t SysPlaySong(int32_t bank, int32_t song, int32_t source, int32_t flags);
    extern void SysSoundPlayPeriodicSong(int32_t a, int32_t b, int32_t source, int32_t flags);
    int32_t src;

    ObjectGetSong(a, b, c, &bank, &song);
    if (bank != 0 || song != 13) {
        if (song == -1) {
            return -1;
        }
        src = source;
        if (bank == 0 && song == 42 && gSysInfo[0] == 7) {
            src = 0;
        }
        return SysPlaySong(bank, song, src, flags);
    }
    SysSoundPlayPeriodicSong(0, 13, source, flags);
    return song;
}