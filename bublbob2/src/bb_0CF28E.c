/* ROM 0x0CF28E: clear object bits 3 and 5 at A6+0x6A. */
#include "bb_auto.h"

int Bb_0CF28E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t flags = r->a[6] + 0x6Au;

    wr8(m, flags, rd8(m, flags) & ~0x08u); /* 0x0CF28E bclr */
    wr8(m, flags, rd8(m, flags) & ~0x20u); /* 0x0CF294 bclr */
    r->a[7] += 4u;                        /* 0x0CF29A rts */
    return 0;
}
