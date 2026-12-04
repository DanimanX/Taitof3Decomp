/* ROM 0x0E9B60: mask interrupts and exchange the callback at A5-0x7FF0. */
#include "bb_auto.h"

int Bb_0E9B60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] - 0x7FF0u;
    uint32_t frame = r->a[6];

    r->sr |= 0x0700u;                             /* 0x0E9B60, 0x0E9B64 NOP */
    wr32(m, frame - 8u, rd32(m, slot));           /* 0x0E9B66 */
    uint32_t callback = rd32(m, frame + 0xCu);    /* 0x0E9B6C */
    wr32(m, slot, callback);
    r->sr = (uint16_t)((r->sr & ~0x0Fu) |
                       (callback & 0x80000000u ? 8u : 0u) |
                       (callback == 0u ? 4u : 0u)); /* 0x0E9B6C MOVE sets NZVC */
    r->a[7] += 4u;                               /* 0x0E9B72 */
    return 0;
}
