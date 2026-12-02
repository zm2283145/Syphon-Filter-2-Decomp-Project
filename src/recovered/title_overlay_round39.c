#include "sf/recovered.h"

void iSetupTextPointers(int count, char **dest, char *text)
{
    while (count-- > 0) {
        *dest = text;
        switch (*text) {
        case 0:
            count = 0;
            break;
        case '*':
            *text = 0;
            text += 3;
            break;
        default:
            while (text[2] != '*')
                text++;
            *text = 0;
            text += 5;
            break;
        }
        dest++;
    }
}
