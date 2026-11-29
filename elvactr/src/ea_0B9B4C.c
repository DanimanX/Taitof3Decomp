/* ROM 0x0B9B4C: walk 16-byte records at A0.  Take the base word at A5+0x1BC6,
 * add 0xA8, and advance past every record whose first word is non-negative and
 * whose +4 word is below that value, marking A5-0x862 as 0xFFFF for each one.
 * Stop at the first record that fails either test (or a negative first word).
 *
 *   0B9B4C  move.w $1bc6(a5), d0
 *   0B9B50  addi.w #$a8, d0
 *   0B9B54  tst.w  (a0)
 *   0B9B56  blt.b  $b9b6a
 *   0B9B58  cmp.w  $4(a0), d0
 *   0B9B5C  bgt.b  $b9b6a
 *   0B9B5E  lea.l  $10(a0), a0
 *   0B9B62  move.w #$ffff, -$862(a5)
 *   0B9B68  bra.b  $b9b54
 *   0B9B6A  rts
 */
#include "ea_auto.h"

int Ea_0B9B4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0xA8u); /* 0x0B9B4C..0B9B50 */

    for (;;) {
        int16_t tag = (int16_t)rd16(m, a0);            /* 0x0B9B54 tst.w (a0) */
        if (tag < 0) break;                            /* 0x0B9B56 blt */
        if ((int16_t)d0 > (int16_t)rd16(m, a0 + 4u))   /* 0x0B9B58 cmp.w $4(a0),d0 */
            break;                                     /* 0x0B9B5C bgt */
        a0 += 0x10u;                                   /* 0x0B9B5E lea.l $10(a0),a0 */
        wr16(m, a5 - 0x862u, 0xFFFFu);                 /* 0x0B9B62 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0B9B6A rts */
    return 0;
}
