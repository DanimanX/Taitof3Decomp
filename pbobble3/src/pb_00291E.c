/* ROM 0x00291E: clear 16 bytes at 0x600030 and 0x608030 in sprite RAM. */
#include "pb_auto.h"

int Pb_00291E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a0 = 0x00600040u;                      /* 0x002922 lea.l $600040.l, a0 */
    uint32_t a1 = 0x00608040u;                      /* 0x002928 lea.l $608040.l, a1 */
    uint16_t d4 = 0u;                               /* 0x002936 move.w #$0, d4 */

    r->a[7] = save_sp;                              /* 0x00291E movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);

    do {                                            /* 0x00293A..0x002942 */
        a0 -= 16u;                                  /* 0x00293A movem.l d0-d3, -(a0) */
        wr32(m, a0 + 0u, 0u);
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);

        a1 -= 16u;                                  /* 0x00293E movem.l d0-d3, -(a1) */
        wr32(m, a1 + 0u, 0u);
        wr32(m, a1 + 4u, 0u);
        wr32(m, a1 + 8u, 0u);
        wr32(m, a1 + 12u, 0u);

        d4 = (uint16_t)(d4 - 1u);                   /* 0x002942 dbra d4, $293a */
    } while (d4 != 0xFFFFu);

    /* 0x002946 movem.l (a7)+, d0-d4/a0-a1 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x00294A rts */
    return 0;
}
