/* ROM 0x03949E: Dispatch through signed word offsets indexed by the negated AI action in D1.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03949E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)-(uint16_t)r->d[1]);         /* 0x03949E neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x0394A0 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0394AAu + (uint32_t)(int16_t)r->d[1])); /* 0x0394A2 move.w $394aa(pc, d1.w), d1 */
    return leave(r, 0x0394AAu + (uint32_t)(int16_t)r->d[1]);           /* 0x0394A6 jmp $394aa(pc, d1.w) */
}
