/* ROM 0x0076E8: clear tilemap via Pb_005830, populate 7x32x4 tile grid at 0x61C008, and draw prompt at 0x316DC. */
#include "pb_auto.h"

int Pb_0076E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t d0 = 0u, d1 = 0u, d2, d3, d4, d5, d6;
    uint32_t a0 = 0u;
    int rc;

    r->a[7] = save_sp;                          /* 0x0076E8 movem.l d2-d6, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);

    push_long(m, r, 0x000076F2u);               /* 0x0076EC jsr $5830.l */
    rc = Pb_005830(m, r);
    if (rc < 0) return rc;

    d2 = 0u;                                    /* 0x0076F2 moveq #$0, d2 */
    d6 = 0x20u;                                 /* 0x0076F4 moveq #$20, d6 */
    for (d4 = 0u; (int32_t)d4 < 7; d4++) {      /* 0x0076F6..0x00773E */
        for (d5 = 0u; (int32_t)d5 < 0x20; d5++) { /* 0x0076F8..0x007736 */
            for (d3 = 0u; (int32_t)d3 < 4; d3++) { /* 0x0076FA..0x007722 */
                d1 = 9u;                        /* 0x0076FC moveq #$9, d1 */
                d0 = (d6 << 9) + d2;            /* 0x0076FE..0x007702 */
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0066u); /* 0x007704 addi.w #$66, d0 */
                a0 = d3 + (d4 << 2);            /* 0x007708..0x00770A */
                d1 = a0 << 7;                   /* 0x00770E..0x007710 */
                a0 = d1;                        /* 0x007712 movea.l d1, a0 */
                wr16(m, 0x0061C008u + a0 + (d5 << 1), (uint16_t)d0); /* 0x007714 */
            }
            d2++;                               /* 0x007724 addq.l #$1, d2 */
            d0 = 0x0Fu;                         /* 0x007726 moveq #$f, d0 */
            if ((int32_t)d2 >= (int32_t)d0) {   /* 0x007728..0x00772A */
                d6++;                           /* 0x00772C addq.l #$1, d6 */
                d2 = 0u;                        /* 0x00772E moveq #$0, d2 */
            }
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_word(m, r, 0x0005u);                   /* 0x007740 move.w #$5, -(a7) */
    push_long(m, r, 0x0061CD10u);               /* 0x007744 pea.l $61cd10.l */
    push_long(m, r, 0x000316DCu);               /* 0x00774A pea.l $316dc.l */
    push_long(m, r, 0x00007756u);               /* 0x007750 jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x007756 lea.l $a(a7), a7 */

    r->d[2] = rd32(m, save_sp + 0u);            /* 0x00775A movem.l (a7)+, d2-d6 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                          /* 0x00775E rts */
    return 0;
}
