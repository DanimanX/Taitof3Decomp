/* ROM 0x000F4C: initialize registers from 0x0014B2, reset scheduler task state at A5-0x29B8..A5-0x29BC, spawn task 0 (0x08030C) via TRAP #1 (Pb_001006), and branch to 0x00149C. */
#include "pb_auto.h"

int Pb_000F4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5;
    int i, rc;

    r->sr |= 0x0700u;                               /* 0x000F4C ori.w #$700, sr */

    for (i = 0; i < 8; i++) {                       /* 0x000F50 movem.l $14b2.l, d0-d7/a0-a7 */
        r->d[i] = rd32(m, 0x000014B2u + (uint32_t)(i * 4));
    }
    for (i = 0; i < 8; i++) {
        r->a[i] = rd32(m, 0x000014B2u + 32u + (uint32_t)(i * 4));
    }

    r->a[7] -= 60u;                                 /* 0x000F58 movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    a5 = r->a[5];
    wr32(m, a5 - 0x29B8u, 0u);                      /* 0x000F5C clr.l -$29b8(a5) */
    wr8(m, a5 - 0x29BCu, 0xFFu);                    /* 0x000F60 move.b #$ff, -$29bc(a5) */
    wr8(m, a5 - 0x29BBu, 0xFFu);                    /* 0x000F66 move.b #$ff, -$29bb(a5) */

    push_long(m, r, 0u);                            /* 0x000F6C move.l #$0, -(a7) */
    push_long(m, r, 0u);                            /* 0x000F72 move.l #$0, -(a7) */
    r->sr = (r->sr & ~0x000Fu) | 0x0004u;           /* move.l #$0 sets Z=1, clears N/V/C */
    push_long(m, r, 0x0008030Cu);                   /* 0x000F78 pea.l $8030c.l */

    push_word(m, r, 0x0084u);                       /* 0x000F7E trap #$1 (vec 33 -> 0x001006) */
    push_long(m, r, 0x00000F80u);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;

    r->a[7] += 12u;                                 /* 0x000F80 lea.l $c(a7), a7 */
    /* 0x000F84 bra.w $149c: capture stops at 0x00149C (F3_EXIT=00149C F3_INJECT_ABORT=1). */
    return 0;
}
