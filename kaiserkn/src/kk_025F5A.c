/* ROM 0x025F5A: load the 32-bit address at (SP), mask it to 24 bits in D0 and A0, and jump to A0 without popping SP. */
#include "kk_auto.h"

int Kk_025F5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[7]) & 0x00FFFFFFu;                  /* 0x025F5A..0x025F5C move.l (a7),d0 ; andi.l #$ffffff,d0 */
    r->d[0] = d0;
    r->a[0] = d0;                                                  /* 0x025F62 movea.l d0,a0 */
    r->pc = d0;                                                    /* 0x025F64 jmp (a0) (stack untouched) */
    return 0;
}
