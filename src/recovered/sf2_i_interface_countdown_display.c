#include "sf/recovered.h"

/* iInterfaceCountdownDisplay: SYPHON.MAP name. Regenerates the countdown text and creates or replaces its string; under
 * 1200 ticks it is drawn at full alert intensity (192,80,96), otherwise in the interface colour (the IR colour in
 * mode 1). sf_interface_ir_color_8011f12c is an AUTHORED name (3 colour bytes, no MAP symbol at that address). */
void iInterfaceCountdownDisplay(uint8_t *iface)
{
    extern void iInterfaceCountdownGenerateString(uint8_t *iface, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, uint8_t *owner, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, uint8_t r, uint8_t g, uint8_t b);
    extern uint8_t sf_interface_ir_color_8011f12c[3];
    char text[16];
    uint8_t *cd;

    iInterfaceCountdownGenerateString(iface, text);
    cd = iface + 2948;
    if (*(int32_t *)(iface + 3140) != -1) {
        *(int32_t *)(iface + 3140) = TextReplaceString(*(int32_t *)(iface + 3140), text);
    } else {
        *(int32_t *)(iface + 3140) = TextAddPersistentString(text, cd, 400, 400);
        TextSetStringJustification(*(int32_t *)(iface + 3140), 0);
    }
    if (*(uint32_t *)(cd + 196) >= 1200) {
        if (*(int32_t *)(cd + 212) != 2) {
            *(int32_t *)(cd + 212) = 2;
            if (*(int32_t *)(iface + 96) == 1)
                TextSetStringIntensity(*(int32_t *)(cd + 192), sf_interface_ir_color_8011f12c[0] + 20,
                                       sf_interface_ir_color_8011f12c[1] + 30, sf_interface_ir_color_8011f12c[2] + 40);
            else
                TextSetStringIntensity(*(int32_t *)(cd + 192), iface[3172], iface[3173], iface[3174]);
        }
    } else if (*(int32_t *)(cd + 212) != 0) {
        *(int32_t *)(cd + 212) = 0;
        TextSetStringIntensity(*(int32_t *)(cd + 192), 192, 80, 96);
    }
}