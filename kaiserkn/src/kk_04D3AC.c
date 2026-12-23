/* ROM 0x04D3AC: unused end of the fall 0x04D37C: D0 = 0, a quarter of the speed D1, 0xF50 in $1c(a6), next step 0x04D366. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_04D3AC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                       /* 0x04D3AC moveq #$0, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);                        /* 0x04D3AE asr.l #$2, d1 */
    wr16(m, r->a[6] + 0x1Cu, 0x0F50u);                                  /* 0x04D3B0 move.w #$f50, $1c(a6) */
    wr32(m, r->a[6] + 4u, 0x0004D366u);                                 /* 0x04D3B6 move.l #$4d366, $4(a6) */
    return leave(r, 0x0004D366u);                                       /* 0x04D3BE bra.b $4d366 */
}
