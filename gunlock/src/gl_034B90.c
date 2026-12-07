/* ROM 0x034B90: emit a fixed 23-word command/parameter block downwards from A0:
 * eleven constant opcodes (0x7700 / 0x7F00 / 0xCF00) interleaved with eleven
 * words copied out of the A4 table (A4 += 2 each time), then D5|0x0B00, D1 as a
 * long, D4 as a word and the final A4 word; A0 ends at entry-192, A4 at entry+22. */
#include "gl_auto.h"

int Gl_034B90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];

    /* 0x034B90 subq.l #$8,a0 ; 0x034B92 move.w #$7700,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7700u);

    /* 0x034B96 subq.l #$8,a0 ; 0x034B98 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034B9A subq.l #$8,a0 ; 0x034B9C move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BA0 subq.l #$8,a0 ; 0x034BA2 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BA4 subq.l #$8,a0 ; 0x034BA6 move.w #$CF00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCF00u);

    /* 0x034BAA subq.l #$8,a0 ; 0x034BAC move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BAE subq.l #$8,a0 ; 0x034BB0 move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BB4 subq.l #$8,a0 ; 0x034BB6 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BB8 subq.l #$8,a0 ; 0x034BBA move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BBE subq.l #$8,a0 ; 0x034BC0 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BC2 subq.l #$8,a0 ; 0x034BC4 move.w #$CF00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCF00u);

    /* 0x034BC8 subq.l #$8,a0 ; 0x034BCA move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BCC subq.l #$8,a0 ; 0x034BCE move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BD2 subq.l #$8,a0 ; 0x034BD4 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BD6 subq.l #$8,a0 ; 0x034BD8 move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BDC subq.l #$8,a0 ; 0x034BDE move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BE0 subq.l #$8,a0 ; 0x034BE2 move.w #$CF00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCF00u);

    /* 0x034BE6 subq.l #$8,a0 ; 0x034BE8 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BEA subq.l #$8,a0 ; 0x034BEC move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BF0 subq.l #$8,a0 ; 0x034BF2 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BF4 subq.l #$8,a0 ; 0x034BF6 move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034BFA subq.l #$8,a0 ; 0x034BFC move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034BFE subq.l #$8,a0 ; 0x034C00 ori.w #$0B00,d5 ; 0x034C04 move.w d5,(a0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | ((d5 | 0x0B00u) & 0x0000FFFFu);
    wr16(m, a0, (uint16_t)d5);

    /* 0x034C06 move.l d1,-(a0) */
    a0 -= 4u;
    wr32(m, a0, d1);

    /* 0x034C08 move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d4);

    /* 0x034C0A move.w (a4),-(a0)   (no post-increment of A4 here) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x034C0C rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;   /* the rts pops the caller's PC */
    return 0;
}
