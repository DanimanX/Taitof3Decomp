/* ROM 0x0E9B74: mask interrupts and exchange the callback at A5-0x7FF4. */
#include "bb_auto.h"

int Bb_0E9B74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] - 0x7FF4u;
    uint32_t frame = r->a[6];

    r->sr |= 0x0700u;                             /* 0x0E9B74, 0x0E9B78 NOP */
    wr32(m, frame - 8u, rd32(m, slot));           /* 0x0E9B7A */
    uint32_t callback = rd32(m, frame + 0xCu);    /* 0x0E9B80 */
    wr32(m, slot, callback);
    r->sr = (uint16_t)((r->sr & ~0x0Fu) |
                       (callback & 0x80000000u ? 8u : 0u) |
                       (callback == 0u ? 4u : 0u)); /* 0x0E9B80 MOVE sets NZVC */
    r->a[7] += 4u;                               /* 0x0E9B86 */
    return 0;
}
