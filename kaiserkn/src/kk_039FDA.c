/* ROM 0x039FDA: AI handlers 0x039FDA-0x039FE5 (reached by call 0x039FDA), ending in 0x039FE6 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_039FDA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x039FE0u);                                        /* 0x039FDA jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FE6u);           /* 0x039FE0 beq.w $39fe6 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | ((r->d[0] & 0x8000u) != 0u ? 8u : 0u)); /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x039FE4 rts */
}
