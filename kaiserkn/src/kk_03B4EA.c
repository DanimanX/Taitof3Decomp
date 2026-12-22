/* ROM 0x03B4EA: AI handlers 0x03B4EA-0x03B4F7 (reached by bra 0x03B4DE), ending in 0x02A96A */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B4EA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 6u));             /* 0x03B4EA andi.w #$6, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03B4E2u + (uint32_t)(int16_t)r->d[0])); /* 0x03B4EE move.w $3b4e2(pc, d0.w), d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03B4F2 jmp $2a96a.l */
}
