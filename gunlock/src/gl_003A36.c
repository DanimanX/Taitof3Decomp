/* ROM 0x003A36: decode bit D3 of previous input D1 and active-low current input D0 into 2-bit state at (A0) (0=released, 1=idle, 2=held, 3=pressed). */
#include "gl_auto.h"

int Gl_003A36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t bit = r->d[3] & 31u;
    uint16_t state = 0u;

    /* 0x003A36 movem.l d0-d2, -(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    if ((d1 & (1u << bit)) != 0u) {             /* 0x003A3C..0x003A40 btst.l d3, d1 ; addq.w #1 */
        state += 1u;
    }
    if ((d0 & (1u << bit)) == 0u) {             /* 0x003A42..0x003A46 btst.l d3, d0 ; addq.w #2 */
        state += 2u;
    }
    wr16(m, r->a[0], state);                    /* 0x003A48 move.w d2, (a0) */

    /* 0x003A4A movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x003A4E rts */
    return 0;
}
