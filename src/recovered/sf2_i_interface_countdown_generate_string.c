#include "sf/recovered.h"

/* iInterfaceCountdownGenerateString: SYPHON.MAP name. Formats the countdown (+3144, in 1/20 s ticks) as
 * minutes / seconds / hundredths into buf with gStringTable[13]; the hundredths digit is jittered by rand() % 5. */
void iInterfaceCountdownGenerateString(uint8_t *iface, char *buf)
{
    extern char *gStringTable[];
    extern int rand(void);
    extern int sprintf(char *, const char *, ...);
    int min, sec, hund;

    if (*(int32_t *)(iface + 3144) > 0) {
        min = *(int32_t *)(iface + 3144) / 1200;
        hund = *(int32_t *)(iface + 3144) - min * 1200;
        sec = hund / 20;
        hund = (hund - sec * 20) * 5 + rand() % 5;
    } else {
        min = 0;
        sec = 0;
        hund = 0;
    }
    sprintf(buf, gStringTable[13], min, sec, hund);
}




