/* ROM 0x005886: clear buffer 0x611000..0x611FFF (0x400 longs) and reset A5-0x660 / A5-0x658 / A5-0x654 to 0. */
#include "pb_auto.h"

int Pb_005886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00611000u;
    uint16_t d0_w;

    r->a[7] = sp - 16u;                             /* 0x005886 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    for (d0_w = 0x03FFu; ; d0_w--) {                /* 0x00588A..0x005898 */
        wr32(m, a0, 0u);
        a0 += 4u;
        if (d0_w == 0u) {
            break;
        }
    }

    wr32(m, a5 - 0x0660u, 0u);                      /* 0x00589E move.l d0,-$660(a5) */
    wr32(m, a5 - 0x0658u, 0u);                      /* 0x0058A2 move.l d0,-$658(a5) */
    wr32(m, a5 - 0x0654u, 0u);                      /* 0x0058A6 move.l d0,-$654(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0058AA movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                              /* 0x0058AE rts */
    return 0;
}
