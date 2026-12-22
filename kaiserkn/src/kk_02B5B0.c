/* ROM 0x02B5B0: Dispatch the negative reaction code in D1.w through the signed word offset table. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02B5B0(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)-(uint16_t)r->d[1]);         /* 0x02B5B0 neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x02B5B2 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x02B5BCu + (uint32_t)(int16_t)r->d[1])); /* 0x02B5B4 move.w $2b5bc(pc, d1.w), d1 */
    return leave(r, 0x02B5BCu + (uint32_t)(int16_t)r->d[1]);           /* 0x02B5B8 jmp $2b5bc(pc, d1.w) */
}
