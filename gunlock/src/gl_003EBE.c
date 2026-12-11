/* ROM 0x003EBE: read 16 configuration words from 93C46 EEPROM into A5-0x5D3E..A5-0x5D20, then unpack via Gl_003EDA. */
#include "gl_auto.h"

static void eep_pins(const f3mem_t *m, uint32_t a5, uint8_t pins)
{
    wr8(m, a5 - 0x5D56u, pins);
    if (m->eeprom)
        f3_eeprom_advance(m->eeprom, 1000u);
    wr8(m, 0x004A0013u, pins);
}

static uint8_t eep_do(const f3mem_t *m)
{
    if (m->eeprom)
        f3_eeprom_advance(m->eeprom, 1000u);
    return rd8(m, 0x004A0001u);
}

/* ROM 0x004332: strobe 0x4A0000 and spin 14 iterations. */
static void sGl_004332(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                         /* 0x004338 move.l d0, -(a7) */
    wr16(m, 0x004A0000u, 0u);                                          /* 0x004332 clr.w $4a0000.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;                       /* 0x00433A..0x00433C moveq #$d,d0 ; dbra */
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x004340 move.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                     /* 0x004342 rts */
}

/* ROM 0x0042D6: clock one EEPROM bit (D0.w != 0 -> DI=1) and sample DO into D0. */
static void sGl_0042D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[1]);                                         /* 0x0042D6 movem.l d1, -(a7) */
    if ((r->d[0] & 0xFFFFu) == 0u) {                                   /* 0x0042DA tst.w d0 ; 0x0042DC bne.b $42ee */
        pins = (uint8_t)(rd8(m, a5 - 0x5D56u) & ~0x04u);               /* 0x0042DE bclr.b #$2, -$5d56(a5) */
    } else {
        pins = (uint8_t)(rd8(m, a5 - 0x5D56u) | 0x04u);                /* 0x0042EE bset.b #$2, -$5d56(a5) */
    }
    eep_pins(m, a5, pins);                                             /* 0x0042E4 / 0x0042F4 */

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) | 0x08u);                    /* 0x0042FE bset.b #$3, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004304 */
    push_long(m, r, 0x0000430Eu);                                      /* 0x00430C bsr.b $4332 */
    sGl_004332(m, r);

    r->d[0] = 0u;                                                      /* 0x00430E moveq #$0, d0 */
    if (eep_do(m) & 0x01u)                                             /* 0x004310 btst.b #$0, $4a0001.l */
        r->d[0] = 1u;                                                  /* 0x00431A moveq #$1, d0 */

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) & ~0x08u);                   /* 0x00431C bclr.b #$3, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004322 */
    push_long(m, r, 0x0000432Cu);                                      /* 0x00432A bsr.b $4332 */
    sGl_004332(m, r);

    r->d[1] = rd32(m, r->a[7]);                                        /* 0x00432C movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                     /* 0x004330 rts */
}

/* ROM 0x00417C: read 16-bit EEPROM word at address D0.w & 0x3F into D0.w. */
static void sGl_00417C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t d7w;

    push_word(m, r, r->sr);                                            /* 0x00417C move.w sr, -(a7) */
    r->sr |= 0x0700u;                                                  /* 0x00417E ori.w #$700, sr */
    push_long(m, r, r->d[7]);                                          /* 0x004182 movem.l d1/d7, -(a7) */
    push_long(m, r, r->d[1]);

    d7w = (uint16_t)(r->d[0] & 0x003Fu);                               /* 0x004186..0x004188 */
    d7w = (uint16_t)((d7w >> 6) | (d7w << 10));                        /* 0x00418C ror.w #$6, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) | 0x10u);                    /* 0x00418E bset.b #$4, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004194 */

    r->d[0] = 0u; push_long(m, r, 0x000041A2u); sGl_0042D6(m, r);      /* 0x00419C..0x00419E */
    r->d[0] = 1u; push_long(m, r, 0x000041A8u); sGl_0042D6(m, r);      /* 0x0041A2..0x0041A4 */
    r->d[0] = 1u; push_long(m, r, 0x000041AEu); sGl_0042D6(m, r);      /* 0x0041A8..0x0041AA */
    r->d[0] = 0u; push_long(m, r, 0x000041B4u); sGl_0042D6(m, r);      /* 0x0041AE..0x0041B0 */

    for (unsigned i = 0; i < 6u; ++i) {                                /* 0x0041B4..0x0041C2 */
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);
        push_long(m, r, 0x000041C2u);
        sGl_0042D6(m, r);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;

    d7w = 0u;                                                          /* 0x0041C8 moveq #$0, d7 */
    r->d[7] = 0u;
    for (unsigned i = 0; i < 16u; ++i) {                               /* 0x0041C6..0x0041D8 */
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = 0u;
        push_long(m, r, 0x000041D2u);
        sGl_0042D6(m, r);
        d7w |= (uint16_t)(r->d[0] & 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;

    r->d[0] = 0u; push_long(m, r, 0x000041E2u); sGl_0042D6(m, r);      /* 0x0041DC..0x0041DE */
    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) & ~0x10u);                   /* 0x0041E2 bclr.b #$4, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x0041E8 */
    r->d[0] = 0u; push_long(m, r, 0x000041F6u); sGl_0042D6(m, r);      /* 0x0041F0..0x0041F2 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d7w;                           /* 0x0041F6 move.w d7, d0 */
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x0041F8 movem.l (a7)+, d1/d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->sr = rd16(m, r->a[7]);                                          /* 0x0041FC move.w (a7)+, sr */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                     /* 0x0041FE rts */
}

int Gl_003EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[7] = 0x0000000Fu;                                             /* 0x003EBE moveq #$f, d7 */
    r->a[0] = a5 - 0x5D3Eu;                                            /* 0x003EC0 lea.l -$5d3e(a5), a0 */
    r->d[6] = 0u;                                                      /* 0x003EC4 moveq #$0, d6 */

    for (unsigned i = 0; i < 16u; ++i) {                               /* 0x003EC6..0x003ED6 */
        uint16_t d6w = (uint16_t)r->d[6];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d6w;                       /* 0x003EC6 move.w d6, d0 */
        r->sr = (r->sr & 0xFFE0u) | (d6w == 0u ? 0x04u : 0x00u);       /* CCR from move.w d6,d0 (and X=0 after i>0 addq) */
        push_long(m, r, 0x00003ECCu);                                  /* 0x003EC8 jsr $417c(pc) */
        sGl_00417C(m, r);
        wr16(m, r->a[0], (uint16_t)r->d[0]);                           /* 0x003ECC move.w d0, (a0)+ */
        r->a[0] += 2u;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(d6w + 1u);      /* 0x003ECE addq.w #$1, d6 */
        wr16(m, 0x004A0000u, 0u);                                      /* 0x003ED0 clr.w $4a0000.l */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((15u - i) - 1u); /* 0x003ED6 dbra d7, $3ec6 */
    }

    return Gl_003EDA(m, r);                                            /* 0x003EDA falls through */
}
