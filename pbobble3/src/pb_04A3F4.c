/* ROM 0x04A3F4: register callback A0 at slot D0.w in A5-0x44A and set bit D0&31 in A5-0x45E. */
#include "pb_auto.h"

int Pb_04A3F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    uint32_t a1;
    uint32_t d1;

    r->a[7] = sp - 8u;                                  /* 0x04A3F4 movem.l d1/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    a1 = a5 - 0x044Au;                                  /* 0x04A3F8 lea.l -$44a(a5),a1 */
    wr32(m, (uint32_t)((int32_t)a1 + (int32_t)idx * 4), r->a[0]); /* 0x04A3FC move.l a0,(a1,d0.w*4) */
    d1 = rd32(m, a5 - 0x045Eu);                         /* 0x04A400 move.l -$45e(a5),d1 */
    d1 |= (1u << (r->d[0] & 31u));                      /* 0x04A404 bset d0,d1 */
    wr32(m, a5 - 0x045Eu, d1);                          /* 0x04A406 move.l d1,-$45e(a5) */

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x04A40A movem.l (a7)+,d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                  /* 0x04A40E rts */
    return 0;
}
