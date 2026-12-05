/* ROM 0x0CD3AE: OR 0x6604 over the word below A2 and bump the byte counter at A6+0x70. */
#include "bb_auto.h"

int Bb_0CD3AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2] - 2u;                           /* 0x0CD3AE ori.w #$6604,-(a2): predecrement */
    r->a[2] = a2;
    wr16(m, a2, (uint16_t)(rd16(m, a2) | 0x6604u));       /* 0x0CD3AE ori.w #$6604,-(a2) */
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD3B2 addq.b #1,$70(a6) */
    r->a[7] += 4u;                                        /* 0x0CD3B6 rts */
    return 0;
}
