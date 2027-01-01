/* ROM 0x093F7A: init sprite object at A4 from D0-D5/D7 and script 0x000944C0 via Pb_08A414, set $28(A4) from sign of $8(A4), and set (A6) = 0x00093FBE. */
#include "pb_auto.h"

int Pb_093F7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x093F7A move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x093F7E move.w d1, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x093F82 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x093F86 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, r->d[2]);                   /* 0x093F8A move.l d2, $10(a4) */
    wr32(m, a4 + 0x14u, r->d[3]);                   /* 0x093F8E move.l d3, $14(a4) */
    wr16(m, a4 + 0x20u, (uint16_t)r->d[4]);         /* 0x093F92 move.w d4, $20(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[5]);         /* 0x093F96 move.w d5, $22(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)r->d[7]);         /* 0x093F9A move.w d7, $2a(a4) */

    push_long(m, r, a4);                            /* 0x093F9E move.l a4, -(a7) */
    push_long(m, r, 0x000944C0u);                   /* 0x093FA0 move.l #$944c0, -(a7) */
    push_long(m, r, 0x00093FACu);                   /* 0x093FA6 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x093FAC addq.w #$8, a7 */

    wr8(m, a4 + 0x28u, ((int16_t)rd16(m, a4 + 0x08u) < 0) ? 0xFFu : 0x00u); /* 0x093FAE..0x093FB2 tst.w $8(a4) ; smi.b $28(a4) */
    wr32(m, r->a[6], 0x00093FBEu);                  /* 0x093FB6 move.l #$93fbe, (a6) */
    r->a[7] += 4u;                                  /* 0x093FBC rts */
    return 0;
}
