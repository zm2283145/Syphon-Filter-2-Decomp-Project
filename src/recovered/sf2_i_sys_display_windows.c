#include "sf/recovered.h"

/* iSysDisplayWindows: SYPHON.MAP name by position (between __relocDispatch and iSysCloseWindows; SF2 1156 bytes, SF3
 * keeps only the demo window). In demo mode opens the "DEMO" text window once (mDemoWin), then every 8th system tick
 * blinks the string: off (empty text), or back on with a random colour. The sf_sys_* names are guesses. */
void iSysDisplayWindows(void)
{
    extern uint8_t sf_sys_demo_flag_8011F684;
    extern char sf_sys_demo_text_8011EEB0[8];
    extern char sf_sys_empty_text_8011EEB8[8];
    extern int32_t sf_sys_demo_string_8011F52C;
    extern uint8_t sf_sys_demo_blink_8011F530;
    extern uint8_t sf_sys_demo_sprites_80127958[];
    extern int32_t TextAddString(int32_t window, const char *text, int32_t mode, uint8_t *sprites);
    extern int32_t TextReplaceString(int32_t string, const char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int rand(void);
    char *text;

    if (!sf_sys_demo_flag_8011F684)
        return;
    text = sf_sys_demo_text_8011EEB0;
    if (mDemoWin == -1) {
        mDemoWin = TextAddWindow(-20, -90, 50, 45);
        TextSpriteInitialize(sf_sys_demo_sprites_80127958, 5);
        sf_sys_demo_string_8011F52C = TextAddString(mDemoWin, text, -1, sf_sys_demo_sprites_80127958);
        TextSetStringIntensity(sf_sys_demo_string_8011F52C, 255, 96, 160);
    } else {
        int32_t r;
        int32_t g;

        if (gSystemTick[0] & 7)
            return;
        if (sf_sys_demo_blink_8011F530) {
            sf_sys_demo_blink_8011F530 = 0;
            sf_sys_demo_string_8011F52C = TextReplaceString(sf_sys_demo_string_8011F52C, sf_sys_empty_text_8011EEB8);
            return;
        }
        sf_sys_demo_string_8011F52C = TextReplaceString(sf_sys_demo_string_8011F52C, text);
        r = (uint8_t)(rand() % 255);
        g = (uint8_t)(rand() % 255);
        TextSetStringIntensity(sf_sys_demo_string_8011F52C, r, g, (uint8_t)(rand() % 255));
    }
    sf_sys_demo_blink_8011F530 = 1;
}