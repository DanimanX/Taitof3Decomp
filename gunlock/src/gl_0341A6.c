/* ROM 0x0341A6: emit a downward-growing F3 sprite/display list at A0 -- four
 * groups of (control word + word copied from the table at A4), 8 bytes per slot,
 * then the list tail (D5|0x0A00 flag word, D1 long, D4 word, one more table word).
 *
 *   0341A6  subq.l #$6,A4
 *   0341A8  subq.l #$8,A0 ; move.w #$7600,(A0)
 *   0341AE  subq.l #$8,A0 ; move.w (A4)+,(A0)        (x3 per group)
 *   0341C6  lea.l  -$c(A4),A4                        (x3, groups 2..4 use $7E00)
 *   034224  ori.w  #$a00,D5 ; move.w D5,(A0)
 *   03422A  move.l D1,-(A0) ; move.w D4,-(A0) ; move.w (A4),-(A0) ; rts
 *
 * A0 ends at entry-0xC0, A4 at entry-0x14; only D5's low word is modified. */
#include "gl_auto.h"

int Gl_0341A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t w;

    a4 -= 6u;                                            /* 0x0341A6 subq.l #$6,A4 */

    /* ---- group 1: head word $7600 then three table words ---- */
    a0 -= 8u; wr16(m, a0, 0x7600u);                      /* 0x0341A8 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341AE move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x0341B2 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341B8 */
    a0 -= 8u; wr16(m, a0, 0xCE00u);                      /* 0x0341BC */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341C2 */
    a4 -= 12u;                                           /* 0x0341C6 lea.l -$c(A4),A4 */

    /* ---- group 2 ---- */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x0341CA */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341D0 */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x0341D4 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341DA */
    a0 -= 8u; wr16(m, a0, 0xCE00u);                      /* 0x0341DE */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341E4 */
    a4 -= 12u;                                           /* 0x0341E8 lea.l -$c(A4),A4 */

    /* ---- group 3 ---- */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x0341EC */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341F2 */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x0341F6 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x0341FC */
    a0 -= 8u; wr16(m, a0, 0xCE00u);                      /* 0x034200 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x034206 */
    a4 -= 12u;                                           /* 0x03420A lea.l -$c(A4),A4 */

    /* ---- group 4 (only two table words) ---- */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x03420E */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x034214 */
    a0 -= 8u; wr16(m, a0, 0x7E00u);                      /* 0x034218 */
    a0 -= 8u; w = rd16(m, a4); a4 += 2u; wr16(m, a0, w); /* 0x03421E */

    /* ---- list tail ---- */
    a0 -= 8u;                                            /* 0x034222 subq.l #$8,A0 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) | 0x0A00u);/* 0x034224 ori.w #$a00,D5 */
    wr16(m, a0, (uint16_t)d5);                           /* 0x034228 move.w D5,(A0) */
    a0 -= 4u; wr32(m, a0, d1);                           /* 0x03422A move.l D1,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);                 /* 0x03422C move.w D4,-(A0) */
    a0 -= 2u; wr16(m, a0, rd16(m, a4));                  /* 0x03422E move.w (A4),-(A0) */

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;                              /* 0x034230 rts */
    return 0;
}
