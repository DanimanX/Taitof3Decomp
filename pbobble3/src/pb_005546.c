/* ROM 0x005546: clear a (rows x cols) rectangle of longs in row-stride 0x80 tilemap RAM at SP+8 using (rows-1, cols-1) bytes at SP+4. */
#include "pb_auto.h"

int Pb_005546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0, a1;
    uint16_t rows_m1, cols_m1;
    uint16_t r_cnt, c_cnt;

    push_long(m, r, r->a[6]);                      /* 0x005546 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 24u;                             /* 0x00554A movem.l d0-d3/a0-a1, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    a0 = rd32(m, a6 + 8u);                          /* 0x00554E movea.l $8(a6), a0 */
    a1 = rd32(m, a6 + 12u);                         /* 0x005552 movea.l $c(a6), a1 */
    rows_m1 = (uint16_t)rd8(m, a0++);               /* 0x005556..0x00555A moveq #0,d1 ; move.b (a0)+,d1 */
    cols_m1 = (uint16_t)rd8(m, a0++);               /* 0x005558..0x00555C moveq #0,d2 ; move.b (a0)+,d2 */
    a0 = a1;                                        /* 0x00555E movea.l a1, a0 */

    r_cnt = rows_m1;
    do {                                            /* 0x005564..0x005572 outer row loop */
        a1 = a0;                                    /* 0x005564 movea.l a0, a1 */
        c_cnt = cols_m1;                            /* 0x005566 move.w d3, d2 */
        do {                                        /* 0x005568..0x00556A inner col loop */
            wr32(m, a1, 0u);                        /* 0x005568 move.l d0, (a1)+ */
            a1 += 4u;
        } while (c_cnt-- != 0u);                    /* 0x00556A dbra d2, $5568 */
        a0 += 0x80u;                                /* 0x00556E lea.l $80(a0), a0 */
    } while (r_cnt-- != 0u);                        /* 0x005572 dbra d1, $5564 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x005576 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[7] = a6;                                   /* 0x00557A unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x00557C rts */
    return 0;
}
