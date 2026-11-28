/* ROM 0x0A86A8: check the ground edge and select the actor's movement script. */
#include "ea_auto.h"

static inline int16_t sig(uint32_t v) { return (int16_t)(uint16_t)v; }

static inline uint16_t w16(const f3mem_t *m, uint32_t base, uint32_t off)
{
    return rd16(m, base + off);
}

/* CMP2.w: the branch's BCS means "outside" the SIGNED, inclusive bounds
 * {lo.w, hi.w} read at the operand (same rule as src/enemy/obj_119BBE.c). */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}

/* ---- callee 0x0BD8A4 (entry with D3 = 0) ------------------------------ */
/* Tile map A5+0x98C probe, then the object list at 0x41B81C; D0.w = hit
 * value (0x8000 when out of range) and A0 = hit record (0xBD5AE default). */
static uint16_t h_bd8a4(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD8AA */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD8AC */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD8B2 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD8B4 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD8BA */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD8C0 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD8C2 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x98Cu);                          /* 0BD8C8 */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BD8F6 (a0,d4.w*2) */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BD8FA neg.w */
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0 + (uint32_t)(2 * sig(d4) - 2)));         /* 0BD8FC adda.w -2(a0,d4.w*2) */
    a0 -= 4u;                                           /* 0BD900 subq.w #4,a0 */
    goto scan;

oob:
    d0 = 0x8000u;                                       /* 0BD896 */
    a0 = 0xBD5AEu;                                      /* 0BD89A */
    goto objects;                                       /* 0BD8A0 bra.w $bd90c */
scan:
    a0 += 4u;                                           /* 0BD902 */
    while (sig(d1) < sig(rd16(m, a0)))                   /* 0BD904 blt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BD90A adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BD90C */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BD916/0BD91C bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BD920 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BD922 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) < sig(w16(m, a1, 0x26u))          /* 0BD930 bge */
                && sig(d1) >= sig(w16(m, a1, 0x26u))) {      /* 0BD936 blt */
                d0 = w16(m, a1, 0x26u);                      /* 0BD93C */
                a0 = a1 + 0x2Cu;                             /* 0BD940 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BD944 */
                && sig(d0) < sig(w16(m, a1, 0x36u))                /* 0BD94C */
                && sig(d1) >= sig(w16(m, a1, 0x36u))) {            /* 0BD952 */
                d0 = w16(m, a1, 0x36u);                            /* 0BD958 */
                a0 = a1 + 0x3Cu;                                   /* 0BD95C */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BD960 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BD964 movem + rts */
    return d0;
}

/* ---- callee 0x0BD9C8 (entry with D3 = 0) ------------------------------ */
/* Same walk on the A5+0x990 map, mirrored comparisons; 0x7FFF default. */
static uint16_t h_bd9c8(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD9CE */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD9D0 */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD9D6 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD9D8 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD9DE */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD9E4 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD9E6 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x990u);                          /* 0BD9EC */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BDA1A */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BDA1E neg.w */
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0 + (uint32_t)(2 * sig(d4) - 2)));         /* 0BDA20 adda.w -2(a0,d4.w*2) */
    a0 -= 4u;                                           /* 0BDA24 */
    goto scan;

oob:
    d0 = 0x7FFFu;                                       /* 0BD9BC */
    a0 = 0xBD5AEu;                                      /* 0BD9C0 */
    goto objects;                                       /* 0BD9C6 bra.b $bda30 */
scan:
    a0 += 4u;                                           /* 0BDA26 */
    while (sig(d1) > sig(rd16(m, a0)))                   /* 0BDA28 bgt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BDA2C move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BDA2E adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BDA30 */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BDA3A/0BDA40 bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BDA44 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BDA46 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) > sig(w16(m, a1, 0x24u))          /* 0BDA54 ble */
                && sig(d1) <= sig(w16(m, a1, 0x24u))) {      /* 0BDA5A bgt */
                d0 = w16(m, a1, 0x24u);                      /* 0BDA60 */
                a0 = a1 + 0x2Cu;                             /* 0BDA64 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BDA68 */
                && sig(d0) > sig(w16(m, a1, 0x34u))                /* 0BDA70 */
                && sig(d1) <= sig(w16(m, a1, 0x34u))) {            /* 0BDA76 */
                d0 = w16(m, a1, 0x34u);                            /* 0BDA7C */
                a0 = a1 + 0x3Cu;                                   /* 0BDA80 */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BDA84 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BDA88 movem + rts */
    return d0;
}

/* .w op on a data register: only the low word changes. */
static uint32_t wadd(uint32_t reg, uint32_t v)
{
    return set_word(reg, (uint16_t)(reg + v));
}

/* ext.l Dn: the low word, sign extended. */
static uint32_t sext16(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(uint16_t)v;
}

/* asr.w #n on the low word. */
static uint32_t asr16(uint32_t reg, unsigned n)
{
    return set_word(reg, (uint16_t)((int16_t)(uint16_t)reg >> n));
}

/* cmp2.w bounds at addr: carry (bcs) means "outside". */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}
/* 0x0BD9F2: ground probe.  D1.w is indexed against the A5+0x99A/0x99E grid
 * width and D0.w against A5+0x998/0x99C, then the map base long at A5+0x988
 * selects the row list.  Returns D0.w = the surface value and A0 = the map
 * record; out of the grid it is D0.w = 0x7FFF, A0 = 0x0BD5AE.  D2-D4/A1-A2
 * are saved, and the A0 object list at 0x41B81C can override both. */
static void ea_probe(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint16_t x = (uint16_t)r->d[0];
    uint32_t d4 = set_word(r->d[4], (uint16_t)r->d[1]);   /* 0x0BD9FA move.w d1,d4 */
    uint32_t a0, a1, a2;
    uint16_t n;
    uint16_t cnt;

    r->a[7] -= 4u;                                        /* the jsr */
    wr32(m, r->a[7], ret);
    r->a[7] -= 20u;                                       /* 0x0BD9F2 movem.l */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    /* 0x0BD9FA..0x0BDA06: depth index, two rows per unit */
    d4 = wadd(d4, (uint32_t)(0u - rd16(m, a5 + 0x99Au)));  /* sub.w $99a(a5),d4 */
    d4 = asr16(d4, 1);
    a0 = 0x000BD5AEu;
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Eu)) {            /* bcc 0x0BD9BC */
        r->d[0] = set_word(r->d[0], 0x7FFFu);
    } else {
        d4 = set_word(d4, (uint16_t)r->d[0]);               /* 0x0BDA08 move.w d0,d4 */
        d4 = wadd(d4, (uint32_t)(0u - rd16(m, a5 + 0x998u))); /* sub.w $998(a5),d4 */
        d4 = asr16(d4, 2);                                  /* asr.w #2 */
        if ((uint16_t)d4 >= rd16(m, a5 + 0x99Cu)) {          /* bcc 0x0BD9BC */
            r->d[0] = set_word(r->d[0], 0x7FFFu);
        } else {
            /* 0x0BDA1A walk: the row table gives a word index, negated, and the
             * word it addresses is the offset of the row's cell list.  Both
             * indexed operands use brief extension word 0x4200/0x42FE: index
             * D4.w sign-extended with SCALE 2. */
            a0 = rd32(m, a5 + 0x988u);
            d4 = set_word(d4, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2)));
            d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));      /* neg.w d4 */
            /* 0x0BDA20 adda.w -$2(a0,d4.w*2),a0 adds the word it reads there */
            a0 = a0 + sext16(rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2) - 2u));
            a0 -= 4u;                                              /* 0x0BDA24 subq.w #4,a0 */
            do {
                a0 += 4u;                                          /* 0x0BDA26 addq.w #4,a0 */
            } while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0)); /* cmp.w (a0),d1 ; bgt */
            r->d[0] = set_word(r->d[0], rd16(m, a0));              /* move.w (a0)+,d0 */
            a0 += 2u;
            a0 = a0 + sext16(rd16(m, a0));                         /* adda.w (a0),a0 */
        }
    }

    /* 0x0BDA30..0x0BDAD8: the D3 = 0xFF entry, so the record list at 0x41B81C
     * is scanned with the "swap the two windows" body at 0x0BDA8E. */
    a2 = 0x0041B81Cu;
    cnt = rd16(m, 0x0041B818u);                            /* 0x0BDA8E move.w $41b818.l,d3 */
    if ((cnt & 0x8000u) == 0u) {                           /* bmi 0x0BDADA */
        for (;;) {
            a1 = rd32(m, a2);                              /* 0x0BDA96 movea.l (a2)+,a1 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0u                     /* tst.l $24(a1) */
                && !cmp2_out_w(m, a1 + 0x24u, x)
                && (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a1 + 0x2Cu)
                && (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x2Cu)) {
                r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x2Cu));
                a0 = a1 + 0x24u;
            }
            if (!cmp2_out_w(m, a1 + 0x34u, x)
                && (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a1 + 0x3Cu)
                && (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x3Cu)) {
                r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x3Cu));
                a0 = a1 + 0x34u;
            }
            n = (uint16_t)(cnt - 1u);                      /* 0x0BDAD6 dbra d3 */
            if (n == 0xFFFFu)
                break;
            cnt = n;
        }
    }

    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 0u);                       /* 0x0BDADA movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                        /* movem + the rts */
}

/* ---- 0x00456E / 0x004590: hand (x, y-0x28..y-2) to the 0x0BDB38 / 0x0BDD0E
 * range lookup, then pop the answer key into D0.w and the answer record
 * pointer (the two remaining pushed words) into A0. */
static void h_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x00456E */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004572 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x004578 subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00457C subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x00457E */
    push_word(m, r, lo);                           /* 0x004580 */
    push_word(m, r, x);                            /* 0x004582 */
    push_long(m, r, 0x00458Au);                    /* 0x004584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x00458E rts */
    r->a[7] += 4u;
}

static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004590 */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004594 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x00459A subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00459E subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x0045A0 */
    push_word(m, r, lo);                           /* 0x0045A2 */
    push_word(m, r, x);                            /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                    /* 0x0045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
    r->a[7] += 4u;
}

/* ---- 0x004466: refresh the actor's ground box.  Probe 8 units above the
 * actor, store the surface at A4+0xBE and the hit record's four words at
 * A4+0xC0..0xC6, then walk A4+0x4A by +0x18000 / -0x10000 (long) until it
 * reaches the surface, and widen the A4+0xC0 / A4+0xC2 limits with the
 * 0x0BDB38 / 0x0BDD0E answers around the new position. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x004466 move.w $46(a4),d0 ; 0x00446A move.w $4a(a4),d1 ;
     * 0x00446E addi.w #$0,d0 ; 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u));
    /* 0x004476 jsr $bd9f2 */
    ea_probe(m, r, 0x00447Cu);
    /* 0x00447C move.w d0,$be(a4) ; 0x004480..0x004490 the record words */
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));
    /* 0x004496 cmp.w $4a(a4),d0 ; beq ; blt -> down, else up */
    if ((int16_t)(uint16_t)r->d[0] != (int16_t)rd16(m, a4 + 0x4Au)) {
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    /* 0x0044B0 movem.l d0,-(a7) ; 0x0044B4 bsr.w $456e */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0044B8u);
    h_456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    /* 0x0044C2 bsr.w $4590 */
    push_long(m, r, 0x0044C6u);
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x004856: copy the +0x70..+0x8A box to the sprite block at *(A4+4) and add
 * the +0x46/+0x4A origin. Entered by jsr, so it pops its own return address. */
static void Sub_004856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1;

    d0 = rd32(m, a4 + 0x04u);                    /* 0x004856 move.l $4(a4),d0 */
    if (d0 == 0u) {                              /* 0x00485A beq.w $48F4 */
        r->d[0] = d0;
        r->a[7] += 4u;                           /* 0x0048F4 rts */
        return;
    }
    a0 = d0;                                     /* 0x00485E movea.l d0,a0 */

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0) {   /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x004876 */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));    /* 0x00487C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Cu)); /* 0x004880 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x004866 */
        d0 = wset(d0, rd16(m, a4 + 0x0070u));    /* 0x00486C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Au)); /* 0x004870 */
    }

    wr16(m, a0 + 0x0u, (uint16_t)d0);            /* 0x004884 move.w d0,(a0) */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x004886/0x00488A */
    wr16(m, a0 + 0x2u, (uint16_t)d0);
    d0 = wset(d0, rd16(m, a4 + 0x0074u));        /* 0x00488E */
    wr16(m, a0 + 0x4u, (uint16_t)d0);            /* 0x004892 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x004896/0x00489A */
    wr16(m, a0 + 0x6u, (uint16_t)d0);
    wr16(m, a0 + 0x8u, (uint16_t)d1);            /* 0x00489E */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0080u))); /* 0x0048A2/0x0048A6 */
    wr16(m, a0 + 0xAu, (uint16_t)d1);
    d0 = wset(d0, rd16(m, a4 + 0x007Eu));        /* 0x0048AA */
    wr16(m, a0 + 0xCu, (uint16_t)d0);            /* 0x0048AE */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0082u))); /* 0x0048B2/0x0048B6 */
    wr16(m, a0 + 0xEu, (uint16_t)d0);
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au)); /* 0x0048BA */

    d0 = wset(d0, (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u)));
    d1 = wset(d1, (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u)));
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                      /* 0x0048EE move.b #1,$13(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0048F4 rts */
}

/* 0x0A832A: refresh the surface and check the actor's facing edge. */
static int at_edge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    push_long(m, r, 0x0A832Eu);
    h_4466(m, r);
    int reverse = rd16(m, a4 + 0xACu) != 0;
    uint16_t x = rd16(m, a4 + 0x46u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + (reverse ? 0xC6u : 0xC4u)));
    uint16_t point = x + (reverse ? 6 : -6);
    int16_t edge = (int16_t)rd16(m, a4 + (reverse ? 0xC2u : 0xC0u));
    int hit = reverse ? (int16_t)point >= edge : (int16_t)point <= edge;
    r->d[0] = set_word(r->d[0], hit ? 0xFFFFu : 0u);
    r->a[7] += 4u;
    return hit;
}

/* 0x0A865C: roll the stage's movement probability. */
static int take_step(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0A8662u);
    Ea_001338(m, r);
    uint16_t roll = r->d[0] & 0x7Fu;
    int16_t index = (int16_t)rd16(m, r->a[5] - 0x60CAu);
    int16_t chance = (int16_t)rd16(m, 0x0A8680u + (uint32_t)(2 * index));
    r->d[1] = set_word(r->d[1], chance);
    r->d[0] = set_word(r->d[0], chance >= (int16_t)roll ? 0xFFFFu : 0u);
    r->a[7] += 4u;
    return (uint16_t)r->d[0] != 0;
}

/* 0x004512, 0x004540: query the gap at an offset from the actor. */
static void measure_gap(const f3mem_t *m, f3regs_t *r, int reverse)
{
    uint32_t a4 = r->a[4];
    push_movem(m, r, 0x000Cu);
    uint32_t old_d0 = r->d[0], old_d1 = r->d[1];
    r->d[0] = set_word(old_d1, rd16(m, a4 + 0x4Au) - 1u + old_d1);
    r->d[1] = set_word(old_d0, rd16(m, a4 + 0x46u) + old_d0);
    push_long(m, r, reverse ? 0x00455Eu : 0x004530u);
    push_movem(m, r, 0x061Cu);
    if (reverse)
        h_bd9c8(m, r->a[5], r->d[0], r->d[1], &r->a[0]);
    else
        h_bd8a4(m, r->a[5], r->d[0], r->d[1], &r->a[0]);
    r->a[7] += 24u;
    r->d[0] = set_word(r->d[0], (rd16(m, r->a[0] + 2u) - rd16(m, r->a[0])) & 0x7FFFu);
    r->a[7] += 12u;
}

/* 0x003FF4: queue the actor's draw entry and update its sprite box. */
static void queue_draw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if (!rd16(m, a4 + 0xB4u)) {
        uint32_t graphic = rd32(m, a4 + 8u);
        r->a[1] = graphic;
        uint16_t height = (rd16(m, graphic) + 1u) << 4;
        uint16_t half_width = (rd16(m, graphic + 2u) + 1u) << 3;
        r->d[3] = set_word(r->d[3], height);
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u) -
                           rd16(m, a5 + 0x1BC4u) - half_width);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u) -
                           rd16(m, a5 + 0x1BC6u) - height);
        uint16_t bank = rd16(m, a4 + 0x4Eu) & 7u;
        r->d[2] = set_word(r->d[2], bank);
        uint32_t count = a5 + 0x1CF0u + 2u * bank;
        r->a[2] = count;
        if (rd16(m, count)) {                      /* 0x00403C */
            wr16(m, count, rd16(m, count) - 1u);
            uint32_t head = a5 + 0x1D00u + 4u * bank;
            uint32_t end = rd32(m, head);
            wr16(m, end - 2u, 0);
            wr16(m, end - 4u, rd16(m, a4 + 0xACu));
            wr16(m, end - 6u, rd16(m, a4 + 0x96u));
            wr16(m, end - 8u, r->d[1]);
            wr16(m, end - 10u, r->d[0]);
            wr16(m, end - 12u, 0);
            wr16(m, end - 14u, 0);
            wr32(m, end - 18u, graphic);
            r->a[2] = end - 18u;
            r->d[2] = head;
            wr32(m, head, r->a[2]);
        }
        push_long(m, r, 0x00406Eu);
        Sub_004856(m, r);
    }
    r->a[7] += 4u;
}

/* 0x003FDE: dispatch through the object's step and draw slots. */
static int finish_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t target = rd32(m, a4 + 0x14u);
    if (target == 0x003FE4u)
        target = rd32(m, a4 + 0x18u);
    switch (target) {
    case 0x003FEAu:
        push_long(m, r, 0x003FEEu);
        queue_draw(m, r);
        r->a[6] = 0x003FBEu;                      /* 0x003FB6 */
        wr32(m, a4, r->a[6]);
        r->a[7] += 4u;
        return 0;
    case 0x003FF0u: return Ea_003FF0(m, r);
    case 0x0A8A7Au: return Ea_0A8A7A(m, r);
    case 0x0A8BA4u: return Ea_0A8BA4(m, r);
    default: return -1;
    }
}

static void select_script(const f3mem_t *m, f3regs_t *r, uint32_t script)
{
    uint32_t a4 = r->a[4];
    wr32(m, a4 + 0x1Cu, script);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0);
}

int Ea_0A86A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], flags = a4 + 0x5Eu;

    /* 0x0A86A8: test whether the current direction reaches an edge. */
    push_long(m, r, 0x0A86ACu);
    if (!at_edge(m, r))
        goto clear;

    int reverse = rd16(m, a4 + 0xACu) != 0;
    if ((uint16_t)r->d[1] != 0xFFFFu) {             /* 0x0A86B8 */
        int step = (rd8(m, flags + 1u) & 8u) != 0;
        if (!step) {
            push_long(m, r, 0x0A86C2u);
            step = take_step(m, r);
        }
        if (step) {
            wr8(m, flags + 1u, rd8(m, flags + 1u) | 8u);
            r->d[1] = set_word(r->d[1], 1u);
            r->d[0] = set_word(r->d[0], reverse ? 16u : 0xFFF0u);
            push_long(m, r, reverse ? 0x0A86DEu : 0x0A86E8u);
            measure_gap(m, r, reverse);
            if ((int16_t)r->d[0] < 4)
                return finish_step(m, r);
        }
        if (rd16(m, r->a[5] - 0x60CAu)) {           /* 0x0A86EE */
            select_script(m, r, 0x0A8EFCu);
            return finish_step(m, r);
        }
    } else {                                       /* 0x0A870A */
        r->d[0] = set_word(r->d[0], 0);
        push_long(m, r, reverse ? 0x0A871Cu : 0x0A8726u);
        measure_gap(m, r, reverse);
        if ((int16_t)r->d[0] < 4)
            goto clear;
        r->d[0] = reverse ? 7u : 6u;
        r->d[1] = reverse ? 6u : 7u;
        /* 0x0A873A, 0x0A8740: the extension words select D0 and D1 as offsets. */
        wr8(m, flags, rd8(m, flags) | (0x80u >> r->d[0]));
        if (rd8(m, flags) & (0x80u >> r->d[1])) {
            select_script(m, r, 0x0A8E62u);
            return finish_step(m, r);
        }
    }
    select_script(m, r, 0x0A8DC0u);                 /* 0x0A8748 */

clear:                                             /* 0x0A875C */
    wr8(m, flags + 1u, rd8(m, flags + 1u) & 0xF7u);
    return finish_step(m, r);
}
