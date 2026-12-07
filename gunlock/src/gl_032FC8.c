/* ROM 0x032FC8: emit a fixed 20-slot descriptor block downwards from A0 --
 * nine 8-byte-spaced tag words (0x7400 / 0x7C00 / 0xCC00) interleaved with
 * ten words pulled off the table at -(A4), closed by a (D5|0x800), D1, D4,
 * table-word tail; A0 ends 160 bytes lower, A4 20 bytes lower, D5 bit 11 set.
 *
 *   032FC8  subq.l #$8,a0 ; move.w #$7400,(a0)
 *   032FCE  subq.l #$8,a0 ; move.w -(a4),(a0)
 *   ...     (nine tag/value pairs, tags 7400,7C00,7C00,7C00,CC00,7C00 x4)
 *   033022  subq.l #$8,a0 ; ori.w #$800,d5 ; move.w d5,(a0)
 *   03302A  move.l d1,-(a0) ; move.w d4,-(a0) ; move.w -(a4),-(a0)
 *   033030  rts
 *
 * Only A0, A4, D5 and SP (the rts) change. */
#include "gl_auto.h"

int Gl_032FC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x032FC8 subq.l #$8,a0 ; move.w #$7400,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7400u);

    /* 0x032FCE subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x032FD2 subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x032FD8 subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x032FDC subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x032FE2 subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x032FE6 subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x032FEC subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x032FF0 subq.l #$8,a0 ; move.w #$CC00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCC00u);

    /* 0x032FF6 subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x032FFA subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x033000 subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x033004 subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x03300A subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x03300E subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x033014 subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x033018 subq.l #$8,a0 ; move.w #$7C00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7C00u);

    /* 0x03301E subq.l #$8,a0 ; move.w -(a4),(a0) */
    a0 -= 8u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x033022 subq.l #$8,a0 ; ori.w #$800,d5 ; move.w d5,(a0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | ((d5 | 0x0800u) & 0xFFFFu);
    wr16(m, a0, d5);

    /* 0x03302A move.l d1,-(a0) */
    a0 -= 4u;
    wr32(m, a0, d1);

    /* 0x03302C move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0, d4);

    /* 0x03302E move.w -(a4),-(a0) */
    a0 -= 2u;
    a4 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;          /* the rts pops the caller's PC */
    return 0;
}
