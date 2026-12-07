/* ROM 0x034AEA: emit a fixed sprite/command block downwards from A0: 31
 * (subq.l #8,A0 ; move.w src,(A0)) pairs -- 15 constant control words
 * (0x7700 / 0x7F00 / 0xCF00) interleaved with 15 words copied out of the
 * (A4)+ table -- closed by the D5|0x0B00 flag word, the D1 long, the D4 word
 * and one last (A4) word.  A0 -= 0x100, A4 += 0x1E, D5 |= 0x0B00 (low word);
 * nothing else changes and the rts pops the caller's PC. */
#include "gl_auto.h"

int Gl_034AEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5;

    a0 -= 8u; wr16(m, a0, 0x7700u);                 /* 0x034AEA subq.l #8,A0 / 0x034AEC move.w #$7700,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034AF0 / 0x034AF2 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034AF4 / 0x034AF6 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034AFA / 0x034AFC move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034AFE / 0x034B00 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B04 / 0x034B06 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCF00u);                 /* 0x034B08 / 0x034B0A move.w #$CF00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B0E / 0x034B10 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B12 / 0x034B14 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B18 / 0x034B1A move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B1C / 0x034B1E move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B22 / 0x034B24 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B26 / 0x034B28 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B2C / 0x034B2E move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCF00u);                 /* 0x034B30 / 0x034B32 move.w #$CF00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B36 / 0x034B38 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B3A / 0x034B3C move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B40 / 0x034B42 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B44 / 0x034B46 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B4A / 0x034B4C move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B4E / 0x034B50 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B54 / 0x034B56 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCF00u);                 /* 0x034B58 / 0x034B5A move.w #$CF00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B5E / 0x034B60 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B62 / 0x034B64 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B68 / 0x034B6A move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B6C / 0x034B6E move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B72 / 0x034B74 move.w (A4)+,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7F00u);                 /* 0x034B76 / 0x034B78 move.w #$7F00,(A0) */
    a0 -= 8u; wr16(m, a0, rd16(m, a4)); a4 += 2u;   /* 0x034B7C / 0x034B7E move.w (A4)+,(A0) */

    a0 -= 8u;                                       /* 0x034B80 subq.l #8,A0 */
    d5 = r->d[5];                                   /* 0x034B82 ori.w #$0B00,D5 (low word only) */
    d5 = (d5 & 0xFFFF0000u) | ((uint16_t)d5 | 0x0B00u);
    r->d[5] = d5;
    wr16(m, a0, (uint16_t)d5);                      /* 0x034B86 move.w D5,(A0) */

    a0 -= 4u; wr32(m, a0, d1);                      /* 0x034B88 move.l D1,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);            /* 0x034B8A move.w D4,-(A0) */
    a0 -= 2u; wr16(m, a0, rd16(m, a4));             /* 0x034B8C move.w (A4),-(A0)  (no post-increment) */

    r->a[0] = a0;                                   /* A0 = entry A0 - 0x100 */
    r->a[4] = a4;                                   /* A4 = entry A4 + 0x1E  */
    r->a[7] = r->a[7] + 4u;                         /* 0x034B8E rts pops the return address */
    return 0;
}
