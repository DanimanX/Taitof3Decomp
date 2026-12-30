/* ROM 0x099724: object state check; advance to 0x0997C8 if A5+0x30E2 != 0, or 0x09974C with timer 0x1D if bit 5 of A5-0x03EE is set. */
#include "pb_auto.h"

int Pb_099724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t tmp_d0;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099724..0x099728 tst.b $30e2(a5) ; bne.w $997c0 */
        wr32(m, r->a[6], 0x000997C8u);              /* 0x0997C0 move.l #$997c8, (a6) */
        r->a[7] += 4u;                              /* 0x0997C6 rts */
        return 0;
    }

    push_long(m, r, r->d[0]);                       /* 0x09972C movem.l d0, -(a7) */
    tmp_d0 = rd32(m, a5 - 0x03EEu);                 /* 0x099730 move.l -$3ee(a5), d0 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099738 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((tmp_d0 & 0x20u) == 0u) {                   /* 0x099734..0x09973C btst #$5, d0 ; beq.b $9971c */
        wr32(m, r->a[6], 0x00099724u);              /* 0x09971C move.l #$99724, (a6) */
        r->a[7] += 4u;                              /* 0x099722 rts */
        return 0;
    }

    wr16(m, r->a[4] + 0x28u, 0x001Du);              /* 0x09973E move.w #$1d, $28(a4) */
    wr32(m, r->a[6], 0x0009974Cu);                  /* 0x099744 move.l #$9974c, (a6) */
    r->a[7] += 4u;                                  /* 0x09974A rts */
    return 0;
}
