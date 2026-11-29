/* ROM 0x1432F8: apply the object's per-frame long velocity at A4+0x1E to the
 * accumulator A4+0x16: decrement the velocity by 0x2000, add it to the
 * accumulator, and when the accumulator goes negative zero both. Does nothing
 * when the velocity is 0 and the accumulator is already 0. */
#include "ea_auto.h"

int Ea_1432F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0, v;

    d0 = rd32(m, a4 + 0x001Eu);                     /* 0x1432F8 move.l 0x1E(a4),d0 */
    if (d0 == 0u) {                                 /* 0x1432FC bne 0x143308 */
        if (rd32(m, a4 + 0x0016u) == 0u) {          /* 0x143300 tst.l ; beq 0x143328 */
            r->d[0] = d0;
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x143308 subi.l #0x2000,0x1E(a4) */
    wr32(m, a4 + 0x001Eu, rd32(m, a4 + 0x001Eu) - 0x2000u);
    /* 0x143310 add.l d0,0x16(a4) */
    v = rd32(m, a4 + 0x0016u) + d0;
    wr32(m, a4 + 0x0016u, v);
    if ((int32_t)v < 0) {                           /* 0x143314 bpl 0x143328 */
        wr32(m, a4 + 0x0016u, 0u);                  /* 0x143318 */
        wr32(m, a4 + 0x001Eu, 0u);                  /* 0x143320 */
    }

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x143328 rts */
    return 0;
}
