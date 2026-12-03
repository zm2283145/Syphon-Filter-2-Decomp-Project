#include "sf/recovered.h"

/* PlayerRequestRadio: SYPHON.MAP name (port of SF3's match). Queues radio XA 'xa'; mode 1 / 0 make player 1 play the radio
 * action (98 / 92) and switch the weapon off through WeaponTaser (callee named by position in the MAP; SF3 port), any
 * other mode shows the contact message. */
void PlayerRequestRadio(int xa, int mode, int arg)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern void SysSoundQueueXA(int xa, int arg);
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void WeaponTaser(uint8_t *gobj, int on);
    extern void StringContactMeiXingMsg(void);
    uint8_t *gobj = gPlayerInfo_p[0];

    SysSoundQueueXA(xa, arg);
    if (mode == 1) {
        CASRequestAction_l(*(int16_t *)(gobj + 2), 98);
        WeaponTaser(gobj, 0);
    } else if (mode == 0) {
        CASRequestAction_l(*(int16_t *)(gobj + 2), 92);
        WeaponTaser(gobj, 0);
    } else {
        StringContactMeiXingMsg();
    }
}