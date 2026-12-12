#include "sf/recovered.h"

void iSetupTally(void)
{
    typedef struct {
        uint8_t pad_00[12];
        int32_t round_ticks;
        int32_t pad_10;
        int32_t round_wins, round_deaths, round_kills;
        int32_t pad_20[2];
        int32_t matches, best_ticks, wins, deaths, kills;
        int32_t pad_3c[2];
    } SfTallyPlayer;
    typedef struct {
        uint32_t flags;
        char *text;
        uint32_t pad_08;
    } SfTallyLabel;
    extern uint8_t *mData;
    extern uint8_t tallyArena;
    extern char **tallyArenaNames;
    extern const char titleMpHogName[], tallyTimeFormat[], tallyRoundFormat[], tallyTotalFormat[];
    extern uint32_t tallyElapsedTicks;
    extern char tallyArenaText[], tallyElapsedText[], tallyShortLabels[][4];
    extern char *tallyHeaderText[2];
    extern char *tallyStatsHeading[];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    char buffer[40];
    int32_t window, index, elapsed, seconds;
    register char *heading __asm__("$6");
    register SfTallyPlayer *base __asm__("$22");
    SfTallyLabel *label = tallyLabels;
    SfTallyPlayer *player, *opponent;
    char (*shortLabel)[4];

    InterfaceSetMode(0, 9);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x1acc0));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x1acc0),
                            (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    iTallySpriteLoader((uint32_t)-1);

    strcpy(tallyArenaText, tallyArenaNames[tallyArena]);
    elapsed = tallyElapsedTicks / 20;
    label->flags = 0;
    (label++)->text = (char *)tallyHeaderText;
    sprintf(tallyElapsedText, tallyTimeFormat, elapsed / 60, elapsed % 60);
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
    index = 117;
    shortLabel = tallyShortLabels;
    do {
        label->text = *shortLabel++;
        index++;
        label->flags = 0;
        label++;
    } while (index < 122);

    window = TextAddWindow(-73, -28, 146, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    window = TextAddWindow(-168, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8008) = window;
    window = TextAddWindow(-114, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    *(int32_t *)(mData + 0x800c) = window;
    window = TextAddWindow(72, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8010) = window;
    window = TextAddWindow(126, 4, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    base = tallyPlayers;
    *(int32_t *)(mData + 0x8014) = window;

    for (index = 0, player = base; index < 2; index++, player++) {
        int32_t offset;
        /* Keep the current record as the induction pointer. */
        __asm__("" : "=r"(player) : "0"(player));
        player->wins += player->round_wins;
        player->kills += player->round_kills;
        player->deaths += player->round_deaths;

        opponent = (SfTallyPlayer *)((1 - index) * sizeof(*base) + (uintptr_t)base);
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;

        seconds = opponent->round_ticks / 20;
        heading = tallyStatsHeading[0];
        sprintf(buffer, tallyRoundFormat, heading, player->round_wins,
                player->round_kills, player->round_deaths, seconds / 60, seconds % 60);
        offset = index * 8;
        TextAddString(*(int32_t *)(mData + offset + 0x8008), buffer, -1, 0);

        seconds = opponent->best_ticks / 20;
        heading = tallyStatsHeading[1];
        sprintf(buffer, tallyTotalFormat, heading, player->wins,
                player->kills, player->deaths, seconds / 60, seconds % 60, player->matches);
        TextAddString(*(int32_t *)(mData + offset + 0x800c), buffer, -1, 0);
    }
}
