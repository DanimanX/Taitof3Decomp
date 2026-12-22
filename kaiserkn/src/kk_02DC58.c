/* ROM 0x02DC58: Dispatch the negative reaction code in D1.w through the signed word offset table. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02DC58(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)-(uint16_t)r->d[1]);         /* 0x02DC58 neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x02DC5A add.w d1, d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x02DC64u + (uint32_t)(int16_t)r->d[1])); /* 0x02DC5C move.w $2dc64(pc, d1.w), d1 */
    return leave(r, 0x02DC64u + (uint32_t)(int16_t)r->d[1]);           /* 0x02DC60 jmp $2dc64(pc, d1.w) */
}
