/* ROM 0x0ECC70: rebuild the 16-word configuration block at A5-0x7E60 from the
 * ROM defaults and the board's version/revision bytes, refresh its word
 * checksum, then rewrite the whole block into the 93C46 EEPROM through the
 * bit-banged pin latch at A5-0x7E64 / 0x4A0013. */
#include "bb_auto.h"

/* The harness runs no instruction clock, so the 93C46 model's busy time only
 * elapses if the translation advances it, one 68020 bus cycle at a time (the
 * same convention as src/auto/eeprom_block.h: 1000 ns per access at 16 MHz). */
static void eep_pins(const f3mem_t *m, uint32_t a5, uint8_t pins)
{
    wr8(m, a5 - 0x7E64u, pins);                   /* move.b Dn,-$7e64(a5) */
    if (m->eeprom)
        f3_eeprom_advance(m->eeprom, 1000u);
    wr8(m, 0x4A0013u, pins);                      /* move.b -$7e64(a5),$4a0013 */
}

static uint8_t eep_do(const f3mem_t *m)
{
    if (m->eeprom)
        f3_eeprom_advance(m->eeprom, 1000u);
    return rd8(m, 0x4A0001u);                     /* btst.b #0,$4a0001 */
}

/* ROM 0x0ECF14: drive the 0x4A0000 latch with D0.w and burn ~14 cycles. */
static void s_0ECF14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    push_long(m, r, d0);                          /* 0x0ECF14 move.l D0,-(A7) */
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);        /* 0x0ECF16 move.w D0,$4A0000 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0Du;    /* 0x0ECF1C moveq #$D,D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECF1E dbra D0,$0ECF1E */
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECF22 move.l (A7)+,D0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECF24 rts */
}

/* ROM 0x0ECEB8: one EEPROM bit-bang cycle: drive DI (bit 2 of the pin latch
 * at A5-0x7E64), pulse CLK (bit 3) with a short settle, sample the DO line
 * (bit 0 of 0x4A0001) into D0, pulse CLK again. */
static void s_0ECEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[1]);                     /* 0x0ECEB8 movem.l D1,-(A7) */
    if ((r->d[0] & 0xFFFFu) != 0u) {              /* 0x0ECEBC tst.w D0 ; bne */
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x04u); /* 0x0ECED0 bset.b #2 */
        eep_pins(m, a5, pins);                    /* 0x0ECED6 move.b -$7e64(a5),$4A0013 */
    } else {
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x04u); /* 0x0ECEC0 bclr.b #2 */
        eep_pins(m, a5, pins);                    /* 0x0ECEC6 */
    }
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x08u); /* 0x0ECEE0 bset.b #3 */
    eep_pins(m, a5, pins);                        /* 0x0ECEE6 */
    push_long(m, r, 0x0ECEF0u);                   /* 0x0ECEEE bsr.b $0ECF14 */
    s_0ECF14(m, r);
    r->d[0] = 0u;                                 /* 0x0ECEF0 moveq #0,D0 */
    if (eep_do(m) & 0x01u)                        /* 0x0ECEF2 btst.b #0,$4A0001 */
        r->d[0] = 1u;                             /* 0x0ECEFC moveq #1,D0 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x08u); /* 0x0ECEFE bclr.b #3 */
    eep_pins(m, a5, pins);                        /* 0x0ECF04 */
    push_long(m, r, 0x0ECF0Eu);                   /* 0x0ECF0C bsr.b $0ECF14 */
    s_0ECF14(m, r);
    r->d[1] = rd32(m, r->a[7]);                   /* 0x0ECF0E movem.l (A7)+,D1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECF12 rts */
}

/* ROM 0x0ECE4C: close one 93C46 transaction: drop CS, clock twice, raise CS,
 * clock 0x0EA7 dummy cycles (the device's programming time), sample DO once
 * into the A5-0x7E63 status byte, clock again and drop CS. */
static void s_0ECE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[1]);                     /* 0x0ECE4C movem.l D0-D1,-(A7) */
    push_long(m, r, r->d[0]);
    wr8(m, a5 - 0x7E63u, 0u);                     /* 0x0ECE50 sf.b -$7e63(a5) */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE54 bclr.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECE5A */
    r->d[0] = 0u;                                 /* 0x0ECE62 moveq #0,D0 */
    push_long(m, r, 0x0ECE68u);                   /* 0x0ECE64 jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = 0u;                                 /* 0x0ECE68 moveq #0,D0 */
    push_long(m, r, 0x0ECE6Eu);                   /* 0x0ECE6A jsr $0ECEB8 */
    s_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECE6E bset.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECE74 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0EA6u;  /* 0x0ECE7C move.w #$ea6,D1 */
    for (unsigned n = 0; n <= 0x0EA6u; ++n) {     /* 0x0ECE80..0x0ECE86 dbra */
        r->d[0] = 0u;                             /* 0x0ECE80 moveq #0,D0 */
        push_long(m, r, 0x0ECE86u);               /* 0x0ECE82 jsr $0ECEB8 */
        s_0ECEB8(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECE86 dbra D1,$0ECE80 */
    r->d[0] = 0u;                                 /* 0x0ECE8A moveq #0,D0 */
    push_long(m, r, 0x0ECE90u);                   /* 0x0ECE8C jsr $0ECEB8 */
    s_0ECEB8(m, r);
    /* 0x0ECE90 tst.w D0 ; 0x0ECE92 bne $0ECE98 */
    if ((r->d[0] & 0xFFFFu) == 0u)
        wr8(m, a5 - 0x7E63u, 0xFFu);              /* 0x0ECE94 st.b -$7e63(a5) */
    r->d[0] = 0u;                                 /* 0x0ECE98 moveq #0,D0 */
    push_long(m, r, 0x0ECE9Eu);                   /* 0x0ECE9A jsr $0ECEB8 */
    s_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE9E bclr.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECEA4 */
    r->d[0] = 0u;                                 /* 0x0ECEAC moveq #0,D0 */
    push_long(m, r, 0x0ECEB2u);                   /* 0x0ECEAE jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECEB2 movem.l (A7)+,D0-D1 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECEB6 rts */
}

/* ROM 0x0ECCD4: shared tail of 0x0ECCF0: clock the 11-bit sequence held in D7
 * out to the EEPROM, close the transaction and pop D0/D1/D7. */
static void s_0ECCD4(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0x0000000Au;                        /* 0x0ECCD4 moveq #$a,D1 */
    for (unsigned n = 0; n <= 10u; ++n) {
        uint16_t w = (uint16_t)(r->d[7] & 0xFFFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECCD6 rol.w #1,D7 */
                  (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x0ECCD8 move.w D7,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |   /* 0x0ECCDA andi.w #$1,D0 */
                  ((r->d[0] & 0xFFFFu) & 0x0001u);
        push_long(m, r, 0x0ECCE2u);           /* 0x0ECCDE jsr $0ECEB8 */
        s_0ECEB8(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECCE2 dbra D1,$0ECCD6 */
    push_long(m, r, 0x0ECCEAu);                   /* 0x0ECCE6 jsr $0ECE4C */
    s_0ECE4C(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECCEA movem.l (A7)+,D0-D1/D7 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECCEE rts */
}

/* ROM 0x0ECCF0: send the 93C46 erase-word command for address D0&0x3F. */
static void s_0ECCF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t w;

    push_long(m, r, r->d[7]);                     /* 0x0ECCF0 movem.l D0-D1/D7,-(A7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECCF4 bset.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECCFA */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x0ECD02 move.w D0,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECD04 andi.w #$3f,D7 */
              ((r->d[7] & 0xFFFFu) & 0x003Fu);
    w = (uint16_t)(r->d[7] & 0xFFFFu);            /* 0x0ECD08 rol.w #6,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w << 6) | (w >> 10));
    r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECD0A ori.w #$7000,D7 */
              ((r->d[7] & 0xFFFFu) | 0x7000u);
    s_0ECCD4(m, r);                               /* 0x0ECD0E bra.b $0ECCD4 */
}

/* ROM 0x0ECDE6: program one 93C46 word: erase its address, then clock the
 * write-word command and the 16 data bits of D1.w (D0.w = word index), close
 * the transaction and pop D0/D1/D6/D7. */
static void s_0ECDE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t w;

    push_long(m, r, 0x0ECDEAu);                   /* 0x0ECDE6 jsr $0ECCF0 */
    s_0ECCF0(m, r);
    push_long(m, r, r->d[7]);                     /* 0x0ECDEA movem.l D0-D1/D6-D7,-(A7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x0ECDEE move.w D0,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECDF0 andi.w #$3f,D7 */
              ((r->d[7] & 0xFFFFu) & 0x003Fu);
    w = (uint16_t)(r->d[7] & 0xFFFFu);            /* 0x0ECDF4 ror.w #6,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w >> 6) | (w << 10));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x0ECDF6 move.w D1,D6 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECDF8 bset.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECDFE */
    r->d[0] = 0u;                                 /* 0x0ECE06 moveq #0,D0 */
    push_long(m, r, 0x0ECE0Cu);                   /* 0x0ECE08 jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = 1u;                                 /* 0x0ECE0C moveq #1,D0 */
    push_long(m, r, 0x0ECE12u);                   /* 0x0ECE0E jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = 0u;                                 /* 0x0ECE12 moveq #0,D0 */
    push_long(m, r, 0x0ECE18u);                   /* 0x0ECE14 jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = 1u;                                 /* 0x0ECE18 moveq #1,D0 */
    push_long(m, r, 0x0ECE1Eu);                   /* 0x0ECE1A jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[1] = 5u;                                 /* 0x0ECE1E moveq #5,D1 */
    for (unsigned n = 0; n <= 5u; ++n) {
        w = (uint16_t)(r->d[7] & 0xFFFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECE20 rol.w #1,D7 */
                  (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x0ECE22 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |   /* 0x0ECE24 andi.w #$1,D0 */
                  ((r->d[0] & 0xFFFFu) & 0x0001u);
        push_long(m, r, 0x0ECE2Cu);           /* 0x0ECE28 jsr $0ECEB8 */
        s_0ECEB8(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECE2C dbra D1,$0ECE20 */
    r->d[1] = 0x0000000Fu;                        /* 0x0ECE30 moveq #$f,D1 */
    for (unsigned n = 0; n <= 15u; ++n) {
        w = (uint16_t)(r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |   /* 0x0ECE32 rol.w #1,D6 */
                  (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x0ECE34 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |   /* 0x0ECE36 andi.w #$1,D0 */
                  ((r->d[0] & 0xFFFFu) & 0x0001u);
        push_long(m, r, 0x0ECE3Eu);           /* 0x0ECE3A jsr $0ECEB8 */
        s_0ECEB8(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECE3E dbra D1,$0ECE32 */
    push_long(m, r, 0x0ECE46u);                   /* 0x0ECE42 jsr $0ECE4C */
    s_0ECE4C(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECE46 movem.l (A7)+,D0-D1/D6-D7 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECE4A rts */
}

/* ROM 0x0ECD26: shared tail of 0x0ECD10 and 0x0ECD52: clock the 11-bit
 * sequence held in D7 out to the EEPROM, drop CS, clock once and pop
 * D0/D1/D7. */
static void s_0ECD26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t w;

    r->d[1] = 0x0000000Au;                        /* 0x0ECD26 moveq #$a,D1 */
    for (unsigned n = 0; n <= 10u; ++n) {
        w = (uint16_t)(r->d[7] & 0xFFFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECD28 rol.w #1,D7 */
                  (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x0ECD2A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |   /* 0x0ECD2C andi.w #$1,D0 */
                  ((r->d[0] & 0xFFFFu) & 0x0001u);
        push_long(m, r, 0x0ECD34u);           /* 0x0ECD30 jsr $0ECEB8 */
        s_0ECEB8(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECD34 dbra D1,$0ECD28 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECD38 bclr.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECD3E */
    r->d[0] = 0u;                                 /* 0x0ECD46 moveq #0,D0 */
    push_long(m, r, 0x0ECD4Cu);                   /* 0x0ECD48 jsr $0ECEB8 */
    s_0ECEB8(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECD4C movem.l (A7)+,D0-D1/D7 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECD50 rts */
}

/* ROM 0x0ECD10: clock the 11-bit EWEN sequence 0x4C00 into the EEPROM (raise
 * CS, arm D7, share the 0x0ECD26 tail). */
static void s_0ECD10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[7]);                     /* 0x0ECD10 movem.l D0-D1/D7,-(A7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECD14 bset.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECD1A */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x4C00u;  /* 0x0ECD22 move.w #$4c00,D7 */
    s_0ECD26(m, r);                               /* 0x0ECD26 falls through */
}

/* ROM 0x0ECD52: clock the 11-bit EWDS sequence 0x4000 into the EEPROM and
 * share the 0x0ECD26 tail. */
static void s_0ECD52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[7]);                     /* 0x0ECD52 movem.l D0-D1/D7,-(A7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECD56 bset.b #4 */
    eep_pins(m, a5, pins);                        /* 0x0ECD5C */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x4000u;  /* 0x0ECD64 move.w #$4000,D7 */
    s_0ECD26(m, r);                               /* 0x0ECD68 bra.b $0ECD26 */
}

/* ROM 0x0ECBD4: program the sixteen words pointed at by A0 into the EEPROM. */
static void s_0ECBD4(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x0ECBD4 move.w D7,D0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) |   /* 0x0ECBD6 addq.w #1,D7 */
                  ((r->d[7] + 1u) & 0xFFFFu);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[0]); /* 0x0ECBD8 move.w (A0)+,D1 */
        r->a[0] += 2u;
        push_long(m, r, 0x0ECBDEu);                  /* 0x0ECBDA jsr $0ECDE6 */
        s_0ECDE6(m, r);
        /* 0x0ECBDE dbra D6,$0ECBD4 */
        if ((r->d[6] & 0xFFFFu) == 0u) {
            r->d[6] = (r->d[6] & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | ((r->d[6] - 1u) & 0xFFFFu);
    }
    r->a[7] += 4u;                                   /* 0x0ECBE2 rts */
}

/* ROM 0x0ECBE4: sum the sixteen configuration words into D6. */
static void s_0ECBE4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sum = 0u;

    r->d[6] = 0u;                                 /* 0x0ECBE4 moveq #0,D6 */
    r->d[7] = 0x0000000Fu;                        /* 0x0ECBE6 moveq #$f,D7 */
    r->a[0] = r->a[5] - 0x7E60u;                  /* 0x0ECBE8 lea -$7e60(a5),A0 */
    for (unsigned n = 0; n <= 15u; ++n) {         /* 0x0ECBEC/0x0ECBEE dbra */
        sum = (uint16_t)(sum + rd16(m, r->a[0])); /* 0x0ECBEC add.w (A0)+,D6 */
        r->a[0] += 2u;
    }
    r->d[6] = (r->d[6] & 0xFFFF0000u) | sum;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECBEE dbra D7,$0ECBEC */
    r->a[7] += 4u;                                /* 0x0ECBF2 rts */
}

/* ROM 0x0ECBF4: store the negated sum of the block's first fifteen words
 * (the ROM's last word subtracted first) at A5-0x7E42. */
static void s_0ECBF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6;

    push_long(m, r, 0x0ECBF8u);                   /* 0x0ECBF4 jsr $0ECBE4 */
    s_0ECBE4(m, r);
    r->a[0] -= 2u;                                /* 0x0ECBF8 sub.w -(A0),D6 */
    d6 = (uint16_t)(r->d[6] - rd16(m, r->a[0]));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[6] = (r->d[6] & 0xFFFF0000u) |   /* 0x0ECBFA neg.w D6 */
              (uint16_t)(0u - (r->d[6] & 0xFFFFu));
    wr16(m, r->a[5] - 0x7E42u, (uint16_t)r->d[6]); /* 0x0ECBFC move.w D6,-$7e42(a5) */
    r->a[7] += 4u;                                /* 0x0ECC00 rts */
}

/* ROM 0x0ECBBA: refresh the checksum, enable EEPROM writes, rewrite all
 * sixteen configuration words and disable writes again. */
static void s_0ECBBA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0ECBBEu);                   /* 0x0ECBBA jsr $0ECBF4 */
    s_0ECBF4(m, r);
    push_long(m, r, 0x0ECBC2u);                   /* 0x0ECBBE jsr $0ECD10 */
    s_0ECD10(m, r);
    r->a[0] = r->a[5] - 0x7E60u;                  /* 0x0ECBC2 lea -$7e60(a5),A0 */
    r->d[7] = 0u;                                 /* 0x0ECBC6 moveq #0,D7 */
    r->d[6] = 0x0000000Fu;                        /* 0x0ECBC8 moveq #$f,D6 */
    push_long(m, r, 0x0ECBCEu);                   /* 0x0ECBCA jsr $0ECBD4 */
    s_0ECBD4(m, r);
    push_long(m, r, 0x0ECBD2u);                   /* 0x0ECBCE jsr $0ECD52 */
    s_0ECD52(m, r);
    r->a[7] += 4u;                                /* 0x0ECBD2 rts */
}

int Bb_0ECC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    unsigned n;

    r->a[0] = 0x0EC920u;                          /* 0x0ECC70 lea $ec920(pc),A0 */
    r->a[1] = a5 - 0x7E60u;                       /* 0x0ECC74 lea -$7e60(a5),A1 */
    r->d[0] = 0x0000000Fu;                        /* 0x0ECC78 moveq #$f,D0 */
    for (n = 0;; ++n) {
        wr16(m, r->a[1], rd16(m, r->a[0]));       /* 0x0ECC7A move.w (A0)+,(A1)+ */
        r->a[0] += 2u;
        r->a[1] += 2u;
        /* 0x0ECC7C dbra D0,$0ECC7A */
        if ((r->d[0] & 0xFFFFu) == 0u) {
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] - 1u) & 0xFFFFu);
        if (n > 15u) break;
    }
    wr8(m, a5 - 0x7E5Bu, rd8(m, 0x0FFFFFu));      /* 0x0ECC80 move.b $fffff.l,-$7e5b(a5) */
    push_long(m, r, 0x0ECC8Cu);                   /* 0x0ECC88 bsr.w $0ECB88 */
    Bb_0ECB88(m, r);
    /* 0x0ECC8C cmpi.b #$3,$fffff.l ; 0x0ECC94 bne $0ECCA6 */
    if (rd8(m, 0x0FFFFFu) == 0x03u) {
        wr8(m, a5 - 0x7E54u, rd8(m, 0x0EC940u));  /* 0x0ECC96 move.b $ec940.l,-$7e54(a5) */
        wr8(m, a5 - 0x7E53u, rd8(m, 0x0EC941u));  /* 0x0ECC9E move.b $ec941.l,-$7e53(a5) */
    }
    /* 0x0ECCA6 cmpi.w #$2,$ffffe.l ; 0x0ECCAE bne $0ECCB8 */
    if (rd16(m, 0x0FFFFEu) == 0x0002u) {
        wr16(m, a5 - 0x7E56u, rd16(m, 0x0EC942u)); /* 0x0ECCB0 move.w $ec942.l,-$7e56(a5) */
    }
    push_long(m, r, 0x0ECCBCu);                   /* 0x0ECCB8 jsr $0ecbba(pc) */
    s_0ECBBA(m, r);
    r->a[7] += 4u;                                /* 0x0ECCBC rts */
    return 0;
}
