/* ROM 0x044AD0: step animation index A2+0x0E by sign of D0.w (skipping NULLs), unpack frame offsets/delays into A2+0x2A/0xCA. */
#include "kk_auto.h"

int Kk_044AD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w, d2w, d3w;
    uint32_t d0, a0, a1, a4;

    for (;;) {
        if ((int16_t)d0w >= 0) {                                   /* 0x044AD0..0x044AD2 tst.w d0 ; bmi.b $44ae8 */
            d1w = (uint16_t)(rd16(m, a2 + 0x0Eu) + 1u);            /* 0x044AD4..0x044AD8 addq.w #1,$e(a2) ; move.w $e(a2),d1 */
            wr16(m, a2 + 0x0Eu, d1w);
            if (d1w > rd16(m, a2 + 0x10u)) {                       /* 0x044ADC..0x044AE0 cmp.w $10(a2),d1 ; bls.b $44af4 */
                wr16(m, a2 + 0x0Eu, 0u);                           /* 0x044AE2 clr.w $e(a2) ; 0x044AE6 bra.b $44af4 */
            }
        } else {
            d1w = (uint16_t)(rd16(m, a2 + 0x0Eu) - 1u);            /* 0x044AE8 subq.w #1,$e(a2) */
            wr16(m, a2 + 0x0Eu, d1w);
            if ((int16_t)d1w < 0) {                                /* 0x044AEC bpl.b $44af4 */
                wr16(m, a2 + 0x0Eu, rd16(m, a2 + 0x10u));          /* 0x044AEE move.w $10(a2),$e(a2) */
            }
        }

        d1w = rd16(m, a2 + 0x0Eu);                                 /* 0x044AF4 move.w $e(a2),d1 */
        d1w = (uint16_t)(d1w * 4u);                                /* 0x044AF8 mulu.w #$4,d1 */
        a4 = rd32(m, a2 + 0x1Au);                                  /* 0x044AFC movea.l $1a(a2),a4 */
        a4 = rd32(m, (uint32_t)((int32_t)a4 + (int32_t)(int16_t)d1w)); /* 0x044B00 movea.l (a4,d1.w),a4 */
        if (a4 != 0u) {                                            /* 0x044B04..0x044B06 move.l a4,d1 ; beq.b $44ad0 */
            break;
        }
    }

    wr32(m, a2 + 0x26u, a4);                                       /* 0x044B08 move.l a4,$26(a2) */
    a0 = a2 + 0x2Au;                                               /* 0x044B0C lea.l $2a(a2),a0 */
    a1 = a2 + 0xCAu;                                               /* 0x044B10 lea.l $ca(a2),a1 */
    d0 = 0u;                                                       /* 0x044B14 moveq #$0,d0 */
    d1w = 0u;                                                      /* 0x044B16 moveq #$0,d1 */
    d2w = 0xFFFFu;                                                 /* 0x044B18 moveq #$ff,d2 */
    d3w = 0u;                                                      /* 0x044B1A moveq #$0,d3 */

    for (;;) {
        wr16(m, a0, d3w);                                          /* 0x044B2E move.w d3,(a0)+ */
        a0 += 2u;
        wr16(m, a1, d1w);                                          /* 0x044B30 move.w d1,(a1)+ */
        a1 += 2u;
        d1w = rd16(m, a4);                                         /* 0x044B32 move.w (a4),d1 */
        if ((int16_t)d1w < 0) {                                    /* 0x044B34 bpl.b $44b1e */
            break;
        }
        d2w = (uint16_t)(d2w + 1u);                                /* 0x044B1E addq.w #$1,d2 */
        d0 = (rd32(m, a4 + 0x0Cu) != 0u) ? 0x1Au : 0x10u;          /* 0x044B20..0x044B28 */
        a4 = (uint32_t)((int32_t)a4 + (int32_t)(int16_t)(uint16_t)d0); /* 0x044B2A adda.w d0,a4 */
        d3w = (uint16_t)(d3w + (uint16_t)d0);                      /* 0x044B2C add.w d0,d3 */
    }

    wr16(m, a1, d1w);                                              /* 0x044B36 move.w d1,(a1) */
    a0 -= 2u;                                                      /* 0x044B38 move.w d1,-(a0) */
    wr16(m, a0, d1w);
    wr16(m, a2 + 0x16Eu, d2w);                                     /* 0x044B3A move.w d2,$16e(a2) */
    wr16(m, a2 + 0x16Cu, 0u);                                      /* 0x044B3E clr.w $16c(a2) */
    wr16(m, a2 + 0x16Au, 0u);                                      /* 0x044B42 clr.w $16a(a2) */
    wr8(m, a2 + 0x170u, 0u);                                       /* 0x044B46 sf.b $170(a2) */

    if (d1w == 0xFFFEu) {                                          /* 0x044B4A..0x044B4E cmpi.w #$fffe,d1 ; beq.b $44b52 */
        d0 = rd32(m, a4 + 2u) - rd32(m, a2 + 0x26u);               /* 0x044B52..0x044B56 move.l $2(a4),d0 ; sub.l $26(a2),d0 */
        a0 = a2 + 0x2Au;                                           /* 0x044B5A lea.l $2a(a2),a0 */
        d1w = 0xFFFFu;                                             /* 0x044B5E moveq #$ff,d1 */
        do {
            uint16_t w = rd16(m, a0);                              /* 0x044B62 cmp.w (a0)+,d0 */
            d1w = (uint16_t)(d1w + 1u);                            /* 0x044B60 addq.w #$1,d1 */
            a0 += 2u;
            if ((int16_t)(uint16_t)d0 <= (int16_t)w) {             /* 0x044B64 bgt.b $44b60 */
                break;
            }
        } while (1);
        wr16(m, a2 + 0x24u, d1w);                                  /* 0x044B66 move.w d1,$24(a2) */
        r->d[0] = d0;
        r->d[1] = 0xFFFF0000u | d1w;
    } else {
        r->d[0] = d0;
        r->d[1] = (uint32_t)d1w;
    }

    r->d[2] = 0xFFFF0000u | d2w;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x044B50 / 0x044B6A rts */
    return 0;
}
