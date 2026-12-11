/* ROM 0x0AE67C: initialize ending 3D-object base coords at $8(A4) from camera, project 12-part table 0x0AE6D6..0x0AE7AE, and clear (A4) when linked slot+0x68 > 0x1B50. */
#include "gl_auto.h"

/* Queue projected entry with handler and scale table offset. */
static int queue_proj_entry(const f3mem_t *m, f3regs_t *r, uint32_t ret_2e458,
                            uint32_t tbl_addr, uint32_t handler)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 - 0x291Au) < 0x7F) {
        push_word(m, r, (uint16_t)r->d[3]);
        push_long(m, r, ret_2e458);
        if (Gl_02E458(m, r) < 0)
            return -1;
        if ((int16_t)(uint16_t)r->d[3] < 0) {
            r->a[7] += 2u;
        } else {
            uint16_t d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);
            r->d[6] = set_word(r->d[6], d6w);
            wr16(m, a5 - 0x291Au, d6w);

            uint32_t a1 = rd32(m, a5 - 0x2918u);
            wr16(m, a1, d6w); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;
            wr32(m, a5 - 0x2918u, a1);

            a1 = rd32(m, a5 - 0x2914u);
            wr16(m, a1, 0u); a1 += 2u;
            uint16_t d3w = (uint16_t)r->d[3];
            if (d3w >= 0x0800u) {
                int16_t q = (int16_t)(0x00010000 / (int16_t)d3w);
                r->d[4] = set_word(r->d[4], (uint16_t)(0x0100 - q));
            } else {
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, tbl_addr + d3w);
            }
            wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;
            uint16_t z = rd16(m, r->a[7]);
            r->a[7] += 2u;
            wr16(m, a1, z); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;
            wr32(m, a1, r->a[0]); a1 += 4u;
            wr32(m, a1, handler); a1 += 4u;
            r->a[1] = a1;
            wr32(m, a5 - 0x2914u, a1);
            r->a[7] += 4u;
            return 0;
        }
    }

    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[2] = set_word(r->d[2], 0x07FFu);
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

int Gl_0AE67C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2;
    uint16_t d0w, d1w, d2w;

    wr32(m, a4 + 4u, 0x000AE69Eu);                      /* 0x0AE67C move.l #$ae69e, $4(a4) */
    d0w = (uint16_t)(rd16(m, a5 - 0x2968u) + 0x0120u);  /* 0x0AE684..0x0AE694 */
    d1w = (uint16_t)(rd16(m, a5 - 0x2964u) + 0x0120u);  /* 0x0AE688..0x0AE690 */
    d2w = rd16(m, a5 - 0x2960u);                        /* 0x0AE68C move.w -$2960(a5), d2 */
    wr16(m, a4 + 8u, d0w);                              /* 0x0AE698 movem.w d0-d2, $8(a4) */
    wr16(m, a4 + 10u, d1w);
    wr16(m, a4 + 12u, d2w);

    a2 = 0x000AE6D6u;                                   /* 0x0AE69E lea.l $ae6d6.l, a2 */
    while (a2 < 0x000AE7AEu) {                          /* 0x0AE6BA..0x0AE6C0 cmpa.l #$ae7ae, a2 ; bcs */
        uint32_t target;
        r->d[0] = (uint32_t)(int32_t)(int16_t)(rd16(m, a4 + 8u) + rd16(m, a2 + 0u));  /* 0x0AE6A4..0x0AE6AA */
        r->d[1] = (uint32_t)(int32_t)(int16_t)(rd16(m, a4 + 10u) + rd16(m, a2 + 2u)); /* 0x0AE6AC */
        r->d[2] = (uint32_t)(int32_t)(int16_t)(rd16(m, a4 + 12u) + rd16(m, a2 + 4u)); /* 0x0AE6AE */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 6u));  /* 0x0AE6B0 move.w (a2)+, d3 */
        r->d[5] = set_word(r->d[5], rd16(m, a2 + 8u));  /* 0x0AE6B2 move.w (a2)+, d5 */
        r->a[0] = rd32(m, a2 + 10u);                    /* 0x0AE6B4 movea.l (a2)+, a0 */
        target = rd32(m, a2 + 14u);                     /* 0x0AE6B6 movea.l (a2)+, a1 */
        a2 += 18u;
        r->a[1] = target;
        r->a[2] = a2;
        push_long(m, r, 0x000AE6BAu);                   /* 0x0AE6B8 jsr (a1) */
        if (target == 0x0002E59Cu) {
            if (queue_proj_entry(m, r, 0x0002E5ACu, 0x0002EE74u, 0x00032686u) < 0) return -1;
        } else if (target == 0x0002E68Cu) {
            if (queue_proj_entry(m, r, 0x0002E69Cu, 0x0002EE74u, 0x0003247Cu) < 0) return -1;
        } else if (target == 0x0002E704u) {
            if (queue_proj_entry(m, r, 0x0002E714u, 0x0002EE74u, 0x0003257Eu) < 0) return -1;
        } else {
            return -1;
        }
    }

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) > 0x00001B50u) { /* 0x0AE6C2..0x0AE6CE cmpi.l #$1b50, ([$14,a4],$68) ; bhi */
        wr16(m, a4, 0u);                                /* 0x0AE6D2 clr.w (a4) */
    }
    r->a[7] += 4u;                                      /* 0x0AE6D0/0x0AE6D4 rts */
    return 0;
}
