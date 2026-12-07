/* ROM 0x032B5A: build a 21-word command block downwards from A0 - nineteen
 * eight-byte slots (alternating $7400/$CC00/$7C00 constants and words popped
 * off A4) followed by an $0800-flagged D5, D1, D4 and one last A4 word. */
#include "gl_auto.h"

int Gl_032B5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x032B5A subq.l #$8,a0 ; 0x032B5C move.w #$7400,(a0) */
    a0 -= 8u; wr16(m, a0, 0x7400u);
    /* 0x032B60 subq.l #$8,a0 ; 0x032B62 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B64 subq.l #$8,a0 ; 0x032B66 move.w #$CC00,(a0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032B6A subq.l #$8,a0 ; 0x032B6C move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B6E subq.l #$8,a0 ; 0x032B70 move.w #$7C00,(a0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032B74 subq.l #$8,a0 ; 0x032B76 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B78 subq.l #$8,a0 ; 0x032B7A move.w #$CC00,(a0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032B7E subq.l #$8,a0 ; 0x032B80 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B82 subq.l #$8,a0 ; 0x032B84 move.w #$7C00,(a0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032B88 subq.l #$8,a0 ; 0x032B8A move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B8C subq.l #$8,a0 ; 0x032B8E move.w #$CC00,(a0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032B92 subq.l #$8,a0 ; 0x032B94 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032B96 subq.l #$8,a0 ; 0x032B98 move.w #$7C00,(a0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032B9C subq.l #$8,a0 ; 0x032B9E move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032BA0 subq.l #$8,a0 ; 0x032BA2 move.w #$CC00,(a0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032BA6 subq.l #$8,a0 ; 0x032BA8 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032BAA subq.l #$8,a0 ; 0x032BAC move.w #$7C00,(a0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032BB0 subq.l #$8,a0 ; 0x032BB2 move.w -(a4),(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BB4 subq.l #$8,a0 ; 0x032BB6 ori.w #$800,d5 ; 0x032BBA move.w d5,(a0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 | 0x0800u);
    wr16(m, a0, (uint16_t)d5);

    /* 0x032BBC move.l d1,-(a0) */
    a0 -= 4u; wr32(m, a0, d1);
    /* 0x032BBE move.w d4,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);
    /* 0x032BC0 move.w -(a4),-(a0) */
    a0 -= 2u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;                                  /* 0x032B5A..0x032BC0 */
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;                             /* 0x032BC2 rts */
    return 0;
}
