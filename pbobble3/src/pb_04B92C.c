/* ROM 0x04B92C: compute scaled zoom offset (((D0 - 0x10000) * D2') << 6) / D0 with low word XOR 0x3F. */
#include "pb_auto.h"

int Pb_04B92C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d3 = d0;                                   /* 0x04B930 move.l d0, d3 */
    uint32_t d2;

    r->a[7] = sp - 12u;                                 /* 0x04B92C movem.l d1-d3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);

    if (d3 == 0u) {
        return -1;
    }
    d0 -= 0x00010000u;                                  /* 0x04B932 subi.l #$10000, d0 */
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)(r->d[1] << 2))); /* 0x04B938..0x04B93A */
    d0 = (d0 * d2) << 6;                                /* 0x04B93C..0x04B940 mulu.l d2, d0 ; asl.l #$6, d0 */
    d0 /= d3;                                           /* 0x04B942 divu.l d3, d0 */
    r->d[0] = set_word(d0, (uint16_t)(d0 ^ 0x003Fu));   /* 0x04B946 eori.w #$3f, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x04B94A movem.l (a7)+, d1-d3 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x04B94E rts */
    return 0;
}
