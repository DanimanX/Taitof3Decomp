/* ROM 0x0074BE: tick 8 periodic byte bitmask timers at A5-0x538 and store active flag at A5-0x53A. */
#include "pb_auto.h"

int Pb_0074BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 - 0x0538u;                     /* 0x0074C2 lea.l -$538(a5),a4 */
    int16_t d6w = 7;                                /* 0x0074C6 move.w #$7,d6 */
    int16_t d7w = d6w;                              /* 0x0074CA move.w d6,d7 */

    /* 0x0074BE movem.l d0/d6-d7/a0/a4,-(a7) */
    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[0]);

    do {
        uint32_t d0 = rd32(m, a4);                  /* 0x0074CC move.l (a4),d0 */
        if (d0 != 0u) {                             /* 0x0074CE beq.w $751e */
            int16_t w8 = (int16_t)rd16(m, a4 + 8u); /* 0x0074D2 tst.w $8(a4) */
            if (w8 >= 0) {                          /* 0x0074D6 bmi.w $74e2 */
                w8 = (int16_t)(w8 - 1);             /* 0x0074DA subq.w #$1,$8(a4) */
                wr16(m, a4 + 8u, (uint16_t)w8);
                if (w8 >= 0) {                      /* 0x0074DE bpl.w $751e */
                    goto next_slot;
                }
            }
            {
                int16_t wc = (int16_t)(rd16(m, a4 + 0x0Cu) - 1u); /* 0x0074E2 subq.w #$1,$c(a4) */
                wr16(m, a4 + 0x0Cu, (uint16_t)wc);
                if (wc < 0) {                       /* 0x0074E6 bpl.w $750a */
                    int16_t w4;
                    wr16(m, a4 + 0x0Cu, rd16(m, a4 + 0x0Eu)); /* 0x0074EA move.w $e(a4),$c(a4) */
                    wr16(m, a4 + 8u, rd16(m, a4 + 0x0Au));    /* 0x0074F0 move.w $a(a4),$8(a4) */
                    w4 = (int16_t)rd16(m, a4 + 4u); /* 0x0074F6 tst.w $4(a4) */
                    if (w4 >= 0) {                  /* 0x0074FA bmi.w $750a */
                        w4 = (int16_t)(w4 - 1);     /* 0x0074FE subq.w #$1,$4(a4) */
                        wr16(m, a4 + 4u, (uint16_t)w4);
                        if (w4 < 0) {               /* 0x007502 bpl.w $750a */
                            wr32(m, a4, 0u);        /* 0x007506 clr.l (a4) */
                            d6w = (int16_t)(d6w - 1); /* 0x007508 subq.w #$1,d6 */
                        }
                    }
                }
            }
            {
                uint32_t a0 = d0;                   /* 0x00750A movea.l d0,a0 */
                int16_t mask = (int16_t)rd16(m, a4 + 6u); /* 0x00750C move.w $6(a4),d0 */
                if (mask < 0) {                     /* 0x007510 bpl.w $751c */
                    uint8_t b = (uint8_t)(~((uint8_t)mask)); /* 0x007514 not.b d0 */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) & b));   /* 0x007516 and.b d0,(a0) */
                } else {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | (uint8_t)mask)); /* 0x00751C or.b d0,(a0) */
                }
            }
        }
next_slot:
        a4 += 0x10u;                                /* 0x00751E lea.l $10(a4),a4 */
    } while (d7w-- != 0);                           /* 0x007522 dbra d7,$74cc */

    wr8(m, a5 - 0x053Au, (d6w >= 0) ? 0xFFu : 0x00u); /* 0x007526..0x007528 tst.w d6 ; spl.b -$53a(a5) */

    /* 0x00752C movem.l (a7)+,d0/d6-d7/a0/a4 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x007530 rts */
    return 0;
}
