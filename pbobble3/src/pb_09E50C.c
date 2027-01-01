/* ROM 0x09E50C: scroll object A4 downward by 1 px/frame (mirroring Y to A5-0x658), tick animation and queue sprite if flags A5+0x3108/A5+0x30FE are clear, until Y reaches -40 (0xFFD8), then advance state to 09E570. */
#include "pb_auto.h"

int Pb_09E50C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t y, d0w;
    int rc;

    y = (uint16_t)(rd16(m, a4 + 0x0Cu) + 1u);       /* 0x09E50C addq.w #$1, $c(a4) */
    wr16(m, a4 + 0x0Cu, y);
    wr16(m, a5 - 0x0658u, y);                       /* 0x09E510 move.w $c(a4), -$658(a5) */

    push_long(m, r, a4);                            /* 0x09E516 move.l a4, -(a7) */
    push_long(m, r, 0x0009E51Eu);                   /* 0x09E518 jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09E51E addq.w #$4, a7 */

    d0w = rd16(m, a4 + 0x0Cu);                      /* 0x09E520 move.w $c(a4), d0 */
    d0w = (uint16_t)(-(int16_t)d0w);                /* 0x09E524 neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0038u);                /* 0x09E526 addi.w #$38, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = rd32(m, a4 + 0x04u);                       /* 0x09E52A movea.l $4(a4), a0 */
    a0 = rd32(m, a0 + 0x04u);                       /* 0x09E52E movea.l $4(a0), a0 */
    r->a[0] = a0;

    if (rd8(m, a5 + 0x3108u) == 0u                  /* 0x09E532..0x09E536 tst.b $3108(a5) ; bne.b $9e560 */
        && rd8(m, a5 + 0x30FEu) == 0u) {            /* 0x09E538..0x09E53C tst.b $30fe(a5) ; bne.b $9e560 */
        push_word(m, r, 0u);                        /* 0x09E53E move.w #$0, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09E542 move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                        /* 0x09E546 move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x09E54A move.w #$0, -(a7) */
        push_word(m, r, d0w);                       /* 0x09E54E move.w d0, -(a7) */
        push_word(m, r, 0x0080u);                   /* 0x09E550 move.w #$80, -(a7) */
        push_long(m, r, rd32(m, a0));               /* 0x09E554 move.l (a0), -(a7) */
        push_long(m, r, 0x0009E55Cu);               /* 0x09E556 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
        r->a[7] += 0x10u;                           /* 0x09E55C lea.l $10(a7), a7 */
    }

    if ((int16_t)rd16(m, a4 + 0x0Cu) < (int16_t)0xFFD8u) { /* 0x09E560..0x09E566 cmpi.w #$ffd8, $c(a4) ; blt.b $9e504 */
        /* tail at 0x09E504..0x09E50A belongs to 09E4AE (not counted) */
        wr32(m, r->a[6], 0x0009E50Cu);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0x0009E570u);                  /* 0x09E568 move.l #$9e570, (a6) */
    r->a[7] += 4u;                                  /* 0x09E56E rts */
    return 0;
}
