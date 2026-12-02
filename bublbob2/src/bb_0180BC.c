/* ROM 0x0180BC: set the two high bits of byte +0x2A in all 24 bubble slots. */
#include "bb_auto.h"

int Bb_0180BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bubble = r->a[5] - 0x66B8u;       /* 0x0180C0 */
    /* 0x0180BC/0x0180D8 save and restore D0-D1/A0. */
    for (unsigned i = 0; i < 24; ++i, bubble += 0x40u) { /* 0x0180C4-0x0180D4 */
        wr8(m, bubble + 0x2Au, rd8(m, bubble + 0x2Au) | 0xC0u); /* 0x0180CA */
    }
    r->a[7] += 4u;                             /* 0x0180DC */
    return 0;
}
