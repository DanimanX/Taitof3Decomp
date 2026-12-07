/* ROM 0x027E88: update collectible/powerup object at A4 (movement, aiming, rendering, pickup) */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor_u16)
{
    int32_t num = (int32_t)dividend;
    int16_t den = (int16_t)divisor_u16;
    int32_t q, rem;

    if (den == 0 || (num == INT32_MIN && den == -1)) {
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
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 22u;

                a1 = rd32(m, a5 + layer_head[d2w]);
                r->a[1] = a1;
                if (a1 < layer_limit[d2w]) {
                    uint8_t d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d7w);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
                    wr16(m, a5 + layer_cnt[d2w],
                         (uint16_t)(rd16(m, a5 + layer_cnt[d2w]) + 1u));
                    wr16(m, a1, 0u);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[4]);
                    a1 += 2u;
                    wr16(m, a1, d3w);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[0]);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[1]);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[5]);
                    a1 += 2u;
                    wr32(m, a1, r->a[0]);
                    a1 += 4u;
                    wr32(m, a1, 0x0003247Cu);
                    a1 += 4u;
                    r->a[1] = a1;
                    wr32(m, a5 + layer_head[d2w], a1);
                }
                r->a[7] += 4u;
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

/* ROM 0x0295A8: push scaled sprite command record into -0x2918/-0x2914(A5) list */
static int sub_0295A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d6w = (int16_t)rd16(m, a5 - 0x291Au);  /* 0x0295A8 move.w -$291a(a5),d6 */
    int32_t d2, d0, d1;
    uint16_t d2w;
    uint32_t a1;
    uint8_t d4b;

    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    if (d6w >= 0x007F) {                           /* 0x0295AC..0x0295B0 cmpi.w #$7f,d6 ; bge.b $295fa */
        goto overflow;
    }
    d2 = (int32_t)r->d[2] >> 8;                    /* 0x0295B2 asr.l #$8,d2 */
    d2w = (uint16_t)((uint16_t)d2 + 0x0100u);      /* 0x0295B4 addi.w #$100,d2 */
    r->d[2] = set_word((uint32_t)d2, d2w);
    if ((int16_t)d2w <= 0) {                       /* 0x0295B8..0x0295BA bmi.b / beq.b $295fa */
        goto overflow;
    }
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8; /* 0x0295BC..0x0295C0 */
    d1 = (int32_t)r->d[1] >> 8;                    /* 0x0295C2 asr.l #$8,d1 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;

    d6w = (int16_t)(d6w + 1);                      /* 0x0295C4 addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    wr16(m, a5 - 0x291Au, (uint16_t)d6w);          /* 0x0295C6 move.w d6,-$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                    /* 0x0295CA movea.l -$2918(a5),a1 */
    wr16(m, a1, (uint16_t)d6w);                    /* 0x0295CE move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d2w);                              /* 0x0295D0 move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                     /* 0x0295D2 move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                    /* 0x0295D6 movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                               /* 0x0295DA clr.w (a1)+ */
    a1 += 2u;
    d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0295DC move.b $5896(pc,d2.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x0295E2 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x0295E4 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);                     /* 0x0295E6 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);                     /* 0x0295E8 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x0295EA move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x0295EC move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                      /* 0x0295EE move.l #$3247c,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                     /* 0x0295F4 move.l a1,-$2914(a5) */
    r->a[7] += 4u;                                 /* 0x0295F8 rts */
    return 0;

overflow:
    r->d[0] = set_word(r->d[0], 0x07FFu);          /* 0x0295FA (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], 0x07FFu);
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x5556u));
    r->a[7] += 4u;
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
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));  /* 0x02CE90 addq.w #$1,-$1998(a5) */
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8; /* 0x02CE94..0x02CE98 */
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

/* ROM 0x02CD04: push a sprite command record into the -0x199C(A5) list (variant 0x32652) */
static int sub_02CD04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);
    int32_t d0, d1;

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                       /* 0x02CD08 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)r->d[1] >> 8;
    r->d[1] = (uint32_t)d1;

    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, 0x00032652u);
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02817E: emit display entry via 0x02CD04 */
static int sub_02817E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[3] = set_word(r->d[3], 0x00E2u);          /* 0x02817E move.w #$e2,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x028182 move.l $4(a4),d0 */
    r->d[1] = rd32(m, a4 + 8u);                    /* 0x028186 move.l $8(a4),d1 */
    r->a[0] = 0x000C0566u;                         /* 0x02818A lea.l $c0566.l,a0 */
    if (rd16(m, 0x000FFFFEu) != 1u) {              /* 0x028190 cmpi.w #$1,$ffffe.l ; beq.b $281a0 */
        r->a[0] = 0x000C0560u;                     /* 0x02819A lea.l $c0560.l,a0 */
    }
    return sub_02CD04(m, r);                       /* 0x0281A0 jmp $2cd04.l */
}

/* ROM 0x03A8F0: pick nearest active player slot */
static int sub_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flg = rd8(m, a5 - 0x34EEu);
    uint16_t d4w;

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | flg;
    if (flg == 0u || (flg & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((flg & 1u) == 0u) {                        /* 0x03A8FC (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                 /* 0x03A902 (no capture reaches it yet, not counted) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    d4w = (uint16_t)r->d[1];
    r->d[4] = set_word(r->d[4], d4w);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= d4w) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], d4w);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
    return 0;
}

static int trig_lookup(const f3mem_t *m, f3regs_t *r, uint32_t tbl_base)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);

    r->a[0] = tbl_base;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl_base + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02808E: aim at nearest active player and store velocity in A4+0x20/A4+0x24 */
static int sub_02808E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    int32_t d2, d3, d0, d1;

    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    push_long(m, r, 0x0002809Au);
    sub_03A8F0(m, r);

    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    a1 = r->a[1];
    d2 = (int32_t)rd32(m, a1 + 8u);
    d3 = (int32_t)rd32(m, a1 + 0x0Cu);

    if (d3 >= 0x00006000) {
        d3 = 0x00006000;
    }
    if (d3 <= -0x00006000) {
        d3 = -0x00006000;
    }
    d2 -= (int32_t)rd32(m, a5 - 0x2968u);
    if (d2 >= 0x00003000) {
        d2 = 0x00003000;
    }
    if (d2 <= -0x00003000) {
        d2 = -0x00003000;
    }
    d2 += (int32_t)rd32(m, a5 - 0x2968u);
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;

    push_long(m, r, 0x000280ECu);
    Gl_00AFA4(m, r);

    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);
    push_long(m, r, 0x000280F4u);
    trig_lookup(m, r, 0x00009F76u);
    d0 = (int32_t)r->d[0] >> 5;
    d1 = d0 >> 2;
    d0 -= d1;
    wr32(m, a4 + 0x20u, (uint32_t)d0);

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    push_long(m, r, 0x00028108u);
    trig_lookup(m, r, 0x00009EF6u);
    d0 = (int32_t)r->d[0] >> 5;
    d1 = d0 >> 2;
    d0 -= d1;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x24u, (uint32_t)d0);
    r->a[7] += 4u;
    return 0;
}

int Gl_027E88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int32_t d0, d1, d2, d3;
    int16_t t1c;
    uint16_t u0, u1;

    if (rd32(m, a4 + 0x0Cu) == 0u) {               /* 0x027E88..0x027E8C tst.l $c(a4) ; bne.w $27ede */
        r->d[0] = rd32(m, a4 + 4u);                /* 0x027E90 movem.l $4(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 8u);
        push_long(m, r, 0x00027E9Cu);              /* 0x027E96 jsr $259c2.l */
        Gl_0259C2(m, r);
        if ((uint16_t)r->d[0] != 0u) {             /* 0x027E9C (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    t1c = (int16_t)rd16(m, a4 + 0x1Cu);            /* 0x027EDE tst.w $1c(a4) */
    if (t1c >= 0) {                                /* 0x027EE2 bmi.b $27ef8 */
        uint16_t d0w = (uint16_t)(t1c - 1);        /* 0x027EE4..0x027EE8 */
        wr16(m, a4 + 0x1Cu, d0w);                  /* 0x027EEA move.w d0,$1c(a4) */
        d0w &= 7u;                                 /* 0x027EEE andi.w #$7,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                           /* 0x027EF2 bne.b $27ef8 */
            push_long(m, r, 0x00027EF8u);          /* 0x027EF4 jsr $2808e(pc) */
            sub_02808E(m, r);
        }
    }

    d1 = (int32_t)rd32(m, a4 + 0x10u);             /* 0x027EF8 move.l $10(a4),d1 */
    d0 = ((int32_t)rd32(m, a4 + 0x20u) - d1) >> 6; /* 0x027EFC..0x027F02 */
    d1 += d0;                                      /* 0x027F04 add.l d0,d1 */
    wr32(m, a4 + 0x10u, (uint32_t)d1);             /* 0x027F06 move.l d1,$10(a4) */

    d1 = (int32_t)rd32(m, a4 + 0x14u);             /* 0x027F0A move.l $14(a4),d1 */
    d0 = ((int32_t)rd32(m, a4 + 0x24u) - d1) >> 6; /* 0x027F0E..0x027F14 */
    d1 += d0;                                      /* 0x027F16 add.l d0,d1 */
    wr32(m, a4 + 0x14u, (uint32_t)d1);             /* 0x027F18 move.l d1,$14(a4) */

    d2 = (int32_t)rd32(m, a4 + 0x0Cu);             /* 0x027F1C move.l $c(a4),d2 */
    r->d[2] = (uint32_t)d2;
    if (d2 != 0) {                                 /* 0x027F20 beq.b $27f48 */
        d2 = (d2 >> 8) + 0x00000100;               /* 0x027F22..0x027F24 */
        r->d[2] = (uint32_t)d2;
        d0 = (int32_t)((uint32_t)rd32(m, a4 + 0x10u) << 8); /* 0x027F2A..0x027F2E */
        if (d2 != 0) {
            d0 /= d2;                              /* 0x027F30 divs.l d2,d0 */
        }
        wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)d0); /* 0x027F34 add.l d0,$4(a4) */

        d0 = (int32_t)((uint32_t)rd32(m, a4 + 0x14u) << 8); /* 0x027F38..0x027F3C */
        if (d2 != 0) {
            d0 /= d2;                              /* 0x027F3E divs.l d2,d0 */
        }
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)d0); /* 0x027F42 add.l d0,$8(a4) */
    } else {
        d0 = (int32_t)rd32(m, a4 + 0x10u);         /* 0x027F48 move.l $10(a4),d0 */
        wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)d0); /* 0x027F4C add.l d0,$4(a4) */
        d0 = (int32_t)rd32(m, a4 + 0x14u);         /* 0x027F50 move.l $14(a4),d0 */
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)d0); /* 0x027F54 add.l d0,$8(a4) */
    }

    d0 = 0x00004800;                               /* 0x027F58 move.l #$4800,d0 */
    d1 = (int32_t)rd32(m, a4 + 0x28u);             /* 0x027F5E move.l $28(a4),d1 */
    d0 = (d0 - d1) >> 5;                           /* 0x027F62..0x027F64 */
    d1 += d0;                                      /* 0x027F66 add.l d0,d1 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x28u, (uint32_t)d1);             /* 0x027F68 move.l d1,$28(a4) */
    wr32(m, a4 + 0x2Cu,
         (rd32(m, a4 + 0x2Cu) + (uint32_t)d1) & 0x0007FFFFu); /* 0x027F6C..0x027F70 */

    r->a[0] = rd32(m, a4 + 0x30u);                 /* 0x027F78 movea.l $30(a4),a0 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x2Cu)); /* 0x027F7C move.w $2c(a4),d5 */
    r->d[3] = 8u;                                  /* 0x027F80 moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x027F82 movem.l $4(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x00027F8Eu);                  /* 0x027F88 jsr $2bf90.l */
    sub_02BF90(m, r);

    if (rd32(m, a4 + 0x0Cu) != 0u) {               /* 0x027F8E..0x027F92 tst.l $c(a4) ; beq.b $27fc4 */
        d0 = (int32_t)rd32(m, a4 + 4u);            /* 0x027F94 movem.l $4(a4),d0-d2 */
        d1 = (int32_t)rd32(m, a4 + 8u);
        d2 = (int32_t)rd32(m, a4 + 0x0Cu);
        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
        d3 = d2 >> 4;                              /* 0x027F9A..0x027F9C */
        d2 -= d3;                                  /* 0x027F9E sub.l d3,d2 */
        d3 = d2 + 0x00000200;                      /* 0x027FA0..0x027FA2 */
        r->d[2] = (uint32_t)d2;
        r->d[3] = (uint32_t)d3;
        if ((uint32_t)d3 <= 0x00000400u) {         /* 0x027FA8..0x027FAE cmpi.l #$400,d3 ; bhi.b $27fb6 */
            wr32(m, a4 + 0x0Cu, 0u);               /* 0x027FB0 clr.l $c(a4) */
            goto ground_emit;
        }
        wr32(m, a4 + 0x0Cu, (uint32_t)d2);         /* 0x027FB6 move.l d2,$c(a4) */
        r->d[3] = 8u;                              /* 0x027FBA moveq #$8,d3 */
        push_long(m, r, 0x00027FC2u);              /* 0x027FBC jsr $295a8.l */
        sub_0295A8(m, r);
        goto bounds_check;
    }

ground_emit:
    r->d[3] = 8u;                                  /* 0x027FC4 moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x027FC6 move.l $4(a4),d0 */
    r->d[1] = rd32(m, a4 + 8u);                    /* 0x027FCA move.l $8(a4),d1 */
    push_long(m, r, 0x00027FD4u);                  /* 0x027FCE jsr $2ce84.l */
    sub_02CE84(m, r);
    if ((int8_t)rd8(m, a5 - 0x5CE5u) < 0) {        /* 0x027FD4..0x027FD8 tst.b -$5ce5(a5) ; bpl.b $27fde */
        push_long(m, r, 0x00027FDEu);              /* 0x027FDA jsr $2817e(pc) */
        sub_02817E(m, r);
    }

bounds_check:
    u0 = (uint16_t)(r->d[0] + 0x00E8u);            /* 0x027FDE addi.w #$e8,d0 */
    r->d[0] = set_word(r->d[0], u0);
    if (u0 > 0x01D0u) {                            /* 0x027FE2 cmpi.w #$1d0,d0 ; bhi.w $28086 */
        wr32(m, a4, 0xFFFFFFFFu);                  /* 0x028086 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    u1 = (uint16_t)(r->d[1] + 0x0148u);            /* 0x027FEA addi.w #$148,d1 */
    r->d[1] = set_word(r->d[1], u1);
    if (u1 > 0x0290u) {                            /* 0x027FEE cmpi.w #$290,d1 ; bhi.w $28086 */
        wr32(m, a4, 0xFFFFFFFFu);                  /* 0x028086 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    if (rd32(m, a4 + 0x0Cu) == 0u &&               /* 0x027FF6..0x028000 */
        (int16_t)rd16(m, a4 + 0x1Cu) < 0) {
        r->a[7] += 4u;                             /* 0x028084 rts */
        return 0;
    }

    d2 = (int32_t)(rd32(m, a4 + 4u) - rd32(m, a5 - 0x2968u)) >> 8; /* 0x028004..0x02800C */
    d3 = (int32_t)rd32(m, a4 + 8u) >> 8;           /* 0x02800E..0x028012 */
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;

    if (((int16_t)d2 >= 0x004C && (int32_t)rd32(m, a4 + 0x10u) >= 0) || /* 0x028014..0x02801E */
        ((int16_t)d2 <= -0x004C && (int32_t)rd32(m, a4 + 0x10u) < 0)) { /* 0x028020..0x02802A */
        if (rd16(m, a4 + 0x1Cu) == 0x0059u) {      /* 0x02802C..0x028032 */
            d0 = (-(int32_t)rd32(m, a4 + 0x10u)) >> 2; /* 0x028034..0x02803A */
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x10u, (uint32_t)d0);
        } else {
            d0 = (int32_t)rd32(m, a4 + 0x10u) >> 3; /* 0x028042..0x028048 */
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) - (uint32_t)d0);
        }
    }

    if (((int16_t)d3 >= 0x007C && (int32_t)rd32(m, a4 + 0x14u) >= 0) || /* 0x02804C..0x028056 */
        ((int16_t)d3 <= -0x007C && (int32_t)rd32(m, a4 + 0x14u) < 0)) { /* 0x028058..0x028062 */
        if (rd16(m, a4 + 0x1Cu) == 0x0059u) {      /* 0x028064..0x02806A */
            d0 = (-(int32_t)rd32(m, a4 + 0x14u)) >> 2;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x14u, (uint32_t)d0);
        } else {
            d0 = (int32_t)rd32(m, a4 + 0x14u) >> 3;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) - (uint32_t)d0);
        }
    }

    r->a[7] += 4u;                                 /* 0x028084 rts */
    return 0;
}
