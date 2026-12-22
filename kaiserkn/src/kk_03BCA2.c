/* ROM 0x03BCA2: Dispatch through signed word offsets indexed by the negated AI action in D1.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03BCA2(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)-(uint16_t)r->d[1]);         /* 0x03BCA2 neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03BCA4 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x03BCAEu + (uint32_t)(int16_t)r->d[1])); /* 0x03BCA6 move.w $3bcae(pc, d1.w), d1 */
    return leave(r, 0x03BCAEu + (uint32_t)(int16_t)r->d[1]);           /* 0x03BCAA jmp $3bcae(pc, d1.w) */
}
