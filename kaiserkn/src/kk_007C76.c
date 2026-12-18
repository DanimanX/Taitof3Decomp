/* ROM 0x007C76: initialize playfield/palette tables in GFX RAM (0x61E0C0, 0x61E200, 0x61E020) from ROM. */
#include "kk_auto.h"

int Kk_007C76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00007D98u;                                     /* 0x007C76 lea.l $7d98(pc),a0 */
    uint32_t a1 = 0x0061E0C0u;                                     /* 0x007C7A lea.l $61e0c0.l,a1 */
    uint32_t d1 = 0u;
    int16_t d0, d2;

    for (d0 = 9; d0 >= 0; d0--) {                                  /* 0x007C80..0x007C8C */
        a0 -= 4u;                                                  /* 0x007C82 move.l -(a0),d1 */
        d1 = rd32(m, a0);
        for (d2 = 7; d2 >= 0; d2--) {                              /* 0x007C84..0x007C88 */
            wr32(m, a1, d1);                                       /* 0x007C86 move.l d1,(a1)+ */
            a1 += 4u;
        }
    }

    a0 = 0x00009542u;                                              /* 0x007C90 lea.l $9542(pc),a0 */
    a1 = 0x0061E200u;                                              /* 0x007C94 lea.l $61e200.l,a1 */
    for (d0 = 0x17; d0 >= 0; d0--) {                               /* 0x007C9A..0x007C9E */
        wr32(m, a1, rd32(m, a0));                                  /* 0x007C9C move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
    }

    a0 = 0x000095A2u;                                              /* 0x007CA2 lea.l $95a2(pc),a0 */
    a1 = 0x0061E020u;                                              /* 0x007CA6 lea.l $61e020.l,a1 */
    for (d0 = 7; d0 >= 0; d0--) {                                  /* 0x007CAC..0x007CB0 */
        wr32(m, a1, rd32(m, a0));                                  /* 0x007CAE move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
    }

    r->d[0] = 0x0000FFFFu;
    r->d[1] = d1;
    r->d[2] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x007CB4 rts */
    return 0;
}
