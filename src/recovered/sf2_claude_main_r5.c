#include "sf/recovered.h"

/* Claude MAIN matcher round 5: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ReadController: decodes one controller receive packet into the pad state: status, type, active-high buttons and stick bytes; arms the DualShock actuators (per-port-group flag and send buffer, index = port >= 4) when the pad reports state 6; derives the digital direction vector from the d-pad bits (cancelling opposing presses); for analog pad types fills both stick vectors (offset by 127, clamped to 127, Y negated) and promotes a stick deflection beyond 96 to a d-pad bit when no d-pad direction is held. Ported from the SF1 decomp (sub_800D7AEC, counterpart_matches.c) with SF2's per-port actuator tables and clamp form */
void ReadController(void *device, uint8_t *packet, int32_t port)
{
    typedef struct SfPadAxis {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPadAxis;
    typedef struct SfPadState {
        uint8_t status;
        uint8_t type;
        uint8_t analog;
        uint8_t pad_3;
        uint16_t buttons;
        uint8_t right_x;
        uint8_t right_y;
        uint8_t left_x;
        uint8_t left_y;
        uint8_t pad_a[2];
        SfPadAxis axis[3];
    } SfPadState;
    extern int32_t PadGetState(int32_t port);
    extern int32_t PadInfoMode(int32_t port, int32_t term, int32_t offs);
    extern int32_t PadSetActAlign(int32_t port, uint8_t *table);
    extern void PadSetAct(int32_t port, uint8_t *table, int32_t len);
    extern uint8_t D_8011EDB8[6];
    extern uint8_t gControllerSendBuf[2][2];
    extern uint8_t D_8011F50C[];
    int32_t state;
    int32_t idx;
    int32_t v;
    int32_t i;
    int32_t x;
    int32_t z;
    int32_t az;
    int32_t lx, ly, rx, ry, cx, cy, dx, dy;
#ifdef SF_PS1_MATCHING
    auto inline int32_t sf_pad_button_test(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        return (((uint32_t *)bits)[word] & mask) != 0;
    }
    auto inline void sf_pad_button_set(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] |= mask;
    }
    auto inline void sf_pad_button_clear(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] &= ~mask;
    }
#else
#define sf_pad_button_test(bits, bit) (((pad->buttons) >> (bit)) & 1)
#define sf_pad_button_set(bits, bit) ((void)(bits), pad->buttons |= (uint16_t)(1 << (bit)))
#define sf_pad_button_clear(bits, bit) ((void)(bits), pad->buttons &= (uint16_t)~(1 << (bit)))
#endif

#define pad ((SfPadState *)device)
#define SF_PAD_BITS ((uint8_t *)&pad->buttons)
    if (packet[0] == 0xFF) {
        pad->status = 0xFF;
        pad->type = 0;
        pad->buttons = 0;
        return;
    }
    pad->status = packet[0];
    pad->type = packet[1] >> 4;
    pad->analog = 0;
    pad->buttons = ~((packet[2] << 8) | packet[3]);
    pad->right_x = packet[4];
    pad->right_y = packet[5];
    pad->left_x = packet[6];
    pad->left_y = packet[7];
    state = PadGetState(port);
    idx = port >= 4;
    if (PadInfoMode(port, 2, 0) != 0 && D_8011F50C[idx] != 0 && state == 6) {
        if (PadSetActAlign(port, D_8011EDB8) != 0) {
            PadSetAct(port, gControllerSendBuf[idx], 2);
        }
    }
    pad->axis[0].x = 0;
    pad->axis[0].y = 0;
    pad->axis[0].z = 0;
    if (sf_pad_button_test(SF_PAD_BITS, 12)) {
        pad->axis[0].z = 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 14)) {
        pad->axis[0].z -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13)) {
        pad->axis[0].x += 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 15)) {
        pad->axis[0].x -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) && sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13) && sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) || sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    } else if (sf_pad_button_test(SF_PAD_BITS, 13) || sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (pad->type == 2 || pad->type == 5 || pad->type == 7) {
        pad->analog = 1;
        lx = pad->left_x - 127;
        if (lx < 127) {
            cx = lx;
        } else {
            cx = 127;
        }
        pad->axis[1].x = cx;
        pad->axis[1].y = 0;
        ly = pad->left_y - 127;
        if (ly < 127) {
            cy = ly;
        } else {
            cy = 127;
        }
        pad->axis[1].z = -cy;
        rx = pad->right_x - 127;
        if (rx < 127) {
            dx = rx;
        } else {
            dx = 127;
        }
        pad->axis[2].x = dx;
        pad->axis[2].y = 0;
        ry = pad->right_y - 127;
        if (ry < 127) {
            dy = ry;
        } else {
            dy = 127;
        }
        pad->axis[2].z = -dy;
        if (pad->axis[0].x == 0 && pad->axis[0].y == 0 && pad->axis[0].z == 0) {
            for (i = 1; i < 2; i++) {
                z = pad->axis[i].z;
                az = z >= 0 ? z : -z;
                if (az > 96 || (pad->axis[i].x >= 0 ? pad->axis[i].x : -pad->axis[i].x) > 96) {
                    x = pad->axis[i].x;
                    if ((x >= 0 ? x : -x) < az) {
                        if (z > 96) {
                            sf_pad_button_set(SF_PAD_BITS, 12);
                        } else if (z < -96) {
                            sf_pad_button_set(SF_PAD_BITS, 14);
                        }
                    } else if (x > 96) {
                        sf_pad_button_set(SF_PAD_BITS, 13);
                    } else if (x < -96) {
                        sf_pad_button_set(SF_PAD_BITS, 15);
                    }
                    break;
                }
            }
        }
    }
#undef SF_PAD_BITS
#undef pad
#ifndef SF_PS1_MATCHING
#undef sf_pad_button_test
#undef sf_pad_button_set
#undef sf_pad_button_clear
#endif
}
