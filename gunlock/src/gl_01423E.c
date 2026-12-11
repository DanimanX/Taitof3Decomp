/* ROM 0x01423E: seed three state bytes at A5+0x402334/6/8 with 0x0B and
 * re-arm the A4 handler to 0x014258. */
#include "gl_auto.h"

int Gl_01423E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x01423E move.b #$b,-$5ccc(a5) */
    wr8(m, a5 - 0x5CCCu, 0x0Bu);
    /* 0x014244 move.b #$b,-$5cca(a5) */
    wr8(m, a5 - 0x5CCAu, 0x0Bu);
    /* 0x01424A move.b #$b,-$5cc8(a5) */
    wr8(m, a5 - 0x5CC8u, 0x0Bu);

    /* 0x014250 move.l #$14258,(a4) */
    wr32(m, r->a[4], 0x00014258u);

    /* 0x014256 rts */
    r->a[7] += 4u;
    return 0;
}
