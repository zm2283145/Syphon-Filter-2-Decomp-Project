#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
void a_prim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask __asm__("$6") = 0x00ffffffu;
    register uint32_t high_mask __asm__("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head __asm__("$5");
    register uint32_t second __asm__("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
    __asm__ volatile ("" ::: "memory");
}

void AddPrim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask __asm__("$6") = 0x00ffffffu;
    register uint32_t high_mask __asm__("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head __asm__("$5");
    register uint32_t second __asm__("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
}
