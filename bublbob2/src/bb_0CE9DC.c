/* ROM 0x0CE9DC: move the boss horizontally by twice D5 in the selected direction. */
#include "bb_auto.h"

int Bb_0CE9DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t x = rd32(m, a6 + 6u);

    r->d[0] = r->d[5] << 1;                         /* 0x0CE9DC move.l, 0x0CE9DE lsl.l */
    if (rd8(m, a6 + 0x6Eu) == 0u) {                 /* 0x0CE9E0 tst.b, 0x0CE9E4 bne */
        wr32(m, a6 + 6u, x + r->d[0]);              /* 0x0CE9E6 add.l, 0x0CE9EA bra */
    } else {
        wr32(m, a6 + 6u, x - r->d[0]);              /* 0x0CE9EC sub.l */
    }
    r->a[7] += 4u;                                  /* 0x0CE9F0 rts */
    return 0;
}
