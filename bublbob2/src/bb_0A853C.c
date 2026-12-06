/* ROM 0x0A853C: enemy jump-attack decision: increment timer A6+0x57 against
 * 0x0A950C[A6+0x4C+1], roll RNG (0xA014 -> Bb_0E9B1E), check horizontal/vertical
 * alignment with player A3, and either fall back to horizontal step (0x0A7EB6),
 * start special jump (0x0A816E), or start turn-jump (0x0A8AAA + 0x0A84E8). * Fixed (stack check): live CCR in every Line-A frame (0x2700 mask), the
 * 0x0A8ADA bsr return push, and D0 low word for the 0x01C1A6 frame.
 */
#include "bb_auto.h"

/* Condition codes: keep the live CCR in r->sr's low bits (X preserved where
 * the instruction does not touch it) so the Line-A frames store the SR the
 * ROM has at the trap. */
static void cc_nz8(f3regs_t *r, uint8_t v)
{ r->sr = (uint16_t)((r->sr & 0xFFF0u) | (v == 0u ? 4u : (v & 0x80u ? 8u : 0u))); }
static void cc_nz16(f3regs_t *r, uint16_t v)
{ r->sr = (uint16_t)((r->sr & 0xFFF0u) | (v == 0u ? 4u : (v & 0x8000u ? 8u : 0u))); }
static void cc_add8(f3regs_t *r, uint8_t a, uint8_t b)
{
    uint16_t t = (uint16_t)a + b; uint8_t res = (uint8_t)t;
    uint8_t v = (uint8_t)(((a ^ res) & (b ^ res)) >> 7) & 1u;
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x80u ? 8u : 0u)) |
                       (v ? 2u : 0u) | (t > 0xFFu ? 0x11u : 0u));
}
static void cc_add16(f3regs_t *r, uint16_t a, uint16_t b)
{
    uint32_t t = (uint32_t)a + b; uint16_t res = (uint16_t)t;
    uint16_t v = (uint16_t)((((a ^ res) & (b ^ res)) >> 15) & 1u);
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x8000u ? 8u : 0u)) |
                       (v ? 2u : 0u) | (t > 0xFFFFu ? 0x11u : 0u));
}
static void cc_sub16(f3regs_t *r, uint16_t a, uint16_t b)
{
    uint16_t res = (uint16_t)(a - b);
    uint16_t v = (uint16_t)((((a ^ b) & (a ^ res)) >> 15) & 1u);
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x8000u ? 8u : 0u)) |
                       (v ? 2u : 0u) | ((a < b) ? 0x11u : 0u));
}
static void cc_cmp8(f3regs_t *r, uint8_t a, uint8_t b)
{
    uint8_t res = (uint8_t)(a - b);
    uint8_t v = (uint8_t)(((a ^ b) & (a ^ res)) >> 7) & 1u;
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x80u ? 8u : 0u)) |
                       (v ? 2u : 0u) | (a < b ? 1u : 0u));
}
static void cc_cmp16(f3regs_t *r, uint16_t a, uint16_t b)
{
    uint16_t res = (uint16_t)(a - b);
    uint16_t v = (uint16_t)((((a ^ b) & (a ^ res)) >> 15) & 1u);
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x8000u ? 8u : 0u)) |
                       (v ? 2u : 0u) | (a < b ? 1u : 0u));
}
static void cc_neg16(f3regs_t *r, uint16_t v)
{
    uint16_t res = (uint16_t)(0u - v);
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (res == 0u ? 4u : (res & 0x8000u ? 8u : 0u)) |
                       (v == 0x8000u ? 2u : 0u) | (v != 0u ? 0x11u : 0u));
}
static uint16_t trap_sr(const f3regs_t *r) { return (uint16_t)(r->sr | 0x0700u); }

static int h_linea_a014(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t sp0 = r->a[7];
    uint32_t frame_a6;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, trap_sr(r));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000014u;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0E9B1E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);
    r->a[0] = rd32(m, frame_a6 - 4u);
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = sp0;
    r->sr = rd16(m, sp0 - 8u);                  /* rte restores the frame SR */
    return 0;
}

/* ROM 0x01C16C / 0x01C1A6: set enemy vertical jump velocity from 0x01BDAC[+0x4C]. */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a6 = r->a[6];
    uint32_t obj = rd32(m, sp0 + 6u);
    uint16_t arg_w = rd16(m, sp0 + 4u);
    uint16_t idx = rd16(m, obj + 0x4Cu);
    uint32_t vel = rd32(m, 0x0001BDACu + (uint32_t)(int32_t)(int16_t)idx * 4u);
    uint32_t sp1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | arg_w;          /* 0x01C174 move.w $10(a7),d0 */
    r->a[7] = sp0 - 12u;                                /* 0x01C16C movem.l d0-d1/a6,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a6);

    push_long(m, r, obj);                               /* 0x01C184 */
    push_word(m, r, arg_w);                             /* 0x01C186 */
    push_long(m, r, vel);                               /* 0x01C188 */
    /* 0x01C18A bsr.w $1c1a6 */
    push_long(m, r, 0x0001C18Eu);
    sp1 = r->a[7];
    r->a[7] = sp1 - 8u;                                 /* 0x01C1A6 movem.l d0/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);                     /* 0x01C1A6 movem d0 */
    wr32(m, r->a[7] + 4u, obj);                         /* a6 = obj */
    r->a[6] = obj;
    wr8(m, obj + 0x01u, (uint8_t)(rd8(m, obj + 0x01u) | 0x20u)); /* 0x01C1AE */
    wr32(m, obj + 0x40u, vel);                          /* 0x01C1B4 */
    push_long(m, r, obj);                               /* 0x01C1BA */
    push_word(m, r, 2u);                                /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);                       /* 0x01C1C0 jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                      /* 0x01C1C4 */
    wr16(m, obj + 0x48u, rd16(m, obj + 0x0Au));         /* 0x01C1C8 */
    wr8(m, obj + 0x52u, (uint8_t)arg_w);                /* 0x01C1D2 */
    wr8(m, obj + 0x53u, (uint8_t)arg_w);                /* 0x01C1D6 */
    wr16(m, obj + 0x56u, 0u);                           /* 0x01C1DA */
    r->a[7] = sp1 + 4u;                                 /* 0x01C1E0-0x01C1E4 */
    r->a[7] += 10u;                                     /* 0x01C18E adda.w #$a,a7 */

    push_long(m, r, obj);                               /* 0x01C192 */
    push_word(m, r, 2u);                                /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);                       /* 0x01C198 jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                      /* 0x01C19C */

    r->d[0] = sv_d0;                                    /* 0x01C1A0 movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->a[6] = sv_a6;
    r->a[7] = sp0 + 4u;                                 /* 0x01C1A4 rts */
    return 0;
}

/* ROM 0x0A7EB6: move horizontally by D7 or start jump via 0x01C16C. */
static int h_0A7EB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (r->d[7] != 0u) {                                /* 0x0A7EB6-0x0A7EB8 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + r->d[7]); /* 0x0A7EBA */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x10u)); /* 0x0A7EBE */
        if ((rd8(m, a6 + 0x71u) & 0x02u) == 0u) {       /* 0x0A7EC4-0x0A7ECA */
            wr8(m, a6 + 0x72u, 0u);                     /* 0x0A7ECC */
            wr8(m, a6 + 0x73u, 0u);                     /* 0x0A7ED0 */
        }
        r->a[7] += 4u;                                  /* 0x0A7ED4 rts */
        return 0;
    }
    if ((int8_t)rd8(m, a6 + 0x77u) >= 0x20) {           /* 0x0A7ED6-0x0A7EDC */
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x72u) + 1u); /* 0x0A7EDE */
        wr8(m, a6 + 0x72u, c);
        if ((int8_t)c < 3) {                            /* 0x0A7EE2-0x0A7EE8 */
            push_long(m, r, a6);                        /* 0x0A7EEA */
            push_word(m, r, 0u);                        /* 0x0A7EEC */
            push_long(m, r, 0x000A7EF6u);               /* 0x0A7EF0 */
            if (h_01C16C(m, r) < 0)
                return -1;
            r->a[7] += 6u;                              /* 0x0A7EF6 */
            r->a[7] += 4u;                              /* 0x0A7EFA rts */
            return 0;
        }
    }
    wr8(m, a6 + 0x72u, 0u);                             /* 0x0A7EFC */
    push_long(m, r, a6);                                /* 0x0A7F08/0x0A7F26 */
    push_word(m, r, (rd8(m, a6 + 0x03u) & 0x01u) ? 0xFFFFu : 1u); /* 0x0A7F00-0x0A7F28 */
    push_long(m, r, (rd8(m, a6 + 0x03u) & 0x01u) ? 0x000A7F14u : 0x000A7F32u);
    if (h_01C16C(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    if (rd8(m, a6 + 0x65u) & 0x80u)                     /* 0x0A7F18/0x0A7F36 */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u));
    r->a[7] += 4u;                                      /* 0x0A7F24/0x0A7F42 rts */
    return 0;
}

/* ROM 0x0A8AAA: roll RNG (0xA014 -> Bb_0E9B1E) against 0x0A947C[A6+0x77*4+2]. */
static int h_0A8AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t rnd, thr;
    uint16_t idx;

    if (rd8(m, a6 + 0x64u) & 0x10u) {                  /* 0x0A8AAA btst.b #4 */
        r->sr = (uint16_t)(r->sr & ~0x0004u);          /* bit set: Z=0 */
        r->a[7] += 4u;
        return 0;
    }
    r->sr = (uint16_t)((r->sr & ~0x0004u) | 0x0004u);  /* btst/bset #4: Z=1 */
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x10u)); /* bset.b #4 */
    if (h_linea_a014(m, r, 0x000A8ABCu) < 0)
        return -1;
    rnd = (uint8_t)(r->d[0] & 0x3Fu);                   /* 0x0A8ABC andi.b #$3f */
    cc_nz8(r, rnd);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
    push_long(m, r, 0x000A8AC8u);                       /* 0x0A8AC4 bsr.w $a8ada */
    r->a[2] = 0x000A947Cu;                              /* 0x0A8ADA lea */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 2u;             /* 0x0A8AC0 move.w #2,d1 */
    r->a[2] += (uint16_t)r->d[1];                       /* 0x0A8AE0 adda.w d1,a2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u);
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0x0004u);    /* 0x0A8AE2 clr.w d1 */
    idx = rd8(m, a6 + 0x77u);                           /* 0x0A8AE4 move.b */
    cc_nz8(r, idx);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | idx;
    thr = rd8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0A8AE8 */
    cc_nz8(r, thr);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | thr;
    r->a[7] += 4u;                                      /* 0x0A8AEC rts (bsr pop) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | thr;
    cc_cmp8(r, rnd, thr);                               /* 0x0A8AC8 cmp.b */
    if ((int8_t)rnd <= (int8_t)thr) {
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x08u));
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x20u));
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A816E: start special animation/jump from 0x0A8BD8[A6+0x77]. */
static int h_0A816E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a2 = 0x000A8BD8u;                          /* 0x0A8174 */
    uint16_t d0 = rd8(m, a6 + 0x77u);                   /* 0x0A817A-0x0A817C */
    uint32_t a1 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0A8180 */

    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x04u)); /* 0x0A816E */
    r->a[2] = a2;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a6 + 0x04u, rd16(m, a1));                   /* 0x0A8184 */
    wr8(m, a6 + 0x6Eu, rd8(m, a1 + 2u));                /* 0x0A8188 */
    r->a[1] = a1 + 3u;
    wr8(m, a6 + 0x6Fu, 1u);                             /* 0x0A818C */
    wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 0x10u)); /* 0x0A8192 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x10u));         /* 0x0A8198 */
    if (rd8(m, a6 + 0x03u) & 0x01u)                     /* 0x0A819C */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u));      /* 0x0A81A4 */
    else
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x02u));     /* 0x0A81AA */
    if (rd8(m, a6 + 0x77u) != 4u) {                     /* 0x0A81AE-0x0A81B4 */
        push_long(m, r, a6);                            /* 0x0A81B8 */
        push_word(m, r, 0u);                            /* 0x0A81BA */
        push_long(m, r, 0x000A81C4u);                   /* 0x0A81BE */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                  /* 0x0A81C4 */
    }
    r->a[7] += 4u;                                      /* 0x0A81C8 rts */
    return 0;
}

/* ROM 0x0A84E8: initialize turn-jump state A6+0x64 bit 0, A6+0x66=3, A6+0x67=9. */
static int h_0A84E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x01u)); /* 0x0A84E8 */
    wr8(m, a6 + 0x66u, 3u);                             /* 0x0A84EE */
    wr8(m, a6 + 0x67u, 9u);                             /* 0x0A84F4-0x0A84FA */
    r->a[7] += 4u;                                      /* 0x0A8500 rts */
    return 0;
}

int Bb_0A853C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a3 = r->a[3];
    uint16_t d0, d1;
    uint8_t rnd, thr;

    { uint8_t o = rd8(m, a6 + 0x57u);                  /* 0x0A853C addq.b #1 */
      cc_add8(r, o, 1u);
      wr8(m, a6 + 0x57u, (uint8_t)(o + 1u)); }
    r->a[2] = 0x000A950Cu;                              /* 0x0A8540 */
    cc_nz16(r, rd16(m, a6 + 0x4Cu));                    /* 0x0A8546 move.w */
    cc_add16(r, rd16(m, a6 + 0x4Cu), 1u);               /* 0x0A854A addq.w #1 */
    d0 = (uint16_t)(rd16(m, a6 + 0x4Cu) + 1u);
    d0 = rd16(m, r->a[2] + (uint32_t)(int32_t)(int16_t)d0); /* 0x0A854C (scale *1) */
    cc_nz16(r, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    cc_cmp8(r, (uint8_t)d0, rd8(m, a6 + 0x57u));        /* 0x0A8550 cmp.b */
    if ((uint8_t)d0 > rd8(m, a6 + 0x57u))               /* 0x0A8554 bhi */
        goto fallback;

    wr8(m, a6 + 0x57u, 0u);                             /* 0x0A8558 clr.b */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0x0004u);
    if (h_linea_a014(m, r, 0x000A8560u) < 0)            /* 0x0A855C dc.w $a014 */
        return -1;
    rnd = (uint8_t)(r->d[0] & 0x3Fu);                   /* 0x0A8560 andi.b #$3f */
    cc_nz8(r, rnd);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
    thr = rd8(m, a6 + 0x76u);                           /* 0x0A8564 move.b */
    cc_nz8(r, thr);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | thr;
    cc_cmp8(r, rnd, thr);                               /* 0x0A8568 cmp.b */
    if ((int8_t)rnd >= (int8_t)thr)                     /* 0x0A856A bge */
        goto fallback;

    cc_nz16(r, rd16(m, a3 + 0x06u));                    /* 0x0A856C move.w */
    d1 = (uint16_t)(rd16(m, a3 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8570 sub.w */
    cc_sub16(r, rd16(m, a3 + 0x06u), rd16(m, a6 + 0x06u));
    if ((int16_t)d1 < 0)                                /* 0x0A8574 bge */
        d1 = (uint16_t)(0u - d1);                       /* 0x0A8576 neg.w d1 */
    if ((int16_t)rd16(m, a3 + 0x06u) < (int16_t)rd16(m, a6 + 0x06u))
        cc_neg16(r, (uint16_t)(rd16(m, a6 + 0x06u) - rd16(m, a3 + 0x06u)));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d0 = rd8(m, a6 + 0x75u);                            /* 0x0A8578-0x0A857A */
    cc_nz16(r, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    cc_cmp16(r, d1, d0);                                /* 0x0A857E cmp.w */
    if ((int16_t)d1 > (int16_t)d0) {                    /* 0x0A8580 ble */
        push_long(m, r, 0x000A8586u);                   /* 0x0A8582 bsr.w $a7eb6 */
        if (h_0A7EB6(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                  /* 0x0A8586 rts */
        return 0;
    }

    d1 = rd16(m, a3 + 0x0Au);                           /* 0x0A8588 move.w */
    cc_nz16(r, d1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    cc_cmp16(r, d1, rd16(m, a6 + 0x0Au));               /* 0x0A858C cmp.w */
    if ((int16_t)d1 >= (int16_t)rd16(m, a6 + 0x0Au)) {  /* 0x0A8590 blt */
        push_long(m, r, 0x000A8596u);                   /* 0x0A8592 bsr.w $a7eb6 */
        if (h_0A7EB6(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                  /* 0x0A8596 rts */
        return 0;
    }

    cc_cmp8(r, rd8(m, a6 + 0x77u), 5u);                 /* 0x0A8598 cmpi.b #5 */
    if (rd8(m, a6 + 0x77u) == 5u) {                     /* 0x0A859E bne */
        if (h_linea_a014(m, r, 0x000A85A4u) < 0)        /* 0x0A85A0 dc.w $a014 */
            return -1;
        rnd = (uint8_t)(r->d[0] & 0x3Fu);               /* 0x0A85A4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
        if ((int8_t)rnd <= 0x0A)                        /* 0x0A85A8-0x0A85AC bgt */
            return h_0A816E(m, r);                      /* 0x0A85AE bra.w $a816e */
    }

    push_long(m, r, 0x000A85B6u);                       /* 0x0A85B2 bsr.w $a8aaa */
    if (h_0A8AAA(m, r) < 0)
        return -1;
    return h_0A84E8(m, r);                              /* 0x0A85B6 bra.w $a84e8 */

fallback:
    push_long(m, r, 0x000A85BEu);                       /* 0x0A85BA bsr.w $a7eb6 */
    if (h_0A7EB6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0A85BE rts */
    return 0;
}
