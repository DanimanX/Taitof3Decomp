/* ROM 0x02E3AC: mask 10-bit angles -0x292E(A5)/-0x292A(A5) and store Q15 sin/cos table */
#include "gl_auto.h"

/* ROM 0x02E438: double signed D0.L (Q14 -> Q15) and saturate +-0x8000 to 0x7FFF / 0x8001 */
static int helper_02E438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)r->d[0] << 1);    /* 0x02E438 asl.l #$1, d0 */
    (void)m;

    r->d[0] = d0;
    if (d0 == 0x00008000u) {                            /* 0x02E43A cmpi.l #$8000, d0 ; beq.b $2e44c */
        /* 0x02E44C (no capture reaches it yet, not counted) */
        r->d[0] = set_word(d0, 0x7FFFu);
        r->a[7] += 4u;
        return 0;
    }
    if (d0 == 0xFFFF8000u) {                            /* 0x02E442 cmpi.l #$ffff8000, d0 ; beq.b $2e452 */
        /* 0x02E452 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(d0, 0x8001u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] += 4u;                                      /* 0x02E44A rts */
    return 0;
}

static int compute_trig_pair(const f3mem_t *m, f3regs_t *r, uint16_t angle,
                             uint32_t sin_addr, uint32_t cos_addr,
                             uint32_t pc_sin, uint32_t pc_sin_scale,
                             uint32_t pc_cos, uint32_t pc_cos_scale)
{
    r->d[0] = set_word(r->d[0], angle);                 /* move.w d7, d0 */
    push_long(m, r, pc_sin);                            /* jsr $a3f6.l */
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    push_long(m, r, pc_sin_scale);                      /* jsr $2e438(pc) */
    helper_02E438(m, r);
    wr16(m, sin_addr, (uint16_t)r->d[0]);               /* move.w d0, sin_off(a5) */

    r->d[0] = set_word(r->d[0], angle);                 /* move.w d7, d0 */
    push_long(m, r, pc_cos);                            /* jsr $a454.l */
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    push_long(m, r, pc_cos_scale);                      /* jsr $2e438(pc) */
    helper_02E438(m, r);
    wr16(m, cos_addr, (uint16_t)r->d[0]);               /* move.w d0, cos_off(a5) */
    return 0;
}

int Gl_02E3AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d7w;

    r->d[2] = set_word(r->d[2], 0x03FFu);               /* 0x02E3AC move.w #$3ff, d2 */
    d0w = rd16(m, a5 - 0x292Eu) & 0x03FFu;              /* 0x02E3B0..0x02E3B8 */
    d1w = rd16(m, a5 - 0x292Au) & 0x03FFu;              /* 0x02E3B4..0x02E3BA */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 - 0x292Eu, d0w);                         /* 0x02E3BC move.w d0, -$292e(a5) */
    wr16(m, a5 - 0x292Au, d1w);                         /* 0x02E3C0 move.w d1, -$292a(a5) */

    d7w = rd16(m, a5 - 0x292Eu);                        /* 0x02E3C4 move.w -$292e(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if (compute_trig_pair(m, r, d7w, a5 - 0x2924u, a5 - 0x2926u,
                          0x0002E3D0u, 0x0002E3D4u,
                          0x0002E3E0u, 0x0002E3E4u) < 0) { /* 0x02E3C8..0x02E3E4 */
        return -1;
    }

    d7w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x292Eu)) & 0x03FFu; /* 0x02E3E8..0x02E3EE */
    r->d[7] = set_word(r->d[7], d7w);
    if (compute_trig_pair(m, r, d7w, a5 - 0x291Cu, a5 - 0x291Eu,
                          0x0002E3FAu, 0x0002E3FEu,
                          0x0002E40Au, 0x0002E40Eu) < 0) { /* 0x02E3F2..0x02E40E */
        return -1;
    }

    d7w = rd16(m, a5 - 0x292Au);                        /* 0x02E412 move.w -$292a(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if (compute_trig_pair(m, r, d7w, a5 - 0x2920u, a5 - 0x2922u,
                          0x0002E41Eu, 0x0002E422u,
                          0x0002E42Eu, 0x0002E432u) < 0) { /* 0x02E416..0x02E432 */
        return -1;
    }

    r->a[7] += 4u;                                      /* 0x02E436 rts */
    return 0;
}
