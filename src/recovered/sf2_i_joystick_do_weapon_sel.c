#include "sf/recovered.h"

#include "sf/recovered.h"

/* iJoystickDoWeaponSel: SYPHON.MAP name. Weapon-select input for a player: a new press of the previous/next buttons
 * (joystick map bits +40/+44) gives the scroll direction; the select flag is set while the joystick-map entry for
 * weapon slot 8 is held without button 11 on a connected pad. Feeds both to InterfaceWeaponSelect. */
int iJoystickDoWeaponSel(uint8_t *gobj)
{
    typedef struct { int map[9]; } JoyMap;
    extern JoyMap gJoyMap[];
    extern uint16_t sf_joystick_prev_weapon_buttons_8011f120[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t EGSDeviceControllerRead_l(uint8_t **out, uint32_t port) __asm__("EGSDeviceControllerRead");
    extern void InterfaceWeaponSelect_l(int iface, int select, int dir) __asm__("InterfaceWeaponSelect");
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        int32_t i_ = (idx); \
        int32_t w_; \
        uint32_t m_; \
        uint32_t t_ = (uint32_t)p_ & 3; \
        uint32_t *b_ = p_; \
        if (t_) { \
            i_ += t_ << 3; \
            b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        w_ = i_ >> 5; \
        m_ = 1 << (i_ & 0x1f); \
        (b_[w_] & m_); \
    })
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    uint8_t *ctrl;
    int p;
    int dir = 0;
    uint32_t i;
    uint8_t prev;
    uint8_t next;

    p = (gobj == gPlayerInfo[0]) ? 0 : (gobj == sf_gPlayer2Info) ? 1 : -1;
    EGSDeviceControllerRead_l(&ctrl, joy[0]);
    if (sf_joystick_prev_weapon_buttons_8011f120[p] != *(uint16_t *)(ctrl + 4)) {
        prev = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 40));
        next = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 44));
        if (prev) {
            if (!next) {
                dir = -1;
            }
        } else if (next) {
            dir = 1;
        }
        sf_joystick_prev_weapon_buttons_8011f120[p] = *(uint16_t *)(ctrl + 4);
    }
    for (i = 0; i < 9; i++) {
        if (((JoyMap *)((int)gJoyMap + p * 36))->map[i] == 8) {
            break;
        }
    }
    if (i >= 9 || !BIT_ARRAY_TEST(ctrl + 4, i) || BIT_ARRAY_TEST(ctrl + 4, 11) || ctrl[0] == 255) {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 216), 0, dir);
    } else {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 216), 1, dir);
    }
    return 1;
}




