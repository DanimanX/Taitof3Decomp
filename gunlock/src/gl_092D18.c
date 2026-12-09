/* ROM 0x092D18: scan the 32 eight-byte sub-entries of the A4 block (first at
 * A4+0x80, field checked is +4); if the block's own +0x10 long is non-zero the
 * "active" word at A4+0x34 is cleared, otherwise A4+0x34 gets 1 when no entry
 * had a non-zero +4 word and 0 when at least one did.
 *
 *   092D18  tst.l $10(a4) ; beq.b $92d24
 *   092D1E  clr.w $34(a4) ; rts
 *   092D24  lea.l $80(a4),a3 ; move.w #$1f,d0 ; moveq #$0,d1
 *   092D2E  tst.w $4(a3) ; beq.b $92d36 ; addq.w #1,d1
 *   092D36  addq.w #8,a3 ; dbra d0,$92d2e        (32 passes, d0 ends at -1)
 *   092D3C  tst.w d1 ; seq.b d0 ; andi.w #$1,d0 ; move.w d0,$34(a4) ; rts
 *
 * seq.b only replaces the low byte and andi.w only the low word, so the high
 * word of D0 survives: dbra leaves D0 = $FFFFFFFF here, hence the captured
 * post D0 = $FFFF0000 / $FFFF0001 (not 0/1). */
#include "gl_auto.h"

int Gl_092D18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    /* 0x092D18 tst.l $10(a4) / 0x092D1C beq.b $92d24 */
    if (rd32(m, a4 + 0x0010u) != 0u) {
        wr16(m, a4 + 0x0034u, 0u);                 /* 0x092D1E clr.w $34(a4) */
        r->a[7] = r->a[7] + 4u;                    /* 0x092D22 rts */
        return 0;
    }

    a3 = a4 + 0x0080u;                             /* 0x092D24 lea.l $80(a4),a3 */
    d0 = 0x0000001Fu;                              /* 0x092D28 move.w #$1f,d0 */
    d1 = 0u;                                       /* 0x092D2C moveq #$0,d1 */

    for (;;) {                                     /* 0x092D2E .. 0x092D38 */
        if (rd16(m, a3 + 0x0004u) != 0)            /* 0x092D2E tst.w $4(a3) */
            d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu); /* 0x092D34 addq.w #1,d1 */
        a3 += 8u;                                  /* 0x092D36 addq.w #8,a3 */
        d0 -= 1u;                                  /* 0x092D38 dbra d0 (full 32-bit count) */
        if (d0 == 0xFFFFFFFFu) break;
    }

    /* 0x092D3C tst.w d1 ; 0x092D3E seq.b d0 : only the low byte changes */
    d0 = (d0 & 0xFFFFFF00u) | ((uint32_t)((d1 & 0xFFFFu) == 0u ? 1u : 0u));
    /* 0x092D40 andi.w #$1,d0 : only the low word changes, high word kept */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000001u);
    wr16(m, a4 + 0x0034u, d0 & 0xFFFFu);           /* 0x092D44 move.w d0,$34(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[3] = a3;                                  /* A4+0x180 after 32 passes */
    r->a[7] = r->a[7] + 4u;                        /* 0x092D48 rts */
    return 0;
}
