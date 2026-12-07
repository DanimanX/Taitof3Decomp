/* ROM 0x030DA2: clamp lock-on laser Z depth, append trail node, and render laser */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02E274: enqueue lock-on reticle sprite entry at A5-0x199C */
static int sGl_02E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u, (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    wr16(m, a1, 0u); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;
    wr32(m, a1, r->a[0]); a1 += 4u;
    wr32(m, a1, 0x0003257Eu); a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0297C4: enqueue Z-sorted lock-on reticle sprite at A5-0x2918 / A5-0x2914 */
static int sGl_0297C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x007F) {
        return -1;
    }
    d6w = (uint16_t)(d6w + 1u);
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);
    a1 = rd32(m, a5 - 0x2918u);
    wr16(m, a1, d6w); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);
    a1 = rd32(m, a5 - 0x2914u);
    wr16(m, a1, 0u); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;
    wr32(m, a1, r->a[0]); a1 += 4u;
    wr32(m, a1, 0x0003257Eu); a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0316C0: draw active lock-on reticle animation frame */
static int sGl_0316C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)(rd16(m, a4 + 0x5Eu) + 0x0060u);
    uint32_t d4, d2;

    if (d5w > 0x0300u) {
        d5w = 0x0300u;
    }
    wr16(m, a4 + 0x5Eu, d5w);
    d4 = 0u;
    if ((uint8_t)d5w > 0x55u) {
        d4 = 0x20u;
        if ((uint8_t)d5w > 0xAAu) {
            d4 = 0x40u;
        }
    }
    r->d[4] = d4;
    d5w >>= 8;
    if (d5w >= 3u) {
        d5w = (uint16_t)(d5w + 2u);
        if (rd32(m, a4 + 0x54u) != 0x00404B14u) {
            d5w = (uint16_t)(d5w + 3u);
        }
    }
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = 0x000C0130u;
    r->d[3] = 6u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Au));
    d2 = rd32(m, a4 + 0x44u);
    r->d[2] = d2;
    if ((int32_t)d2 >= 0) {
        return sGl_02E274(m, r);
    }
    d2 = (uint32_t)((int32_t)d2 >> 8);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00FEu));
    r->d[2] = d2;
    return sGl_0297C4(m, r);
}

static int finish_031068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t d6w, d0w, d1w, d7w;
    int32_t d0_signed;

    wr16(m, a4 + 0x18u, (uint16_t)(rd16(m, a4 + 0x18u) + 1u)); /* 0x031068 addq.w #$1, $18(a4) */
    a0 = rd32(m, a4 + 0x14u);                           /* 0x03106C movea.l $14(a4), a0 */
    d6w = rd16(m, a0 + 4u);                             /* 0x031070 move.w $4(a0), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    a0 += 0x0Cu;                                        /* 0x031074 lea.l $c(a0), a0 */
    a1 = a4 + 0x1A8u;                                   /* 0x031078 lea.l $1a8(a4), a1 */
    if (a0 >= a1) {                                     /* 0x03107C cmpa.l a1, a0 ; bcs.b $31084 */
        a0 = a4 + 0x118u;                               /* 0x031080 lea.l $118(a4), a0 */
    }
    r->a[0] = a0;
    r->a[1] = a1;

    d0w = rd16(m, a0 + 4u);                             /* 0x031084 move.w $4(a0), d0 */
    if ((int16_t)d0w > (int16_t)d6w) {                  /* 0x031088 cmp.w d6, d0 ; ble.b $3108e */
        d0w = d6w;                                      /* 0x03108C move.w d6, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);

    if (rd8(m, a4 + 0x4Au) == 0u) {                     /* 0x03108E tst.b $4a(a4) ; bne.b $310ac */
        d1w = (uint16_t)(d0w - 0x0100u);                /* 0x031094 move.w d0, d1 ; subi.w #$100, d1 */
        d1w = (uint16_t)(d1w - rd16(m, a4 + 0x45u));    /* 0x03109A sub.w $45(a4), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w <= 0x0070u) {                           /* 0x03109E cmpi.w #$70, d1 ; bhi.b $310ac */
            d0w = (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FFu); /* 0x0310A4..0x0310A8 */
            r->d[0] = set_word(r->d[0], d0w);
        }
    }

    if ((rd8(m, a4 + 0x19u) & 1u) != 0u) {              /* 0x0310AC btst.b #$0, $19(a4) ; beq.b $310d6 */
        int32_t d2s;

        d7w = d0w;                                      /* 0x0310B4 move.w d0, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        d2s = (int32_t)(int16_t)(uint16_t)(d0w - 0x0100u); /* 0x0310B6..0x0310BC */
        r->d[2] = (uint32_t)(d2s << 8);                 /* 0x0310BE asl.l #$8, d2 */
        push_long(m, r, 0x000310C6u);                   /* 0x0310C0 jsr $28c36.l */
        if (Gl_028C36(m, r) < 0) {
            return -1;
        }
        wr8(m, a4 + 0x50u, (uint8_t)r->d[3]);           /* 0x0310C6 move.b d3, $50(a4) */
        if ((int16_t)rd16(m, a4 + 0x1Au) >= 0) {        /* 0x0310CA tst.w $1a(a4) ; bmi.b $310d4 */
            wr8(m, a4 + 0x51u, (uint8_t)r->d[3]);       /* 0x0310D0 move.b d3, $51(a4) */
        }
        r->d[0] = set_word(r->d[0], d7w);               /* 0x0310D4 move.w d7, d0 */
    }

    r->a[0] = 0x0003116Au;                              /* 0x0310D6 lea.l $3116a(pc), a0 */
    push_long(m, r, 0x000310E0u);                       /* 0x0310DA jsr $2941e.l */
    if (Gl_02941E(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a4 + 0x4Au) == 0u &&                     /* 0x0310E0 tst.b $4a(a4) ; bne.b $310fc */
        (int16_t)rd16(m, a4 + 0x1Au) < 0 &&             /* 0x0310E6 tst.w $1a(a4) ; bpl.b $310fc */
        rd8(m, a4 + 0x5Cu) == 0u &&                     /* 0x0310EC tst.b $5c(a4) ; bne.b $310fc */
        (int8_t)rd8(m, a4 + 0x22u) >= 0) {              /* 0x0310F2 tst.b $22(a4) ; bmi.b $310fc */
        push_long(m, r, 0x000310FCu);                   /* 0x0310F8 jsr $316c0(pc) */
        if (sGl_0316C0(m, r) < 0) {
            return -1;
        }
    }

    d0_signed = (int32_t)rd32(m, a4 + 0x60u);           /* 0x0310FC move.l $60(a4), d0 */
    r->d[0] = (uint32_t)d0_signed;
    if (d0_signed >= 0) {                               /* 0x031100 bmi.b $31140 */
        /* 0x031102 (no capture reaches it yet, not counted) */
        uint32_t ptr = (uint32_t)d0_signed;
        uint8_t b = rd8(m, ptr++);
        uint32_t d5 = (uint32_t)b;

        r->a[0] = ptr;
        r->d[5] = d5;
        if ((int8_t)b < 0) {
            wr32(m, a4 + 0x60u, 0xFFFFFFFFu);
        } else {
            wr32(m, a4 + 0x60u, ptr);
            if (rd32(m, a4 + 0x54u) != 0x00404B14u) {
                d5 = set_word(d5, (uint16_t)(d5 + 6u));
                r->d[5] = d5;
            }
            r->a[0] = 0x000C00AAu;
            r->d[0] = rd32(m, a4 + 0x64u);
            r->d[1] = rd32(m, a4 + 0x68u);
            r->d[2] = 0xFFFF8000u;
            r->d[3] = 0x10u;
            return Gl_0295A8(m, r);
        }
    }

    r->a[7] += 4u;                                      /* 0x031140 rts */
    return 0;
}

int Gl_030DA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d0w, d1w;
    uint32_t d0;

    if ((int16_t)d2w <= 0) {                            /* 0x030DA2..0x030DAA */
        d2w = 1u;                                       /* 0x030DBA moveq #$1, d2 */
        r->d[2] = 1u;
        wr32(m, a4 + 0x10u, 0xFFFF0100u);               /* 0x030DBC move.l #$ffff0100, $10(a4) */
    } else if (d2w >= 0x1EC0u) {
        d2w = 0x1EBFu;                                  /* 0x030DAC move.w #$1ebf, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        wr32(m, a4 + 0x10u, 0x001DBF00u);               /* 0x030DB0 move.l #$1dbf00, $10(a4) */
    }

    wr16(m, a3 + 4u, d2w);                              /* 0x030DC4 move.w d2, $4(a3) */
    d0 = divs_w(rd32(m, a4 + 0x0Cu), (int16_t)d2w);     /* 0x030DC8..0x030DCC */
    r->d[0] = d0;
    wr16(m, a3 + 6u, (uint16_t)d0);                     /* 0x030DCE move.w d0, $6(a3) */

    if ((int16_t)d2w >= 0x0900) {                       /* 0x030DD2 cmpi.w #$900, d2 ; blt.b $30dde */
        d0w = 0x00D0u;                                  /* 0x030DD8 move.w #$d0, d0 */
    } else {
        int16_t v = (int16_t)(uint16_t)rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
        v = (int16_t)(v - 0x14);                        /* 0x030DDE..0x030DE6 */
        if (v < 0) {                                    /* 0x030DEA bpl.b $30dee */
            v = 0;                                      /* 0x030DEC moveq #$0, d0 */
        }
        d0w = (uint16_t)v & 0x00F0u;                    /* 0x030DEE andi.w #$f0, d0 */
    }

    d1w = d0w;                                          /* 0x030DF2 move.w d0, d1 */
    d0w = (uint16_t)(d0w + 1u);                         /* 0x030DF4 addq.w #$1, d0 */
    r->d[0] = (uint32_t)d0w;
    wr8(m, a3 + 0x0Au, (uint8_t)d0w);                   /* 0x030DF6 move.b d0, $a(a3) */
    wr8(m, a3 + 0x0Bu, (uint8_t)d0w);                   /* 0x030DFA move.b d0, $b(a3) */
    d1w >>= 4;                                          /* 0x030DFE lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a3 + 8u, d1w);                              /* 0x030E00 move.w d1, $8(a3) */

    return finish_031068(m, r);                         /* 0x030E04 bra.w $31068 */
}
