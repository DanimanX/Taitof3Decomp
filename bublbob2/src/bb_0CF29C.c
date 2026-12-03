/* ROM 0x0CF29C: set object flags at A6+1 and update flags at A6+2. */
#include "bb_auto.h"

int Bb_0CF29C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    wr8(m, object + 2u, rd8(m, object + 2u) | 0x40u);  /* 0x0CF29C bset */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x80u);  /* 0x0CF2A2 bset */
    wr8(m, object + 2u, rd8(m, object + 2u) & ~0x04u); /* 0x0CF2A8 bclr */
    r->a[7] += 4u;                                     /* 0x0CF2AE rts */
    return 0;
}
