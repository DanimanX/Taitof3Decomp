/* ROM 0x0349B2: builds a 40-word sprite parameter block below A0: 9 pairs of
 * (fixed word, word from (A4)++), then the D5|0x0B00 flag word, then pushes
 * D1 (long), D4 (word) and the word at (A4). */
#include "gl_auto.h"

int Gl_0349B2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0349B2..0x034A0A: nine times
     *   subq.l #$8,A0 ; move.w #imm,(A0)
     *   subq.l #$8,A0 ; move.w (A4)+,(A0) */
    static const uint16_t imm[9] = {
        0x7700u,                                         /* 0x0349B4 */
        0xcf00u, 0x7f00u, 0xcf00u, 0x7f00u,              /* 0x0349BE C8 D2 DC */
        0xcf00u, 0x7f00u, 0xcf00u, 0x7f00u               /* 0x0349E6 F0 FA 34A04 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];
    uint16_t w;
    int i;

    for (i = 0; i < 9; i++) {
        a0 -= 8u;                                    /* subq.l #$8,A0 */
        wr16(m, a0, imm[i]);                         /* move.w #imm,(A0) */
        a0 -= 8u;                                    /* subq.l #$8,A0 */
        w = rd16(m, a4);                             /* move.w (A4)+,(A0) */
        a4 += 2u;
        wr16(m, a0, w);
    }

    a0 -= 8u;                                        /* 0x034A0C subq.l #$8,A0 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) | 0x0B00u); /* 0x034A0E ori.w #$b00,D5 */
    wr16(m, a0, (uint16_t)d5);                       /* 0x034A12 move.w D5,(A0) */

    a0 -= 4u;                                        /* 0x034A14 move.l D1,-(A0) */
    wr32(m, a0, d1);
    a0 -= 2u;                                        /* 0x034A16 move.w D4,-(A0) */
    wr16(m, a0, (uint16_t)d4);
    a0 -= 2u;                                        /* 0x034A18 move.w (A4),-(A0) */
    w = rd16(m, a4);
    wr16(m, a0, w);

    r->a[0] = a0;
    r->a[4] = a4;                                    /* nine words consumed: +0x12 */
    r->d[5] = d5;
    r->a[7] = sp + 4u;                               /* 0x034A1A rts */
    return 0;
}
