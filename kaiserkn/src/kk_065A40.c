/* ROM 0x065A40: clear 25 rows of 26 words (stride 0x80) starting at 0x61C18C, preserving D0-D1/A0-A1. */
#include "kk_auto.h"

int Kk_065A40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0061C18Cu;                                     /* 0x065A44 lea.l $61c18c.l,a0 */
    uint32_t a1 = a0;                                              /* 0x065A4A movea.l a0,a1 */
    uint16_t d1w = 0x0018u;                                        /* 0x065A4C move.w #$18,d1 */

    r->a[7] = sp - 16u;                                            /* 0x065A40 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    do {
        uint16_t d0w = 0x0019u;                                    /* 0x065A50 move.w #$19,d0 */
        do {
            wr16(m, a0, 0u);                                       /* 0x065A54 clr.w (a0)+ */
            a0 += 2u;
            d0w = (uint16_t)(d0w - 1u);                            /* 0x065A56 dbra d0,$65a54 */
        } while (d0w != 0xFFFFu);
        a1 += 0x0080u;                                             /* 0x065A5A adda.w #$80,a1 */
        a0 = a1;                                                   /* 0x065A5E movea.l a1,a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x065A60 dbra d1,$65a50 */
    } while (d1w != 0xFFFFu);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x065A64 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x065A68 rts */
    return 0;
}
