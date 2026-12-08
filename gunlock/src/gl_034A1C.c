/* ROM 0x034A1C: builds a 40-word parameter block below A0: 19 pairs of (fixed word, word from (A4)++), then the D5|0x0B00 flag word, then pushes D1 (long), D4 (word) and the word at (A4). */
#include "gl_auto.h"

int Gl_034A1C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x034A1C..0x034AD8: nineteen times
     *   subq.l #$8,A0 ; move.w #imm,(A0)
     *   subq.l #$8,A0 ; move.w (A4)+,(A0)
     * (A4) is read first, then post-incremented by 2. */
    static const uint16_t imm[19] = {
        0x7700u,                                   /* 0x034A1E */
        0x7f00u, 0x7f00u, 0x7f00u, 0xcf00u,        /* 0x034A28 2C 32 3C 46 */
        0x7f00u, 0x7f00u, 0x7f00u, 0x7f00u, 0xcf00u, /* 0x034A50 5A 64 6E 78 */
        0x7f00u, 0x7f00u, 0x7f00u, 0x7f00u, 0xcf00u, /* 0x034A82 8C 96 A0 AA */
        0x7f00u, 0x7f00u, 0x7f00u, 0x7f00u         /* 0x034AB4 BE C8 D2 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];
    uint16_t w;
    int i;

    for (i = 0; i < 19; i++) {
        a0 -= 8u;                                  /* subq.l #$8,A0 */
        wr16(m, a0, imm[i]);                       /* move.w #imm,(A0) */
        a0 -= 8u;                                  /* subq.l #$8,A0 */
        w = rd16(m, a4);                           /* move.w (A4)+,(A0) */
        a4 += 2u;
        wr16(m, a0, w);
    }

    a0 -= 8u;                                      /* 0x034ADA subq.l #$8,A0 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) | 0x0B00u); /* 0x034ADC ori.w #$b00,D5 */
    wr16(m, a0, (uint16_t)d5);                     /* 0x034AE0 move.w D5,(A0) */

    a0 -= 4u;                                      /* 0x034AE2 move.l D1,-(A0) */
    wr32(m, a0, d1);
    a0 -= 2u;                                      /* 0x034AE4 move.w D4,-(A0) */
    wr16(m, a0, (uint16_t)d4);
    a0 -= 2u;                                      /* 0x034AE6 move.w (A4),-(A0) */
    w = rd16(m, a4);
    wr16(m, a0, w);

    r->a[0] = a0;                                  /* 0x0060AFA0 for the capture */
    r->a[4] = a4;                                  /* 19 words consumed: +0x26 */
    r->d[5] = d5;
    r->a[7] = sp + 4u;                             /* 0x034AE8 rts pops the caller's PC */
    return 0;
}
