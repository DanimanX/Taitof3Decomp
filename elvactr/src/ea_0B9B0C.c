/* ROM 0x0B9B0C: walk the 16-byte records at A0 (+0 = key, +4 = limit) while
 * the D0 threshold (A5+0x1BC6 + 0x38) reaches them; every record consumed
 * arms the "pending" word at A5-0x862 with 0xFFFF.
 *
 *   0B9B0C  d0 = w[A5+0x1BC6] + 0x38
 *   0B9B14  tst.w (a0) ; blt rts            ; negative key ends the walk
 *   0B9B18  cmp.w $4(a0),d0 ; blt rts        ; d0 below the limit ends it
 *   0B9B1E  a0 += 0x10 ; w[A5-0x862] = 0xFFFF ; bra 0B9B14
 *   0B9B2A  rts */
#include "ea_auto.h"

int Ea_0B9B0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0038u);   /* 0x0B9B0C..0x0B9B10 */
    r->d[0] = set_word(r->d[0], d0);

    for (;;) {
        if ((int16_t)rd16(m, r->a[0]) < 0)               /* 0x0B9B14 tst.w/blt */
            break;
        if ((int16_t)d0 < (int16_t)rd16(m, r->a[0] + 0x04u)) /* 0x0B9B18 cmp.w/blt */
            break;
        r->a[0] += 0x10u;                                /* 0x0B9B1E lea $10(a0),a0 */
        wr16(m, a5 - 0x0862u, 0xFFFFu);                  /* 0x0B9B22 */
    }

    r->a[7] += 4u;                                       /* 0x0B9B2A rts */
    return 0;
}
