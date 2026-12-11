/* ROM 0x06D24C: queue sprite from $70/$74 via 0x02D184 using frame index $84(A4)
 * and advance or wrap $84(A4) depending on bit 0 of $88(A4). */
#include "gl_auto.h"

int Gl_06D24C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5w = rd16(m, a4 + 0x0084u);           /* 0x06D24C move.w $84(a4),d5 */

    r->d[5] = set_word(r->d[5], d5w);
    if ((int16_t)d5w < 0) {                         /* 0x06D250 bmi.b $6d29e */
        r->a[7] += 4u;                              /* 0x06D29E rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x0070u);                /* 0x06D252 move.l $70(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0074u);                /* 0x06D256 move.l $74(a4),d1 */
    r->d[3] = set_word(r->d[3], 0x000Cu);           /* 0x06D25A move.w #$c,d3 */
    /* 0x06D25E move.w $6d2a0(pc,d5.w),d5 (scale=2, PC=0x06D260+0x40=0x06D2A0) */
    d5w = rd16(m, 0x06D2A0u + (uint32_t)(int32_t)(int16_t)d5w * 2u);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = 0x000C0BB4u;                          /* 0x06D264 lea.l $c0bb4.l,a0 */
    push_long(m, r, 0x06D270u);                     /* 0x06D26A jsr $2d184.l */
    if (Gl_02D184(m, r) < 0)
        return -1;

    /* 0x06D270 btst.b #$0,$88(a4) ; beq.b $6d280 */
    if ((rd8(m, a4 + 0x0088u) & 1u) != 0u &&
        rd16(m, a4 + 0x0084u) > 2u) {               /* 0x06D278 cmpi.w #$2,$84(a4) ; bhi.b $6d294 */
        uint16_t v = (uint16_t)~rd16(m, a4 + 0x0084u); /* 0x06D294 not.w $84(a4) */
        v &= 0x0007u;                               /* 0x06D298 andi.w #$7,$84(a4) */
        wr16(m, a4 + 0x0084u, v);
    } else {
        uint16_t v = (uint16_t)(rd16(m, a4 + 0x0084u) + 1u); /* 0x06D280 addq.w #$1,$84(a4) */
        wr16(m, a4 + 0x0084u, v);
        if (v > 8u)                                 /* 0x06D284 cmpi.w #$8,$84(a4) ; bls.b $6d29e */
            wr16(m, a4 + 0x0084u, 0xFFFFu);         /* 0x06D28C move.w #$ffff,$84(a4) */
    }

    r->a[7] += 4u;                                  /* 0x06D29E rts */
    return 0;
}
