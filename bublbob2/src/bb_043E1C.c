/* ROM 0x043E1C: special bubble tick state 0 (shot flight and transition to floating state 1). */
#include "bb_auto.h"

int Bb_043E1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;

    if (!(rd8(m, a6 + 1u) & 2u)) {                                       /* 0x043E1C-0x043E22 */
        uint8_t cnt = rd8(m, a5 + 0x402u + (uint32_t)d7_off);            /* 0x043E24 */
        uint8_t next = (uint8_t)(cnt - 1u);                              /* 0x043E2A subq.b #1,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | next;
        if (cnt != 0u) {                                                 /* 0x043E2C bcs */
            uint16_t d0w = (uint16_t)next * 6u;                          /* 0x043E34-0x043E38 */
            uint16_t d1w = rd8(m, a5 + 0x403u + (uint32_t)d7_off);       /* 0x043E3C-0x043E3E */
            uint16_t quot = (uint16_t)((uint32_t)d0w / d1w);             /* 0x043E44 divu.w d1,d0 */
            uint32_t d0l, d0_col, d1_col;
            uint32_t sv_a4, sv_a6;

            wr8(m, a5 + 0x402u + (uint32_t)d7_off, next);                /* 0x043E2E */
            r->d[1] = d1w;
            wr16(m, a6 + 4u, rd16(m, 0x042EECu + (int32_t)(int16_t)quot * 2)); /* 0x043E46 */
            d0l = rd32(m, a6 + 0x2Cu);                                   /* 0x043E4E move.l $2c(a6),d0 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0l);                    /* 0x043E52 */
            sv_a4 = r->a[4]; sv_a6 = r->a[6];                            /* 0x043E56 movem.l a4/a6,-(a7) */
            wr32(m, r->a[7] - 8u, sv_a4);
            wr32(m, r->a[7] - 4u, sv_a6);
            r->a[7] -= 8u;
            d0_col = (uint16_t)((int16_t)rd16(m, a6 + 6u) >> 3);         /* 0x0433CC-0x0433D0 */
            d1_col = (uint16_t)((int16_t)rd16(m, a6 + 0x1Au) >> 3);      /* 0x0433D2-0x0433D6 */
            r->d[0] = (d0l & 0xFFFF0000u) | (uint16_t)d0_col;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1_col;
            push_long(m, r, 0x043E5Eu);                                  /* 0x043E5A bsr.w 0x0433CC */
            Bb_0433CC_scan(m, r, (d1_col & 0x8000u) != 0u);
            r->a[4] = sv_a4; r->a[6] = sv_a6;                            /* 0x043E5E movem.l (a7)+,a4/a6 */
            r->a[7] += 8u;
            r->a[7] += 4u;                                               /* 0x043E62 -> 0x043FCE rts */
            return 0;
        }
    }
    wr8(m, a6 + 0x2Bu, 1u);                                              /* 0x043E66 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);                            /* 0x043E6C */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);                            /* 0x043E72 */
    wr16(m, a6 + 0x16u, 4u);                                             /* 0x043E78 */
    r->a[0] = rd32(m, a6 + 0x30u);                                       /* 0x043E7E */
    {
        uint16_t d0w = (uint16_t)((rd16(m, a5 + 0x3D2u + d7_off) << 2) +
                                  rd16(m, r->a[0] + 0x6Eu));             /* 0x043E82-0x043E8A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr32(m, a6 + 0x38u, rd32(m, 0x043D84u + (int32_t)(int16_t)d0w * 4)); /* 0x043E8E */
    }
    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x043E96 */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                                        /* 0x043E9C */
    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x043EA2 */
    push_long(m, r, a6);                                                 /* 0x043EA8 */
    push_long(m, r, 0x043EAEu);                                          /* 0x043EAA */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x043EAE */
    if (rd8(m, a6 + 3u) & 0x20u) {                                       /* 0x043EB2-0x043EB8 */
        wr8(m, a5 + 0x1FEu, (uint8_t)(rd8(m, a5 + 0x1FEu) - 1u));        /* 0x043ECE */
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) - 1u));    /* 0x043ED2 */
        wr8(m, a6, 0u);                                                  /* 0x043ED6 */
    } else {
        push_long(m, r, 0x043EC0u);                                      /* 0x043EBC bsr.w 0x04322E */
        if (Bb_04322E(m, r) < 0)
            return -1;
        push_long(m, r, a6);                                             /* 0x043EC0 */
        push_long(m, r, 0x043EC6u);                                      /* 0x043EC2 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                                   /* 0x043EC6 */
    }
    r->a[7] += 4u;                                                       /* 0x043EDA / 0x043FCE rts */
    return 0;
}
