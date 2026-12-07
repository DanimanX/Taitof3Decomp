/* ROM 0x02833A: initialize rotating debris/fragment object at A4 and run first tick */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor_u16)
{
    int32_t num = (int32_t)dividend;
    int16_t den = (int16_t)divisor_u16;
    int32_t q, rem;

    if (den == 0) {
        return dividend;
    }
    if (num == INT32_MIN && den == -1) {
        return dividend;
    }
    q = num / den;
    rem = num % den;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

static int probe_tilemap_0_1(const f3mem_t *m, f3regs_t *r,
                             uint32_t scale_off, uint32_t sx_off,
                             uint32_t sy_off, uint32_t vram_base)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);
    uint16_t d0w, d1w, d2w;
    int nz;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - sx_off)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - sy_off))) >> 2) & 0x00FCu);
    r->a[2] = vram_base;

    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    nz = (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u);

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return nz;
}

static int probe_layer(const f3mem_t *m, f3regs_t *r, uint16_t layer)
{
    if (layer == 0u) {
        return probe_tilemap_0_1(m, r, 0x7F34u, 0x46F2u, 0x46F0u, 0x00610000u);
    }
    if (layer == 1u) {
        return probe_tilemap_0_1(m, r, 0x7F32u, 0x44F2u, 0x44F0u, 0x00612000u);
    }
    if (layer == 2u) {
        Gl_025AF6(m, r);
    } else {
        Gl_025B6A(m, r);
    }
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) == 0u) {
        return 0;
    }
    return rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) != 0u;
}

/* ROM 0x02BF90: test active layer slots at A5+0x45CA and emit layer sprite if hit */
static int sub_02BF90(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t layer_head[4]  = { 0x138Eu, 0x1D9Au, 0x27A6u, 0x31B2u };
    static const uint32_t layer_limit[4] = { 0x00409894u, 0x0040A2A0u, 0x0040ACACu, 0x0040B6B8u };
    static const uint32_t layer_cnt[4]   = { 0x1392u, 0x1D9Eu, 0x27AAu, 0x31B6u };
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d3w;
    int16_t d6w;
    uint32_t a2;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    d3w = (uint16_t)(rd16(m, a4 + 2u) & 1u);       /* 0x02BF90..0x02BF94 */
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {            /* 0x02BF98 cmp.w -$7f62(a5),d3 ; bne.w $2c0dc */
        r->a[7] += 4u;
        return 0;
    }
    d0 -= rd32(m, a5 - 0x2968u);                   /* 0x02BFA0 sub.l -$2968(a5),d0 */
    r->d[0] = d0;
    d3w = 0u;                                      /* 0x02BFA4 moveq #$0,d3 */
    r->d[3] = 0u;
    d6w = (int16_t)rd16(m, a5 + 0x45CAu);          /* 0x02BFA6 move.w $45ca(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    if (d6w < 0) {                                 /* 0x02BFAA bmi.w $2c0dc */
        r->a[7] += 4u;
        return 0;
    }
    a2 = a5 + 0x45CCu;                             /* 0x02BFAE lea.l $45cc(a5),a2 */
    r->a[2] = a2;
    for (;;) {
        uint32_t d7 = (uint32_t)(d2 - rd32(m, a2) + 0x0000C000u); /* 0x02BFB2..0x02BFB6 */
        r->d[7] = d7;
        if (d7 < 0x0000C000u) {                    /* 0x02BFBC cmpi.l #$c000,d7 ; bcs.b $2bfd2 */
            uint16_t d7w, d2w;
            int hit;
            uint32_t a1;

            r->a[7] -= 16u;                        /* 0x02BFD2 movem.l d0-d2/a2,-(a7) */
            wr32(m, r->a[7] + 0u, d0);
            wr32(m, r->a[7] + 4u, d1);
            wr32(m, r->a[7] + 8u, d2);
            wr32(m, r->a[7] + 12u, a2);

            d7w = rd16(m, a2 + 6u);                /* 0x02BFD6 move.w $6(a2),d7 */
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w(d0, d7w);             /* 0x02BFDA divs.w d7,d0 */
            r->d[1] = divs_w(d1, d7w);             /* 0x02BFDC divs.w d7,d1 */
            d2w = rd16(m, a2 + 4u);                /* 0x02BFDE move.w $4(a2),d2 */
            r->d[2] = set_word(r->d[2], d2w);

            r->a[7] -= 6u;                         /* 0x02BFE2 movem.w d0-d2,-(a7) */
            wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
            wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
            wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

            push_long(m, r, 0x0002BFECu);          /* 0x02BFE6 jsr ([$2bce4,pc,d2.w*4]) */
            hit = probe_layer(m, r, d2w);
            if (hit) {                             /* 0x02BFEC bne.b $2bff6 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02BFF6 movem.w (a7)+,d0-d2 */
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 6u + 16u;               /* 0x02BFFA lea.l $10(a7),a7 */

                a1 = rd32(m, a5 + layer_head[d2w]); /* 0x02BFFE jmp ([$2c004,pc,d2.w*4]) */
                r->a[1] = a1;
                if (a1 < layer_limit[d2w]) {
                    uint8_t d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d7w);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
                    wr16(m, a5 + layer_cnt[d2w],
                         (uint16_t)(rd16(m, a5 + layer_cnt[d2w]) + 1u));
                    wr16(m, a1, 0u);               /* clr.w (a1)+ */
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[4]); /* move.w d4,(a1)+ */
                    a1 += 2u;
                    wr16(m, a1, d3w);              /* move.w d3,(a1)+ */
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[0]); /* move.w d0,(a1)+ */
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[1]); /* move.w d1,(a1)+ */
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[5]); /* move.w d5,(a1)+ */
                    a1 += 2u;
                    wr32(m, a1, r->a[0]);          /* move.l a0,(a1)+ */
                    a1 += 4u;
                    wr32(m, a1, 0x0003247Cu);      /* move.l #$3247c,(a1)+ */
                    a1 += 4u;
                    r->a[1] = a1;
                    wr32(m, a5 + layer_head[d2w], a1);
                }
                r->a[7] += 4u;                     /* rts */
                return 0;
            }
            r->a[7] += 6u;                         /* 0x02BFEE addq.l #$6,a7 */
            d0 = rd32(m, r->a[7] + 0u);            /* 0x02BFF0 movem.l (a7)+,d0-d2/a2 */
            d1 = rd32(m, r->a[7] + 4u);
            d2 = rd32(m, r->a[7] + 8u);
            a2 = rd32(m, r->a[7] + 12u);
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[2] = a2;
            r->a[7] += 16u;
        }
        d3w = (uint16_t)(d3w + 0x40u);             /* 0x02BFC4 addi.w #$40,d3 */
        r->d[3] = set_word(r->d[3], d3w);
        a2 += 8u;                                  /* 0x02BFC8 addq.l #$8,a2 */
        r->a[2] = a2;
        d6w--;                                     /* 0x02BFCA dbra d6,$2bfb2 */
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        if (d6w == -1) {
            break;
        }
    }
    r->a[7] += 4u;                                 /* 0x02C0DC rts */
    return 0;
}

/* ROM 0x02CE84: push a sprite command record into the -0x199C(A5) list (variant 0x32446) */
static int sub_02CE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);           /* 0x02CE84 movea.l -$199c(a5),a1 */
    int32_t d0, d1;

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                       /* 0x02CE88 cmpa.l #$406b6a,a1 ; bcc.b $2ceb6 */
        r->d[0] = set_word(r->d[0], 0x07FFu);      /* 0x02CEB6 (no capture reaches it yet, not counted) */
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;                             /* 0x02CEC2 rts */
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));  /* 0x02CE90 addq.w #$1,-$1998(a5) */
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)); /* 0x02CE94 sub.l -$2968(a5),d0 */
    d0 >>= 8;                                      /* 0x02CE98 asr.l #$8,d0 */
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)r->d[1] >> 8;                    /* 0x02CE9A asr.l #$8,d1 */
    r->d[1] = (uint32_t)d1;

    wr16(m, a1, 0u);                               /* 0x02CE9C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                               /* 0x02CE9E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02CEA0 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);                     /* 0x02CEA2 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);                     /* 0x02CEA4 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02CEA6 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02CEA8 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                      /* 0x02CEAA move.l #$32446,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);                     /* 0x02CEB0 move.l a1,-$199c(a5) */
    r->a[7] += 4u;                                 /* 0x02CEB4 rts */
    return 0;
}

int Gl_02833A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    int32_t s1, s0;
    uint16_t t0, t1;

    wr32(m, a4 + 0x30u, 0x000C0188u);              /* 0x02833A move.l #$c0188,$30(a4) */
    d0 = rd32(m, a4 + 0x14u);                      /* 0x028342 move.l $14(a4),d0 */
    r->d[1] = 9u;                                  /* 0x028346 moveq #$9,d1 */
    d0 = (uint32_t)((int32_t)d0 << 9);             /* 0x028348 asl.l d1,d0 */
    d0 &= 0x0007FFFFu;                             /* 0x02834A andi.l #$7ffff,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x2Cu, d0);                       /* 0x028350 move.l d0,$2c(a4) */
    wr32(m, a4 + 0x28u, 0x00020000u);              /* 0x028354 move.l #$20000,$28(a4) */
    wr16(m, a4 + 0x20u, 9u);                       /* 0x02835C move.w #$9,$20(a4) */
    wr16(m, a4 + 0x1Cu, 0x0070u);                  /* 0x028362 move.w #$70,$1c(a4) */
    wr32(m, a4, 0x0002836Eu);                      /* 0x028368 move.l #$2836e,(a4) */

    /* 0x02836E: $20(a4) was just set to 9 >= 0 */
    wr16(m, a4 + 0x20u,
         (uint16_t)(rd16(m, a4 + 0x20u) - 1u));    /* 0x028374 subq.w #$1,$20(a4) */

    /* 0x0283AC: $1c(a4) was just set to 0x70, so 0x70 - 1 = 0x6F >= 0 */
    wr16(m, a4 + 0x1Cu,
         (uint16_t)(rd16(m, a4 + 0x1Cu) - 1u));    /* 0x0283AC subq.w #$1,$1c(a4) */
    s1 = (int32_t)rd32(m, a4 + 0x10u);             /* 0x0283B2 move.l $10(a4),d1 */
    s0 = s1 >> 5;                                  /* 0x0283B6..0x0283B8 */
    s1 -= s0;                                      /* 0x0283BA sub.l d0,d1 */
    wr32(m, a4 + 0x10u, (uint32_t)s1);             /* 0x0283BC move.l d1,$10(a4) */
    wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)s1); /* 0x0283C0 add.l d1,$4(a4) */

    s1 = (int32_t)rd32(m, a4 + 0x14u);             /* 0x0283C4 move.l $14(a4),d1 */
    s0 = s1 >> 5;                                  /* 0x0283C8..0x0283CA */
    s1 -= s0;                                      /* 0x0283CC sub.l d0,d1 */
    wr32(m, a4 + 0x14u, (uint32_t)s1);             /* 0x0283CE move.l d1,$14(a4) */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)s1); /* 0x0283D2 add.l d1,$8(a4) */

    s0 = 0x00004800;                               /* 0x0283F4 move.l #$4800,d0 */
    s1 = (int32_t)rd32(m, a4 + 0x28u);             /* 0x0283FA move.l $28(a4),d1 */
    s0 = (s0 - s1) >> 5;                           /* 0x0283FE..0x028400 */
    s1 += s0;                                      /* 0x028402 add.l d0,d1 */
    r->d[0] = (uint32_t)s0;
    r->d[1] = (uint32_t)s1;
    wr32(m, a4 + 0x28u, (uint32_t)s1);             /* 0x028404 move.l d1,$28(a4) */
    wr32(m, a4 + 0x2Cu,
         (rd32(m, a4 + 0x2Cu) + (uint32_t)s1) & 0x0007FFFFu); /* 0x028408..0x02840C */

    r->a[0] = rd32(m, a4 + 0x30u);                 /* 0x028414 movea.l $30(a4),a0 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x2Cu)); /* 0x028418 move.w $2c(a4),d5 */
    r->d[3] = 8u;                                  /* 0x02841C moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x02841E movem.l $4(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x0002842Au);                  /* 0x028424 jsr $2bf90.l */
    if (sub_02BF90(m, r) < 0) {
        return -1;
    }

    r->d[3] = 8u;                                  /* 0x02842A moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x02842C move.l $4(a4),d0 */
    r->d[1] = rd32(m, a4 + 8u);                    /* 0x028430 move.l $8(a4),d1 */
    push_long(m, r, 0x0002843Au);                  /* 0x028434 jsr $2ce84.l */
    if (sub_02CE84(m, r) < 0) {
        return -1;
    }

    t0 = (uint16_t)(r->d[0] + 0x00E8u);            /* 0x02843A addi.w #$e8,d0 */
    r->d[0] = set_word(r->d[0], t0);
    if (t0 > 0x01D0u) {                            /* 0x02843E cmpi.w #$1d0,d0 ; bhi.w $28454 */
        wr32(m, a4, 0xFFFFFFFFu);                  /* 0x028454 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    t1 = (uint16_t)(r->d[1] + 0x0148u);            /* 0x028446 addi.w #$148,d1 */
    r->d[1] = set_word(r->d[1], t1);
    if (t1 > 0x0290u) {                            /* 0x02844A cmpi.w #$290,d1 ; bhi.w $28454 */
        wr32(m, a4, 0xFFFFFFFFu);                  /* 0x028454 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                 /* 0x028452 rts */
    return 0;
}
