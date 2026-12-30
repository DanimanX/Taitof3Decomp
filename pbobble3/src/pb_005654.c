/* ROM 0x005654: zero a (rows+1) x (cols+1) word rectangle at dst (stride 0x80), where header[0..1]=(rows, cols) at SP+4 and dst at SP+8. */
#include "pb_auto.h"

int Pb_005654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, a0, a1;
    uint16_t d1, d2, d3;

    push_long(m, r, r->a[6]);                       /* 0x005654 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 24u;                                 /* 0x005658 movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);

    a0 = rd32(m, a6 + 8u);                          /* 0x00565C movea.l $8(a6), a0 */
    a1 = rd32(m, a6 + 12u);                         /* 0x005660 movea.l $c(a6), a1 */
    d3 = rd8(m, a0);                                /* 0x005664, 0x005668 moveq #0,d3 ; move.b (a0)+,d3 */
    a0 += 1u;
    d1 = rd8(m, a0);                                /* 0x005666, 0x00566A moveq #0,d1 ; move.b (a0)+,d1 */
    a0 += 1u;

    for (;;) {                                      /* 0x00566C..0x00567C */
        d2 = d1;                                    /* 0x00566E move.w d1, d2 */
        a0 = a1;                                    /* 0x005670 movea.l a1, a0 */
        for (;;) {
            wr16(m, a0, 0u);                        /* 0x005672 move.w d0, (a0)+ */
            a0 += 2u;
            d2 = (uint16_t)(d2 - 1u);               /* 0x005674 dbra d2, $5672 */
            if (d2 == 0xFFFFu) {
                break;
            }
        }
        a1 += 0x80u;                                /* 0x005678 lea.l $80(a1), a1 */
        d3 = (uint16_t)(d3 - 1u);                   /* 0x00567C dbra d3, $566e */
        if (d3 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x005680 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;

    r->a[7] = a6;                                   /* 0x005684 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x005686 rts */
    return 0;
}
