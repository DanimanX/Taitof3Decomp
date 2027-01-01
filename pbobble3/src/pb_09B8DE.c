/* ROM 0x09B8DE: draw boss assembly and overlay sprite 0x1D538, scroll X ($8(A4)) left by 2.0 until <= 0xA0, then set A5-0x3F6=4 and advance (A6) to $9B92E. */
#include "pb_auto.h"

int Pb_09B8DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t x;
    int rc;

    push_long(m, r, 0x0009B8E2u);                   /* 0x09B8DE bsr.w $9b982 */
    if ((rc = Pb_09B982(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0x0002u);                       /* 0x09B8E2 move.w #$2, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09B8E6 move.w #$1a2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B8EA move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B8EE move.w #$0, -(a7) */
    push_word(m, r, 0x00C8u);                       /* 0x09B8F2 move.w #$c8, -(a7) */
    push_word(m, r, 0x00C0u);                       /* 0x09B8F6 move.w #$c0, -(a7) */
    push_long(m, r, 0x0001D538u);                   /* 0x09B8FA move.l #$1d538, -(a7) */
    push_long(m, r, 0x0009B906u);                   /* 0x09B900 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09B906 lea.l $10(a7), a7 */

    x = rd32(m, a4 + 8u) - 0x00020000u;             /* 0x09B90A subi.l #$20000, $8(a4) */
    wr32(m, a4 + 8u, x);
    if ((int16_t)rd16(m, a4 + 8u) > 0x00A0) {       /* 0x09B912 cmpi.w #$a0, $8(a4) */
        wr32(m, r->a[6], 0x0009B8DEu);              /* 0x09B918 bgt.b $9b8d6 */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 8u, 0x00A0u);                      /* 0x09B91A move.w #$a0, $8(a4) */
    wr16(m, a5 - 0x03F6u, 4u);                      /* 0x09B920 move.w #$4, -$3f6(a5) */
    wr32(m, r->a[6], 0x0009B92Eu);                  /* 0x09B926 move.l #$9b92e, (a6) */
    r->a[7] += 4u;                                  /* 0x09B92C rts */
    return 0;
}
