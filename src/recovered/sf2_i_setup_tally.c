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
    extern char *tallyStatsHeading[2];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    extern int32_t formatTally(char *, const char *, char *, int32_t) __asm__("sprintf");
    /* The variadic tail occupies the o32 outgoing stack slots before the text buffer. */
    struct {
        int32_t words[6];
        char text[40];
    } format;
    int32_t window;
    register int32_t index __asm__("$19");
    register SfTallyPlayer *base __asm__("$22");
    SfTallyPlayer *player;
    register SfTallyPlayer *opponent __asm__("$18");
    register SfTallyLabel *label __asm__("$16");
    char (*shortLabel)[4];
    register char **headings __asm__("$23");
    register int32_t tickReciprocal __asm__("$21");
    register int32_t minuteReciprocal __asm__("$20");

    InterfaceSetMode(0, 9);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x1acc0));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x1acc0),
                            (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    iTallySpriteLoader((uint32_t)-1);
    {
        register char *arenaText __asm__("$4");
        register const char *arenaName __asm__("$5") = tallyArenaNames[tallyArena];
        __asm__ volatile ("la %1,tallyArenaText\n\t.set\tnoreorder\n\t"
                          "jal strcpy\n\taddiu %0,$0,117\n\t.set\treorder"
                          : "=r"(index), "=&r"(arenaText), "=r"(arenaName)
                          : "2"(arenaName)
                          : "$2", "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
                            "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
    }

    {
        register uint32_t ticks __asm__("$3") = tallyElapsedTicks;
        register int32_t seconds __asm__("$7"), minutes __asm__("$6");
        register char *headingText __asm__("$2");
        register char *elapsed __asm__("$4");
        register const char *timeFormat __asm__("$5");
        __asm__ volatile (".set\tnoreorder\n\tlui $2,0xcccc\n\tori $2,$2,0xcccd\n\t"
                          "multu %1,$2\n\tlui $2,0x8888\n\tmfhi $8\n\tori $2,$2,0x8889\n\t"
                          "srl %0,$8,4\n\tmult %0,$2\n\t.set\treorder"
                          : "=r"(seconds) : "r"(ticks) : "$2", "$8", "hi", "lo");
        label = tallyLabels;
        label->flags = 0;
        label++;
        elapsed = tallyElapsedText;
        timeFormat = tallyTimeFormat;
        __asm__ ("" : "=r"(elapsed), "=r"(timeFormat)
                 : "0"(elapsed), "1"(timeFormat), "r"(label));
        headingText = (char *)tallyHeaderText;
        __asm__ volatile ("sw %0,tallyLabels+4"
                          : : "r"(headingText), "r"(elapsed), "r"(timeFormat) : "memory");
        __asm__ volatile (".set\tnoreorder\n\tsra $2,%1,31\n\tmfhi $8\n\t"
                          "addu %0,$8,%1\n\tsra %0,%0,5\n\tsubu %0,%0,$2\n\t.set\treorder"
                          : "=r"(minutes) : "r"(seconds), "r"(elapsed), "r"(timeFormat)
                          : "$2", "$8");
        sprintf(elapsed, timeFormat, minutes, seconds - minutes * 60);
    }
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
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
    {
        register int32_t x __asm__("$4") = -168;
        register int32_t y __asm__("$5") = 4;
        register int32_t width __asm__("$6") = 43;
        register int32_t height __asm__("$7") = 170;
        __asm__("" : "=r"(x), "=r"(y), "=r"(width), "=r"(height) : "0"(x), "1"(y), "2"(width), "3"(height));
        index = 0;
        tickReciprocal = 0x66666667;
        headings = tallyStatsHeading;
        __asm__("" : "=r"(index), "=r"(tickReciprocal), "=r"(headings)
                : "0"(index), "1"(tickReciprocal), "2"(headings));
        minuteReciprocal = (int32_t)0x88880000U;
        __asm__("" : "=r"(minuteReciprocal) : "0"(minuteReciprocal));
        *(int32_t *)(mData + 0x8004) = window;
        minuteReciprocal |= 0x8889;
        window = TextAddWindow(x, y, width, height);
    }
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
    __asm__ volatile("" : "=r"(base) : "0"(base) : "memory");
    *(int32_t *)(mData + 0x8014) = window;

    player = base;
    do {
        register int32_t seconds __asm__("$5");
        register int32_t ticks __asm__("$2");
        register int32_t remainder __asm__("$2");
        register char *heading __asm__("$6");
        register int32_t minutes __asm__("$3");
        register int32_t hi __asm__("$8");
        register int32_t sign __asm__("$2");
        int32_t productHigh;
        register int32_t windowOffset __asm__("$16");
        register char *destination __asm__("$4");
        register char *display __asm__("$5");
        register int32_t left __asm__("$6");
        register const char *totalFormat __asm__("$5");
        register int32_t wins __asm__("$7");
        register uint8_t *windowData __asm__("$2");
        __asm__("" : "=r"(player) : "0"(player));
        {
            register int32_t offset __asm__("$2"), kills __asm__("$2"), previousWins __asm__("$2");
            register int32_t roundWins __asm__("$3"), deaths __asm__("$3");
            register int32_t roundKills __asm__("$4"), roundDeaths __asm__("$5");
            __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                              : "=&r"(previousWins), "=&r"(roundWins), "=&r"(roundKills), "=&r"(roundDeaths)
                              : "m"(player->wins), "m"(player->round_wins), "m"(player->round_kills), "m"(player->round_deaths));
            player->wins = previousWins + roundWins;
            __asm__ volatile ("lw %0,%2\n\tlw %1,%3"
                              : "=&r"(kills), "=&r"(deaths)
                              : "m"(player->kills), "m"(player->deaths), "m"(player->wins));
            kills += roundKills;
            deaths += roundDeaths;
            __asm__ ("" : "=r"(kills), "=r"(deaths) : "0"(kills), "1"(deaths));
            player->deaths = deaths;
            __asm__ volatile ("addiu $3,$0,1\n\tsubu $3,$3,%3\n\tsw %2,%1\n\t"
                              "sll %0,$3,4\n\taddu %0,%0,$3\n\tsll %0,%0,2"
                              : "=r"(offset), "=m"(player->kills)
                              : "0"(kills), "r"(index), "m"(player->deaths)
                              : "$3");
            __asm__("addu %0,%1,%2" : "=r"(opponent) : "r"(offset), "r"(base));
        }
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;
        ticks = opponent->round_ticks;
        __asm__(".set\tnoreorder\n\tmult %1,%2\n\tsra $2,$2,31\n\tmfhi $8\n\tsra $3,$8,3\n\tsubu %0,$3,$2\n\t.set\treorder"
                : "=r"(seconds), "=r"(ticks) : "r"(tickReciprocal), "1"(ticks)
                : "$3", "$8", "hi", "lo");
        __asm__("mult %1,%2" : "=h"(productHigh) : "r"(seconds), "r"(minuteReciprocal) : "lo");
        heading = headings[0];
        __asm__("" : "=r"(heading) : "0"(heading));
        __asm__ volatile ("lw $2,%2\n\tnop\n\tsw $2,%0\n\tlw $2,%3\n\tnop\n\tsw $2,%1"
                          : "=m"(format.words[0]), "=m"(format.words[1])
                          : "m"(player->round_kills), "m"(player->round_deaths), "r"(heading)
                          : "$2");
        sign = seconds >> 31;
        __asm__("" : "=r"(sign) : "0"(sign));
        hi = productHigh;
        __asm__("" : "=r"(hi) : "0"(hi));
        minutes = ((hi + seconds) >> 5) - sign;
        remainder = seconds - minutes * 60;
        __asm__("" : "=r"(remainder) : "0"(remainder));
        format.words[2] = minutes;
        format.words[3] = remainder;
        __asm__ volatile ("" : : "m"(format.words[2]), "m"(format.words[3]));
        formatTally(format.text, tallyRoundFormat, heading, player->round_wins);
        __asm__ volatile ("la %0,%1" : "=r"(display) : "m"(format.text[0]));
        left = -1;
        __asm__ ("" : "=r"(left) : "0"(left), "r"(display));
        windowOffset = index * 8;
        TextAddString(*(int32_t *)(mData + windowOffset + 0x8008), display, left, 0);
        ticks = opponent->best_ticks;
        __asm__(".set\tnoreorder\n\tmult %1,%2\n\tsra $2,$2,31\n\tmfhi $8\n\tsra $3,$8,3\n\tsubu %0,$3,$2\n\t.set\treorder"
                : "=r"(seconds), "=r"(ticks) : "r"(tickReciprocal), "1"(ticks)
                : "$3", "$8", "hi", "lo");
        __asm__("mult %1,%2" : "=h"(productHigh) : "r"(seconds), "r"(minuteReciprocal) : "lo");
        heading = headings[1];
        __asm__("" : "=r"(heading) : "0"(heading));
        __asm__ volatile ("lw $2,%4\n\taddiu %0,%6,1\n\tsw $2,%2\n\t"
                          "lw $2,%5\n\tla %1,%7\n\tsw $2,%3"
                          : "=r"(index), "=&r"(destination), "=m"(format.words[0]), "=m"(format.words[1])
                          : "m"(player->kills), "m"(player->deaths), "0"(index), "m"(format.text[0]), "r"(heading)
                          : "$2");
        sign = seconds >> 31;
        __asm__("" : "=r"(sign) : "0"(sign));
        hi = productHigh;
        __asm__("" : "=r"(hi) : "0"(hi));
        minutes = ((hi + seconds) >> 5) - sign;
        remainder = seconds - minutes * 60;
        __asm__("" : "=r"(remainder) : "0"(remainder));
        format.words[2] = minutes;
        format.words[3] = remainder;
        __asm__ volatile ("lw $2,%3\n\tla %0,tallyTotalFormat\n\tsw $2,%2\n\tlw %1,%4"
                          : "=&r"(totalFormat), "=r"(wins), "=m"(format.words[4])
                          : "m"(player->matches), "m"(player->wins),
                            "m"(format.words[2]), "m"(format.words[3])
                          : "$2");
        formatTally(destination, totalFormat, heading, wins);
        __asm__ volatile ("la %0,%2\n\tlw %1,mData"
                          : "=&r"(display), "=r"(windowData)
                          : "m"(format.text[0]), "m"(mData));
        left = -1;
        __asm__ ("" : "=r"(left), "=r"(windowData) : "0"(left), "1"(windowData));
        TextAddString(*(int32_t *)(windowData + windowOffset + 0x800c), display, left, 0);
        player++;
    } while (index < 2);
}
