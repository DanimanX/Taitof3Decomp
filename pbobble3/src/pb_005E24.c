/* ROM 0x005E24: clear a 28x39 word rectangle (stride 0x80) at 0x61CE82. */
#include "pb_auto.h"

int Pb_005E24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0, d1;
    uint32_t d2;

    r->a[7] = sp - 16u;                                 /* 0x005E24 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    a0 = 0x0061CE82u;                                   /* 0x005E28 lea.l $61ce82.l,a0 */
    d0 = 0x001Bu;                                       /* 0x005E2E move.w #$1b,d0 */
    do {                                                /* 0x005E32..0x005E44 */
        d1 = 0x0026u;                                   /* 0x005E32 move.w #$26,d1 */
        d2 = a0;                                        /* 0x005E36 move.l a0,d2 */
        do {                                            /* 0x005E38..0x005E3A */
            wr16(m, a0, 0u);                            /* 0x005E38 clr.w (a0)+ */
            a0 += 2u;
            d1 = (uint16_t)(d1 - 1u);                   /* 0x005E3A dbra d1,$5e38 */
        } while (d1 != 0xFFFFu);
        a0 = d2 + 0x80u;                                /* 0x005E3E-0x005E40 movea.l d2,a0 ; lea.l $80(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                       /* 0x005E44 dbra d0,$5e32 */
    } while (d0 != 0xFFFFu);

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x005E48 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                  /* 0x005E4C rts */
    return 0;
}
