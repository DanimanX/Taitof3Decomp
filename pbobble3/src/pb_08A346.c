/* ROM 0x08A346: compute pairwise 2D AABB collision bitmasks and counts across 128 hitbox slots at A5+0x2418. */
#include "pb_auto.h"

static int cmp2_in_bounds_w(uint16_t val, uint16_t lb, uint16_t ub)
{
    return (uint16_t)(val - lb) <= (uint16_t)(ub - lb);
}

int Pb_08A346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 48u;
    uint32_t a5 = r->a[5];
    uint32_t table = a5 + 0x2418u;
    uint32_t a0;
    uint16_t i;

    r->a[7] = save_sp;                              /* 0x08A346 movem.l d0-d7/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);

    a0 = table;                                     /* 0x08A34A lea.l $2418(a5), a0 */
    for (i = 0u; i < 128u; i++) {                   /* 0x08A34E..0x08A35E */
        wr32(m, a0 + 4u, 0u);                       /* 0x08A352 clr.l $4(a0) */
        wr16(m, a0 + 2u, 0u);                       /* 0x08A356 clr.w $2(a0) */
        a0 += 0x14u;                                /* 0x08A35A lea.l $14(a0), a0 */
    }

    a0 = table;                                     /* 0x08A362 lea.l $2418(a5), a0 */
    for (i = 0u; i < 128u; i++) {                   /* 0x08A366..0x08A40A */
        int16_t d6s = (int16_t)rd16(m, a0);         /* 0x08A36A move.w (a0), d6 */
        if (d6s >= 0) {                             /* 0x08A36C bmi.w $8a406 */
            uint16_t x_lb = rd16(m, a0 + 0x0Cu);    /* 0x08A370 lea.l $c(a0), a2 */
            uint16_t x_ub = rd16(m, a0 + 0x0Eu);
            uint16_t y_lb = rd16(m, a0 + 0x10u);    /* 0x08A374 lea.l $10(a0), a3 */
            uint16_t y_ub = rd16(m, a0 + 0x12u);
            uint16_t d3w = rd16(m, a0 + 2u);        /* 0x08A378 move.w $2(a0), d3 */
            uint32_t d4 = rd32(m, a0 + 4u);         /* 0x08A37C move.l $4(a0), d4 */
            uint32_t d5 = rd32(m, a0 + 8u);         /* 0x08A380 move.l $8(a0), d5 */
            uint32_t a1 = table;                    /* 0x08A384 lea.l $2418(a5), a1 */
            uint16_t j;

            for (j = 0u; j < 128u; j++) {           /* 0x08A38A..0x08A3F8 */
                int16_t id1s = (int16_t)rd16(m, a1); /* 0x08A38E move.w (a1), d0 */
                if (id1s >= 0 && a1 != a0 && ((d5 >> ((uint32_t)(uint16_t)id1s & 31u)) & 1u) != 0u) {
                    uint32_t xv = rd32(m, a1 + 0x0Cu); /* 0x08A39A move.l $c(a1), d0 */
                    uint32_t yv = rd32(m, a1 + 0x10u); /* 0x08A39E move.l $10(a1), d1 */
                    uint16_t x0 = (uint16_t)(xv & 0xFFFFu);
                    uint16_t x1 = (uint16_t)(xv >> 16);
                    uint16_t y0 = (uint16_t)(yv & 0xFFFFu);
                    uint16_t y1 = (uint16_t)(yv >> 16);
                    int hit = 0;

                    if (cmp2_in_bounds_w(x0, x_lb, x_ub) && cmp2_in_bounds_w(y0, y_lb, y_ub)) { /* 0x08A3A2..0x08A3AC */
                        hit = 1;
                    } else if (cmp2_in_bounds_w(x0, x_lb, x_ub) && cmp2_in_bounds_w(y1, y_lb, y_ub)) { /* 0x08A3AE..0x08A3BA */
                        hit = 1;
                    } else if (cmp2_in_bounds_w(x1, x_lb, x_ub) && cmp2_in_bounds_w(y1, y_lb, y_ub)) { /* 0x08A3BC..0x08A3C8 */
                        hit = 1;
                    } else if (cmp2_in_bounds_w(x1, x_lb, x_ub) && cmp2_in_bounds_w(y0, y_lb, y_ub)) { /* 0x08A3CA..0x08A3D6 */
                        hit = 1;
                    }

                    if (hit) {
                        uint16_t d2w = rd16(m, a1); /* 0x08A3D8 move.w (a1), d2 */
                        uint32_t mask1 = rd32(m, a1 + 8u); /* 0x08A3DE move.l $8(a1), d2 */
                        d4 |= (1u << ((uint32_t)d2w & 31u)); /* 0x08A3DA bset.b d2, d4 */
                        d3w = (uint16_t)(d3w + 1u); /* 0x08A3DC addq.w #$1, d3 */
                        if (((mask1 >> ((uint32_t)(uint16_t)d6s & 31u)) & 1u) != 0u) { /* 0x08A3E2..0x08A3E4 */
                            wr32(m, a1 + 4u, rd32(m, a1 + 4u) | (1u << ((uint32_t)(uint16_t)d6s & 31u))); /* 0x08A3E6..0x08A3EC */
                            wr16(m, a1 + 2u, (uint16_t)(rd16(m, a1 + 2u) + 1u)); /* 0x08A3F0 */
                        }
                    }
                }
                a1 += 0x14u;                        /* 0x08A3F4 lea.l $14(a1), a1 */
            }
            wr32(m, a0 + 4u, d4);                   /* 0x08A3FE move.l d4, $4(a0) */
            wr16(m, a0 + 2u, d3w);                  /* 0x08A402 move.w d3, $2(a0) */
        }
        a0 += 0x14u;                                /* 0x08A406 lea.l $14(a0), a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08A40E movem.l (a7)+, d0-d7/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[7] = sp + 4u;                              /* 0x08A412 rts */
    return 0;
}
