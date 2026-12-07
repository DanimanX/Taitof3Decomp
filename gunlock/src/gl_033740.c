/* ROM 0x033740: builds a descending command/parameter list below A0 (header words
 * 0x7500/0x7D00/0xCD00 interleaved with parameter words pulled from the record
 * table at A4), then tails it with D5|0x0900, D1, D4 and one more A4 word. */
#include "gl_auto.h"

int Gl_033740(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t w;

    a4 += 6u;                                          /* 0x033740 addq.l #$6,a4 */

    a0 -= 8u;                                          /* 0x033742 subq.l #$8,a0 */
    wr16(m, a0, 0x7500u);                              /* 0x033744 move.w #$7500,(a0) */

    a0 -= 8u;                                          /* 0x033748 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x03374A move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x03374C subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x03374E move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x033752 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x033754 move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x033756 subq.l #$8,a0 */
    wr16(m, a0, 0xcd00u);                              /* 0x033758 move.w #$cd00,(a0) */

    a0 -= 8u;                                          /* 0x03375C subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x03375E move.w -(a4),(a0) */

    a4 += 12u;                                         /* 0x033760 lea.l $c(a4),a4 */

    a0 -= 8u;                                          /* 0x033764 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x033766 move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x03376A subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x03376C move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x03376E subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x033770 move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x033774 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x033776 move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x033778 subq.l #$8,a0 */
    wr16(m, a0, 0xcd00u);                              /* 0x03377A move.w #$cd00,(a0) */

    a0 -= 8u;                                          /* 0x03377E subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x033780 move.w -(a4),(a0) */

    a4 += 12u;                                         /* 0x033782 lea.l $c(a4),a4 */

    a0 -= 8u;                                          /* 0x033786 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x033788 move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x03378C subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x03378E move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x033790 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x033792 move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x033796 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x033798 move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x03379A subq.l #$8,a0 */
    wr16(m, a0, 0xcd00u);                              /* 0x03379C move.w #$cd00,(a0) */

    a0 -= 8u;                                          /* 0x0337A0 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x0337A2 move.w -(a4),(a0) */

    a4 += 12u;                                         /* 0x0337A4 lea.l $c(a4),a4 */

    a0 -= 8u;                                          /* 0x0337A8 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x0337AA move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x0337AE subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x0337B0 move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x0337B2 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00u);                              /* 0x0337B4 move.w #$7d00,(a0) */

    a0 -= 8u;                                          /* 0x0337B8 subq.l #$8,a0 */
    a4 -= 2u; w = rd16(m, a4); wr16(m, a0, w);         /* 0x0337BA move.w -(a4),(a0) */

    a0 -= 8u;                                          /* 0x0337BC subq.l #$8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((uint16_t)r->d[5] | 0x0900u);           /* 0x0337BE ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                    /* 0x0337C2 move.w d5,(a0) */

    a0 -= 4u; wr32(m, a0, r->d[1]);                    /* 0x0337C4 move.l d1,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[4]);          /* 0x0337C6 move.w d4,-(a0) */
    a4 -= 2u; w = rd16(m, a4);                         /* 0x0337C8 move.w -(a4),-(a0) */
    a0 -= 2u; wr16(m, a0, w);

    r->a[0] = a0;                                      /* A0 = entry A0 - 0xC0 */
    r->a[4] = a4;                                      /* A4 = entry A4 + 0x12 */
    r->a[7] = sp + 4u;                                 /* 0x0337CA rts pops the caller's PC */
    return 0;
}
