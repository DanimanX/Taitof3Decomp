/* ROM 0x006480: zero 10 longs in A5-0x7D84..A5-0x7D60 (0x40027C..0x4002A0). */
#include "bb_auto.h"

int Bb_006480(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x7D84u, 0u);                 /* 0x006480 move.l #0,-$7d84(a5) */
    wr32(m, a5 - 0x7D70u, 0u);                 /* 0x006488 move.l #0,-$7d70(a5) */
    wr32(m, a5 - 0x7D80u, 0u);                 /* 0x006490 move.l #0,-$7d80(a5) */
    wr32(m, a5 - 0x7D6Cu, 0u);                 /* 0x006498 move.l #0,-$7d6c(a5) */
    wr32(m, a5 - 0x7D7Cu, 0u);                 /* 0x0064A0 move.l #0,-$7d7c(a5) */
    wr32(m, a5 - 0x7D68u, 0u);                 /* 0x0064A8 move.l #0,-$7d68(a5) */
    wr32(m, a5 - 0x7D78u, 0u);                 /* 0x0064B0 move.l #0,-$7d78(a5) */
    wr32(m, a5 - 0x7D64u, 0u);                 /* 0x0064B8 move.l #0,-$7d64(a5) */
    wr32(m, a5 - 0x7D74u, 0u);                 /* 0x0064C0 move.l #0,-$7d74(a5) */
    wr32(m, a5 - 0x7D60u, 0u);                 /* 0x0064C8 move.l #0,-$7d60(a5) */
    r->a[7] += 4u;                             /* 0x0064D0 rts */
    return 0;
}
