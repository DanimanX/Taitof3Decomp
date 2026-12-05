/* ROM 0x044400: continuation shared with the object-slot tail at 0x044404:
 * AND.L D6 with the long at A5, and when the result is zero (the low byte of
 * A5's long word cleared) play the sound 0x04/0x24 (A0+0x7A picks it) and
 * then run the common tail: 0x0431AE on A6 (which sets bit 7 of A6+2), and
 * when that bit is set decrease the word A5+0x35A and clear bit 7 of (A6).
 *
 * The one captured call has the long at A5 zero, so it takes the sound route;
 * the `bne` shortcut straight to the tail is not reached by any capture yet
 * (0x044402, not counted). */
#include "bb_auto.h"

int Bb_044400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], v;

    v = rd32(m, a5) & r->d[6];                  /* 0x044400 and.l d6,(a5) */
    wr32(m, a5, v);
    if (v != 0u)                                /* 0x044402 bne.b $4441c (no capture reaches it yet, not counted) */
        goto tail;

    if (rd16(m, r->a[0] + 0x7Au) == 0u)         /* 0x044404 tst.w $7a(a0) */
        push_word(m, r, 0x0004u);               /* 0x04440A move.w #$4,-(a7) */
    else
        push_word(m, r, 0x0024u);               /* 0x044410 move.w #$24,-(a7) */
    push_long(m, r, 0x04441Au);                 /* 0x044414 jsr $f42e6.l */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                              /* 0x04441A addq.l #$2,a7 */

tail:
    /* 0x04441C bra.w $4444c */
    push_long(m, r, r->a[6]);                   /* 0x04444C pea.l (a6) */
    push_long(m, r, 0x044452u);                 /* 0x04444E bsr.w $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x044452 adda.w #$4,a7 */

    a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {              /* 0x044456 btst.b #7,$2(a6) */
        wr16(m, a5 + 0x035Au, (uint16_t)(rd16(m, a5 + 0x035Au) - 1u)); /* 0x04445E */
        wr8(m, a6, rd8(m, a6) & 0x7Fu);         /* 0x044462 bclr.b #$7,(a6) */
    }
    r->a[7] += 4u;                              /* 0x044466 rts */
    return 0;
}
