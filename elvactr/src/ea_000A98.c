/* ROM 0x000A98: pay out one queued service credit. A5-0x7F52 is the credit
 * counter and A5-0x7F51 the in-progress latch: 0 credits leaves at once; a set
 * latch only clears itself (0xAD0); otherwise the latch is set, one credit is
 * consumed, and - unless the panel is in service mode (A5-0x7F33) - the
 * "already playing" shadow byte at A5-0x7EB0 is handed to 0x2F3A as cue 2 and
 * the byte it returns is stored back there.
 *
 * Only caller: 0x000906 in 0x0008EC (player coin/service panel tick), after
 * the panel-enable bit (A5-0x7F4C bit 0) and credit-count checks. Live play
 * leaves A5-0x7F52 at 0, so the routine exits at 0x0A98 and the body below is
 * unreachable with live inputs; the capture arms the counter. */
#include "ea_auto.h"

int Ea_000A98(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7F52u) == 0u) {                    /* 0x000A98 tst.b ; beq.b $ad4 */
        r->a[7] += 4u;                                   /* 0x000AD4 rts */
        return 0;
    }

    if (rd8(m, a5 - 0x7F51u) != 0u) {                    /* 0x000A9E tst.b ; bne.b $ad0 */
        wr8(m, a5 - 0x7F51u,                            /* 0x000AD0 subq.b #$1 */
            (uint8_t)(rd8(m, a5 - 0x7F51u) - 1u));
        r->a[7] += 4u;                                   /* 0x000AD4 rts */
        return 0;
    }

    wr8(m, a5 - 0x7F51u, 1u);                            /* 0x000AA4 move.b #$1,-$7f51(a5) */
    wr8(m, a5 - 0x7F52u,                                 /* 0x000AAA subq.b #$1,-$7f52(a5) */
        (uint8_t)(rd8(m, a5 - 0x7F52u) - 1u));

    if (rd8(m, a5 - 0x7F33u) != 0u) {                    /* 0x000AAE tst.b ; bne.b $ace */
        r->a[7] += 4u;                                   /* 0x000ACE rts */
        return 0;
    }

    /* 0x000AB4 move.b -$7eb0(a5),d0: a byte op rewrites only D0's low byte. */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x7EB0u);
    wr8(m, a5 - 0x7EB0u, 0u);                            /* 0x000AB8 sf.b (set false = 0) */

    push_word(m, r, 0x0002u);                            /* 0x000ABC move.w #$2,-(a7) */
    push_long(m, r, 0x000AC6u);                          /* 0x000AC0 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                       /* 0x000AC6 lea.l $2(a7),a7 */

    wr8(m, a5 - 0x7EB0u, (uint8_t)r->d[0]);              /* 0x000ACA move.b d0,-$7eb0(a5) */
    r->a[7] += 4u;                                       /* 0x000ACE rts */
    return 0;
}
