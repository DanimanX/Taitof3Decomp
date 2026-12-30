/* ROM 0x0A636C: clear 1024 bytes (256 longs) at 0x0041CDF0..0x0041D1EF. */
#include "pb_auto.h"

int Pb_0A636C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0w;

    r->a[7] = sp - 8u;                              /* 0x0A636C movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    a0 = 0x0041CDF0u;                               /* 0x0A6370 lea.l $41cdf0.l, a0 */
    d0w = 0x003Fu;                                  /* 0x0A6376 move.w #$3f, d0 */
    do {                                            /* 0x0A637A..0x0A6382 clr.l (a0)+ x4 ; dbra d0 */
        wr32(m, a0 + 0u, 0u);
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
    } while (d0w-- != 0u);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0A6386 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0A638A rts */
    return 0;
}
