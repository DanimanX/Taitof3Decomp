/* ROM 0x0309DC: lock-on laser charge/fire wait state (reticle anim until countdown or launch) */
#include "gl_auto.h"

/* ROM 0x02E274: enqueue lock-on reticle sprite entry at A5-0x199C */
static int sGl_02E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);                /* 0x02E274 movea.l -$199c(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                            /* 0x02E278 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u, (uint16_t)(rd16(m, a5 - 0x1998u) + 1u)); /* 0x02E280 addq.w #$1, -$1998(a5) */
    wr16(m, a1, 0u); a1 += 2u;                          /* 0x02E284 clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;           /* 0x02E286 move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;           /* 0x02E288 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;           /* 0x02E28A move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;           /* 0x02E28C move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;           /* 0x02E28E move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                     /* 0x02E290 move.l a0, (a1)+ */
    wr32(m, a1, 0x0003257Eu); a1 += 4u;                 /* 0x02E292 move.l #$3257e, (a1)+ */
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);                          /* 0x02E298 move.l a1, -$199c(a5) */
    r->a[7] += 4u;                                      /* 0x02E29C rts */
    return 0;
}

/* ROM 0x0297C4: enqueue Z-sorted lock-on reticle sprite at A5-0x2918 / A5-0x2914 */
static int sGl_0297C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);               /* 0x0297C4 move.w -$291a(a5), d6 */
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x007F) {                       /* 0x0297C8 (no capture reaches it yet, not counted) */
        return -1;
    }
    d6w = (uint16_t)(d6w + 1u);                         /* 0x0297CE addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x0297D0 move.w d6, -$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                         /* 0x0297D4 movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w); a1 += 2u;                         /* 0x0297D8 move.w d6, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;           /* 0x0297DA move.w d2, (a1)+ */
    wr32(m, a5 - 0x2918u, a1);                          /* 0x0297DC move.l a1, -$2918(a5) */
    a1 = rd32(m, a5 - 0x2914u);                         /* 0x0297E0 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u); a1 += 2u;                          /* 0x0297E4 clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;           /* 0x0297E6 move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;           /* 0x0297E8 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;           /* 0x0297EA move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;           /* 0x0297EC move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;           /* 0x0297EE move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                     /* 0x0297F0 move.l a0, (a1)+ */
    wr32(m, a1, 0x0003257Eu); a1 += 4u;                 /* 0x0297F2 move.l #$3257e, (a1)+ */
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x0297F8 move.l a1, -$2914(a5) */
    r->a[7] += 4u;                                      /* 0x0297FC rts */
    return 0;
}

/* ROM 0x031652: draw locking reticle animation frame */
static int sGl_031652(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)(rd16(m, a4 + 0x5Eu) + 0x0060u); /* 0x031652..0x031656 */
    uint32_t d4, d2;

    if (d5w > 0x0300u) {                                /* 0x03165A cmpi.w #$300, d5 ; bls.b $31664 */
        d5w = 0x0300u;                                  /* 0x031660 move.w #$300, d5 */
    }
    wr16(m, a4 + 0x5Eu, d5w);                           /* 0x031664 move.w d5, $5e(a4) */
    d4 = 0u;                                            /* 0x031668 moveq #$0, d4 */
    if ((uint8_t)d5w > 0x55u) {                         /* 0x03166A cmpi.b #$55, d5 ; bls.b $3167a */
        d4 = 0x20u;                                     /* 0x031670 moveq #$20, d4 */
        if ((uint8_t)d5w > 0xAAu) {                     /* 0x031672 cmpi.b #$aa, d5 ; bls.b $3167a */
            d4 = 0x40u;                                 /* 0x031678 moveq #$40, d4 */
        }
    }
    r->d[4] = d4;
    d5w >>= 8;                                          /* 0x03167A lsr.w #$8, d5 */
    if (d5w >= 3u) {                                    /* 0x03167C cmpi.w #$3, d5 ; bcs.b $31698 */
        if (rd16(m, a5 - 0x5CEEu) != 1u) {              /* 0x031682 cmpi.w #$1, -$5cee(a5) ; beq.b $3168c */
            d5w = (uint16_t)(d5w + 1u);                 /* 0x03168A addq.w #$1, d5 */
        }
        if (rd32(m, a4 + 0x54u) != 0x00404B14u) {       /* 0x03168C cmpi.l #$404b14, $54(a4) ; beq.b $31698 */
            d5w = (uint16_t)(d5w + 3u);                 /* 0x031696 addq.w #$3, d5 */
        }
    }
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = 0x000C0130u;                              /* 0x031698 lea.l $c0130.l, a0 */
    r->d[3] = 6u;                                       /* 0x03169E moveq #$6, d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));   /* 0x0316A0 move.w $38(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Au));   /* 0x0316A4 move.w $3a(a4), d1 */
    d2 = rd32(m, a4 + 0x44u);                           /* 0x0316A8 move.l $44(a4), d2 */
    r->d[2] = d2;
    if ((int32_t)d2 >= 0) {                             /* 0x0316AC bmi.b $316b4 */
        return sGl_02E274(m, r);                        /* 0x0316AE jmp $2e274.l */
    }
    /* 0x0316B4 (no capture reaches it yet, not counted) */
    d2 = (uint32_t)((int32_t)d2 >> 8);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00FEu));
    r->d[2] = d2;
    return sGl_0297C4(m, r);
}

/* ROM 0x031142: if any trail slot is active, queue draw via 0x02941E */
static int sGl_031142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x80u) | rd32(m, a4 + 0x98u) |
                  rd32(m, a4 + 0xB0u) | rd32(m, a4 + 0xC8u);

    r->d[0] = d0;
    if (d0 == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x031158 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FCu));
    r->a[0] = 0x00031E80u;
    return Gl_02941E(m, r);
}

int Gl_0309DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a3 = rd32(m, a4 + 0x54u);                  /* 0x0309DC movea.l $54(a4), a3 */

    r->a[3] = a3;
    if ((int8_t)rd8(m, a4 + 0x22u) < 0) {               /* 0x0309E0 (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((int8_t)rd8(m, a3 + 0x92u) < 0) {               /* 0x0309E8 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x4Au) != 0u ||                     /* 0x0309EE tst.b $4a(a4) ; bne.b $30a08 */
        rd8(m, a3 + 0x29u) != 0u) {                     /* 0x0309F4 tst.b $29(a3) ; bne.b $30a08 */
        /* 0x030A08 (no capture reaches it yet, not counted) */
        return -1;
    }
    {
        uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x30u) - 1u); /* 0x0309FA subq.w #$1, $30(a4) */
        wr16(m, a4 + 0x30u, cnt);
        if (cnt == 0u) {                                /* 0x0309FE (no capture reaches it yet, not counted) */
            return -1;
        }
        push_long(m, r, 0x00030A04u);                   /* 0x030A00 jsr $31652(pc) */
        if (sGl_031652(m, r) < 0) {
            return -1;
        }
        (void)a5;
        return sGl_031142(m, r);                        /* 0x030A04 bra.w $31142 */
    }
}
