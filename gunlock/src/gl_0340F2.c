/* ROM 0x0340F2: build a downward-growing command list: emit $7600/$7E00/$CE00 constant words interleaved with words pulled from the (A4)+ stream in four blocks, then append D5|$0A00, long D1, word D4 and one last word from (A4). */
#include "gl_auto.h"

int Gl_0340F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    /* ---- block 1: $7600 w0 $7E00 w1 $7E00 w2 $CE00 w3 ---- */
    a4 -= 8u;                                   /* 0x0340F2 subq.l #$8,a4 */
    a0 -= 8u;                                   /* 0x0340F4 subq.l #$8,a0 */
    wr16(m, a0, 0x7600u);                       /* 0x0340F6 move.w #$7600,(a0) */
    a0 -= 8u;                                   /* 0x0340FA subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x0340FC move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x0340FE subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034100 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034104 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034106 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034108 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x03410A move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x03410E subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034110 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034112 subq.l #$8,a0 */
    wr16(m, a0, 0xCE00u);                       /* 0x034114 move.w #$CE00,(a0) */
    a0 -= 8u;                                   /* 0x034118 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x03411A move.w (a4)+,(a0) */
    a4 -= 16u;                                  /* 0x03411C lea.l -$10(a4),a4 */

    /* ---- block 2: $7E00 w4 $7E00 w5 $7E00 w6 $CE00 w7 ---- */
    a0 -= 8u;                                   /* 0x034120 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034122 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034126 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034128 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x03412A subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x03412C move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034130 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034132 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034134 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034136 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x03413A subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x03413C move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x03413E subq.l #$8,a0 */
    wr16(m, a0, 0xCE00u);                       /* 0x034140 move.w #$CE00,(a0) */
    a0 -= 8u;                                   /* 0x034144 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034146 move.w (a4)+,(a0) */
    a4 -= 16u;                                  /* 0x034148 lea.l -$10(a4),a4 */

    /* ---- block 3: $7E00 w8 $7E00 w9 $7E00 w10 $CE00 w11 ---- */
    a0 -= 8u;                                   /* 0x03414C subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x03414E move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034152 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034154 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034156 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034158 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x03415C subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x03415E move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034160 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034162 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034166 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034168 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x03416A subq.l #$8,a0 */
    wr16(m, a0, 0xCE00u);                       /* 0x03416C move.w #$CE00,(a0) */
    a0 -= 8u;                                   /* 0x034170 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034172 move.w (a4)+,(a0) */
    a4 -= 16u;                                  /* 0x034174 lea.l -$10(a4),a4 */

    /* ---- block 4: $7E00 w12 $7E00 w13 $7E00 w14, then D5|$0A00 ---- */
    a0 -= 8u;                                   /* 0x034178 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x03417A move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x03417E subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034180 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034182 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x034184 move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034186 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034188 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x03418A subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                       /* 0x03418C move.w #$7E00,(a0) */
    a0 -= 8u;                                   /* 0x034190 subq.l #$8,a0 */
    w = rd16(m, a4); a4 += 2u; wr16(m, a0, w);  /* 0x034192 move.w (a4)+,(a0) */
    a0 -= 8u;                                   /* 0x034194 subq.l #$8,a0 */
    wr16(m, a0, 0xCE00u);                       /* 0x034196 move.w #$CE00,(a0) (overwritten below) */
    d5 = (d5 & 0xFFFF0000u) | ((d5 | 0x0A00u) & 0xFFFFu); /* 0x034198 ori.w #$A00,d5 */
    wr16(m, a0, (uint16_t)d5);                  /* 0x03419C move.w d5,(a0) - same slot as the $CE00 */

    /* ---- trailer: long D1, word D4, word (A4) (no post-inc) ---- */
    a0 -= 4u; wr32(m, a0, d1);                  /* 0x03419E move.l d1,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);        /* 0x0341A0 move.w d4,-(a0) */
    a0 -= 2u; wr16(m, a0, rd16(m, a4));         /* 0x0341A2 move.w (a4),-(a0) */

    r->a[0] = a0;                               /* 0x60B320 -> 0x60B220 */
    r->a[4] = a4;                               /* 0x0C8B6A -> 0x0C8B50 */
    r->d[5] = d5;                               /* 0x0000000A -> 0x00000A0A */
    r->a[7] = sp + 4u;                          /* 0x0341A4 rts pops the caller's PC */
    return 0;
}
