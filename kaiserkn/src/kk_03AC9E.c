/* ROM 0x03AC9E: AI handlers 0x03AC9E-0x03ACAF (reached by bhi 0x03AC7A), ending in 0x02A9E0 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03AC9E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03ACA2u);                                        /* 0x03AC9E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 6u));             /* 0x03ACA2 andi.w #$6, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03AC96u + (uint32_t)(int16_t)r->d[0])); /* 0x03ACA6 move.w $3ac96(pc, d0.w), d0 */
    return leave(r, 0x02A9E0u);                                        /* 0x03ACAA jmp $2a9e0.l */
}
