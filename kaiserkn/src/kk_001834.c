/* ROM 0x001834: shift D5 left by D0, then conditionally clear a flag byte or
 * clear a counter and decrement a timer byte based on a mode check */
#include "kk_auto.h"

int Kk_001834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x001834  lsl.l d0,d5 (the count is D0 modulo 64) */
    r->d[5] = (r->d[0] & 63u) > 31u ? 0u : r->d[5] << (r->d[0] & 63u);

    /* 0x001836  cmpi.b #$4, -$1e53(a5) — compare byte at A5-0x1E53 with 4 */
    if (rd8(m, a5 - 0x1E53u) == 4u) {  /* 0x00183C beq.b $1846 */
        /* 0x001846  clr.b -$1e57(a5) */
        wr8(m, a5 - 0x1E57u, 0u);
        /* 0x00184A  clr.b -$1e53(a5) */
        wr8(m, a5 - 0x1E53u, 0u);
        /* 0x00184E  subq.b #$1, -$1e5b(a5) */
        wr8(m, a5 - 0x1E5Bu, (uint8_t)(rd8(m, a5 - 0x1E5Bu) - 1u));
    } else {
        /* 0x00183E  bclr.b #$3, -$1e7a(a5) — clear bit 3 of byte at A5-0x1E7A */
        uint8_t b = rd8(m, a5 - 0x1E7Au);
        wr8(m, a5 - 0x1E7Au, (uint8_t)(b & ~(1u << 3)));
        /* 0x001844  bra.b $1852 — skip to rts */
    }

    /* 0x001852  rts */
    r->a[7] = sp + 4u;
    return 0;
}
