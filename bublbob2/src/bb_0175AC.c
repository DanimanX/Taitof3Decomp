/* ROM 0x0175AC: set the mode flag when configuration bit 6 is clear. */
#include "bb_auto.h"

int Bb_0175AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0175AC btst #14 on memory uses the bit number modulo eight. */
    uint8_t flag = (rd8(m, a5 - 0x7E56u) & 0x40u) ? 0u : 0xFFu;

    wr8(m, a5 + 0x21Cu, flag);                /* 0x0175B2 seq */
    r->a[7] += 4u;                            /* 0x0175B6 rts */
    return 0;
}
