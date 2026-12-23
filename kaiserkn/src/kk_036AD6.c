/* ROM 0x036AD6: unused head of 0x036AF6: nothing to do (D0 = 0) against the opponent state 0xA of $56(a3), or when byte 1 of one of the records $2c(a2) / $30(a2) is negative. The return address goes to A4. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036AD6(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = rd32(m, r->a[7]);                                         /* 0x036AD6 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if (rd16(m, r->a[3] + 0x56u) == 0x000Au) goto L_036B3C;             /* 0x036ADA cmpi.w #$a, $56(a3) ; 0x036AE0 beq.b $36b3c */
    if ((rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) & 0x80u) != 0u) goto L_036B3C;/* 0x036AE2 tst.b ([$2c, a2], $1) ; 0x036AEA bmi.b $36b3c */
    if ((rd8(m, rd32(m, r->a[2] + 0x30u) + 1u) & 0x80u) != 0u) goto L_036B3C;/* 0x036AEC tst.b ([$30, a2], $1) ; 0x036AF4 bmi.b $36b3c */
    return leave(r, 0x036AF6u);
L_036B3C:
    r->d[0] = 0u;                                                       /* 0x036B3C moveq #$0, d0 */
    return leave(r, r->a[4]);                                           /* 0x036B3E jmp (a4) */
}
