/* ROM 0x01BCD0: epilogue of the routine at 0x01BC70 (the bpl at 0x01BC8A
 * lands here): store 0 in the caller's 16-bit result slot at 0x14(SP), pop the
 * saved D0-D2/A0 and return. */
#include "bb_auto.h"

int Bb_01BCD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, sp + 0x14u, 0u);                /* 0x01BCD0 move.w #$0,$14(a7) */
    r->d[0] = rd32(m, sp);                  /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 0x14u;                   /* 0x01BCDA rts */
    return 0;
}
