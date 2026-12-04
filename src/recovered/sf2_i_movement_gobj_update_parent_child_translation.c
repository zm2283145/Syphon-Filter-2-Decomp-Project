#include "sf/recovered.h"

/* iMovementGobjUpdateParentChildTranslation: SYPHON.MAP name (ported from the SF3 main-a match; SF2 retail 0x8006739C, 532 bytes).
 * Updates an attached gobj's frame node and turns the change of its world position into a parent-child translation
 * delta (movement +356, 12-bit fixed point) and a velocity correction (+112 += delta - (position +96 + velocity +112));
 * a frozen gobj only refreshes the node and stores a zero delta (the 0x8010A7BC zero constant shared with
 * MovementGobjAttachToParent). Statement order keeps retail's double stores (y negated after the z load, shifts after
 * all three differences).
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfPcVec; void iMovementGobjUpdateParentChildTranslation(uint8_t *gobj)
{
    extern const SfPcVec sf_rodata_zero_vec_8010a7bc;
    extern uint8_t imovementGobjIsFrozen_p(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void EGSFrameUpdateNode_p(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfPcVec c;
    SfPcVec d;
    SfPcVec prev;
    SfPcVec cur;
    uint8_t *frame;

    if (imovementGobjIsFrozen_p(gobj, mi)) {
        uint8_t *f = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        prev = sf_rodata_zero_vec_8010a7bc;
        EGSFrameUpdateNode_p(f);
        *(SfPcVec *)(mi + 356) = prev;
        return;
    }
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    prev = *(SfPcVec *)mi;
    EGSFrameUpdateNode_p(frame);
    cur.vx = *(int32_t *)(frame + 20);
    cur.vy = *(int32_t *)(frame + 24);
    cur.vz = *(int32_t *)(frame + 28);
    cur.vy = -cur.vy;
    d.vx = cur.vx - prev.vx;
    d.vy = cur.vy - prev.vy;
    d.vz = cur.vz - prev.vz;
    d.vx = d.vx << 12;
    d.vy = d.vy << 12;
    d.vz = d.vz << 12;
    *(SfPcVec *)(mi + 356) = d;
    c.vx = *(int32_t *)(*(uint8_t **)(gobj + 12) + 96) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 112);
    c.vy = *(int32_t *)(*(uint8_t **)(gobj + 12) + 100) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 116);
    c.vz = *(int32_t *)(*(uint8_t **)(gobj + 12) + 104) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 120);
    prev.vx = d.vx - c.vx;
    prev.vy = d.vy - c.vy;
    prev.vz = d.vz - c.vz;
    *(int32_t *)(mi + 112) += prev.vx;
    *(int32_t *)(mi + 116) += prev.vy;
    *(int32_t *)(mi + 120) += prev.vz;
}
