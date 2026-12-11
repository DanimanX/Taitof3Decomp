/* ROM 0x0B2178: fill 0xE0 words at 0x402374 with D0.w and 0xE0 words at 0x4026FC with D1.w. */
#include "gl_auto.h"

int Gl_0B2178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00402374u;                      /* 0x0B2178 lea.l $402374.l, a0 */
    uint32_t a1 = 0x004026FCu;                      /* 0x0B217E lea.l $4026fc.l, a1 */
    uint16_t w0 = (uint16_t)r->d[0];
    uint16_t w1 = (uint16_t)r->d[1];

    for (unsigned i = 0; i < 0xE0u; ++i) {          /* 0x0B2184..0x0B218C move.w #$df, d6 ; dbra */
        wr16(m, a0, w0);                            /* 0x0B2188 move.w d0, (a0)+ */
        wr16(m, a1, w1);                            /* 0x0B218A move.w d1, (a1)+ */
        a0 += 2u;
        a1 += 2u;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = set_word(r->d[6], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x0B2190 rts */
    return 0;
}
