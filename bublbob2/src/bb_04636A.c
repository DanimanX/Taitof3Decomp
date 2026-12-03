/* ROM 0x04636A: secret-code action 2: if title/demo flags permit, queue
 * command 4 via Bb_0F42E6; always sets A5-0x3272 = 1. */
#include "bb_auto.h"

int Bb_04636A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) == 0u &&          /* 0x04636A tst.b -$7e62(a5) */
        rd8(m, a5 + 0x021Cu) != 0u &&          /* 0x046370 tst.b $21c(a5) */
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x046376 cmpi.b #2,-$326b(a5) */
        /* 0x04637E-0x04638A: push #4, cmpi.w #$8b,(a7), pop, bne $4639e (always taken) */
        goto done;
    }
    wr16(m, a5 - 0x32B4u, 4u);                 /* 0x04638C */
    push_word(m, r, 4u);                       /* 0x046392 */
    push_long(m, r, 0x0004639Cu);              /* 0x046396 jsr 0x0F42E6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x04639C addq.l #2,a7 */
done:
    wr16(m, a5 - 0x3272u, 1u);                 /* 0x04639E move.w #1,-$3272(a5) */
    r->a[7] += 4u;                             /* 0x0463A4 rts */
    return 0;
}
