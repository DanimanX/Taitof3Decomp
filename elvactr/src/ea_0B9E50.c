/* ROM 0x0B9E50: arm the "selection" object: clear the latch word at A5-0x60B6,
 * reset the counters at A4+0x4E/54/58/60/64, then install the state pointer
 * from the 56-entry table at 0x0B9E92 indexed by the word at A4+0x5C and point
 * A4+0x20 at the local block A4+0x34. */
#include "ea_auto.h"

int Ea_0B9E50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0];
    int32_t idx;

    wr16(m, a5 - 0x60B6u, 0xFFFFu);                    /* 0x0B9E50 */
    wr16(m, a4 + 0x0064u, 0u);                         /* 0x0B9E56 */
    wr16(m, a4 + 0x004Eu, 3u);                         /* 0x0B9E5C */
    wr16(m, a4 + 0x0054u, 9u);                         /* 0x0B9E62 */
    wr16(m, a4 + 0x0060u, 1u);                         /* 0x0B9E68 */
    wr16(m, a4 + 0x0058u, 0u);                         /* 0x0B9E6E */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x005Cu);   /* 0x0B9E74 */
    idx = (int32_t)(int16_t)(uint16_t)d0;              /* d0.w, sign-extended */
    /* 0x0B9E78 move.l $b9e92(pc,d0.w*4),d0 : long table at 0x0B9E92 */
    d0 = rd32(m, 0x0B9E92u + (uint32_t)(idx * 4));
    r->d[0] = d0;

    wr32(m, a4 + 0x001Cu, d0);                         /* 0x0B9E80 */
    a0 = a4 + 0x0034u;                                 /* 0x0B9E84 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x0B9E88 */
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x0B9E8C clr.w $44(a4) */

    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0B9E90 rts */
    return 0;
}
