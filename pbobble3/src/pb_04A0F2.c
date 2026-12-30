/* ROM 0x04A0F2: test pairwise AABB overlaps across the 128-slot collider table at A5+0x23A4 and record hit bitmasks. */
#include "pb_auto.h"

static int cmp2_w(const f3mem_t *m, uint32_t bounds_addr, uint16_t val)
{
    uint16_t lo = rd16(m, bounds_addr + 0u);
    uint16_t hi = rd16(m, bounds_addr + 2u);
    return (uint16_t)(val - lo) <= (uint16_t)(hi - lo);
}

int Pb_04A0F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 48u;
    uint32_t a5 = r->a[5];
    uint32_t base = a5 + 0x23A4u;
    uint32_t a0, a1;
    uint16_t outer;

    r->a[7] = save_sp;                              /* 0x04A0F2 movem.l d0-d7/a0-a3, -(a7) */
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

    a0 = base;                                      /* 0x04A0F6..0x04A10A */
    for (outer = 0x7Fu; outer != 0xFFFFu; outer--) {
        wr32(m, a0 + 4u, 0u);
        wr16(m, a0 + 2u, 0u);
        a0 += 0x14u;
    }

    a0 = base;                                      /* 0x04A10E */
    for (outer = 0x7Fu; outer != 0xFFFFu; outer--) {
        uint16_t d6w = rd16(m, a0);                 /* 0x04A116 move.w (a0), d6 */
        if ((int16_t)d6w >= 0) {                    /* 0x04A118 bmi.w $4a1b2 */
            uint32_t a2 = a0 + 0x0Cu;               /* 0x04A11C */
            uint32_t a3 = a0 + 0x10u;               /* 0x04A120 */
            uint16_t d3w = rd16(m, a0 + 2u);        /* 0x04A124 */
            uint32_t d4 = rd32(m, a0 + 4u);         /* 0x04A128 */
            uint32_t d5 = rd32(m, a0 + 8u);         /* 0x04A12C */
            uint16_t inner;

            a1 = base;                              /* 0x04A130 */
            for (inner = 0x7Fu; inner != 0xFFFFu; inner--) {
                uint16_t d0w = rd16(m, a1);         /* 0x04A13A */
                if ((int16_t)d0w >= 0 && a0 != a1 && (d5 & (1u << (d0w & 31u))) != 0u) { /* 0x04A13C..0x04A144 */
                    uint32_t d0 = rd32(m, a1 + 0x0Cu); /* 0x04A146 */
                    uint32_t d1 = rd32(m, a1 + 0x10u); /* 0x04A14A */
                    int hit = 0;

                    if (cmp2_w(m, a2, (uint16_t)d0) && cmp2_w(m, a3, (uint16_t)d1)) { /* 0x04A14E..0x04A158 */
                        hit = 1;
                    } else {
                        d1 = (d1 >> 16) | (d1 << 16); /* 0x04A15A swap d1 */
                        if (cmp2_w(m, a2, (uint16_t)d0) && cmp2_w(m, a3, (uint16_t)d1)) { /* 0x04A15C..0x04A166 */
                            hit = 1;
                        } else {
                            d0 = (d0 >> 16) | (d0 << 16); /* 0x04A168 swap d0 */
                            if (cmp2_w(m, a2, (uint16_t)d0) && cmp2_w(m, a3, (uint16_t)d1)) { /* 0x04A16A..0x04A174 */
                                hit = 1;
                            } else {
                                d1 = (d1 >> 16) | (d1 << 16); /* 0x04A176 swap d1 */
                                if (cmp2_w(m, a2, (uint16_t)d0) && cmp2_w(m, a3, (uint16_t)d1)) { /* 0x04A178..0x04A182 */
                                    hit = 1;
                                }
                            }
                        }
                    }

                    if (hit) {
                        uint16_t d2w = rd16(m, a1); /* 0x04A184 */
                        d4 |= (1u << (d2w & 31u));  /* 0x04A186 bset d2, d4 */
                        d3w = (uint16_t)(d3w + 1u); /* 0x04A188 addq.w #$1, d3 */
                        if ((rd32(m, a1 + 8u) & (1u << (d6w & 31u))) != 0u) { /* 0x04A18A..0x04A190 */
                            wr32(m, a1 + 4u, rd32(m, a1 + 4u) | (1u << (d6w & 31u))); /* 0x04A192..0x04A198 */
                            wr16(m, a1 + 2u, (uint16_t)(rd16(m, a1 + 2u) + 1u)); /* 0x04A19C */
                        }
                    }
                }
                a1 += 0x14u;                        /* 0x04A1A0 */
            }
            wr32(m, a0 + 4u, d4);                   /* 0x04A1AA */
            wr16(m, a0 + 2u, d3w);                  /* 0x04A1AE */
        }
        a0 += 0x14u;                                /* 0x04A1B2 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A1BA movem.l (a7)+, d0-d7/a0-a3 */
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
    r->a[7] = sp + 4u;                              /* 0x04A1BE rts */
    return 0;
}
