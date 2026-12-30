/* ROM 0x0058B0: clear sprite/object buffer 0x612000..0x612FFF and reset
 * three pointers at A5-0x650, A5-0x648, A5-0x644. */
#include "pb_auto.h"

int Pb_0058B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 20u;                                 /* 0x0058B0 movem.l d0-d2/a0-a1,-(SP) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00612000u;                                   /* 0x0058B4 lea $612000.l,a0 */
    d0 = 0x03FFu;                                       /* 0x0058BA move.w #$3ff,d0 */
    do {                                                /* 0x0058BE..0x0058C2 */
        wr32(m, a0, 0u);                                /* 0x0058C0 move.l d1,(a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);

    wr32(m, a5 - 0x0650u, 0u);                          /* 0x0058C6..0x0058C8 */
    wr32(m, a5 - 0x0648u, 0u);                          /* 0x0058CC */
    wr32(m, a5 - 0x0644u, 0u);                          /* 0x0058D0 */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0058D4 movem.l (SP)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x0058D8 rts */
    return 0;
}
