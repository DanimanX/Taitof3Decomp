/* ROM 0x09B88E: draw boss assembly and overlay sprite 0x1D516, scroll Y ($C(A4)) up by 2.0 until <= 0x30, then set A5-0x3F6=3 and advance (A6) to $9B8DE. */
#include "pb_auto.h"

int Pb_09B88E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t y;
    int rc;

    push_long(m, r, 0x0009B892u);                   /* 0x09B88E bsr.w $9b982 */
    if ((rc = Pb_09B982(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0x0002u);                       /* 0x09B892 move.w #$2, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09B896 move.w #$1a2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B89A move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B89E move.w #$0, -(a7) */
    push_word(m, r, 0x00C8u);                       /* 0x09B8A2 move.w #$c8, -(a7) */
    push_word(m, r, 0x0040u);                       /* 0x09B8A6 move.w #$40, -(a7) */
    push_long(m, r, 0x0001D516u);                   /* 0x09B8AA move.l #$1d516, -(a7) */
    push_long(m, r, 0x0009B8B6u);                   /* 0x09B8B0 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09B8B6 lea.l $10(a7), a7 */

    y = rd32(m, a4 + 0x0Cu) - 0x00020000u;          /* 0x09B8BA subi.l #$20000, $c(a4) */
    wr32(m, a4 + 0x0Cu, y);
    if ((int16_t)rd16(m, a4 + 0x0Cu) > 0x0030) {    /* 0x09B8C2 cmpi.w #$30, $c(a4) */
        wr32(m, r->a[6], 0x0009B88Eu);              /* 0x09B8C8 bgt.b $9b886 */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 0x0Cu, 0x0030u);                   /* 0x09B8CA move.w #$30, $c(a4) */
    wr16(m, a5 - 0x03F6u, 3u);                      /* 0x09B8D0 move.w #$3, -$3f6(a5) */
    wr32(m, r->a[6], 0x0009B8DEu);                  /* 0x09B8D6 move.l #$9b8de, (a6) */
    r->a[7] += 4u;                                  /* 0x09B8DC rts */
    return 0;
}
