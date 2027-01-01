/* ROM 0x0011C8: TRAP #6 tail; index event payload at A4+0x20+(D1.w+(D3.w<<2)) into saved D0 slot on stack, restore D0-D7/A0-A6, and RTE. */
#include "pb_auto.h"

int Pb_0011C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d3w = (uint16_t)((uint16_t)r->d[3] << 2); /* 0x0011C8 asl.w #$2, d3 */
    uint16_t d1w = (uint16_t)((uint16_t)r->d[1] + d3w); /* 0x0011CA add.w d3, d1 */
    uint32_t addr = r->a[4] + 0x20u + (uint32_t)(int32_t)(int16_t)d1w;
    uint32_t exc_sp = sp + 60u;
    uint32_t i;

    wr32(m, sp, rd32(m, addr));                     /* 0x0011CC move.l $20(a4, d1.w), (a7) */

    for (i = 0u; i < 8u; i++) {                     /* 0x0011D0 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, sp + i * 4u);
    }
    for (i = 0u; i < 7u; i++) {
        r->a[i] = rd32(m, sp + 32u + i * 4u);
    }
    r->sr = rd16(m, exc_sp);                        /* 0x0011D4 rte */
    r->pc = rd32(m, exc_sp + 2u);
    r->a[7] = exc_sp + 8u;
    return 0;
}
