/* ROM 0x004200: Write a word to a six-bit EEPROM address and poll for completion. */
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
    wr16(m, 0x004A0000u, 0u);                                          /* 0x004332 clr.w $4a0000.l */
    push_long(m, r, r->d[0]);                                         /* 0x004338 move.l d0, -(a7) */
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

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) | 0x08u);                    /* 0x0042FC..0x0042FE bset.b #$3, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004304 */
    push_long(m, r, 0x0000430Eu);                                      /* 0x00430C bsr.b $4332 */
    sGl_004332(m, r);

    r->d[0] = 0u;                                                      /* 0x00430E moveq #$0, d0 */
    if (eep_do(m) & 0x01u)                                             /* 0x004310..0x004318 btst.b #$0, $4a0001.l */
        r->d[0] = 1u;                                                  /* 0x00431A moveq #$1, d0 */

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) & ~0x08u);                   /* 0x00431C bclr.b #$3, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004322 */
    push_long(m, r, 0x0000432Cu);                                      /* 0x00432A bsr.b $4332 */
    sGl_004332(m, r);

    r->d[1] = rd32(m, r->a[7]);                                        /* 0x00432C movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                     /* 0x004330 rts */
}

static void clock_zero(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    r->d[0] = 0;
    push_long(m, r, ret);
    sGl_0042D6(m, r);
}

/* ROM 0x00426A: Wait for EEPROM completion and store the timeout flag. */
static void wait_ready(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[5], pins = a - 0x5D56u;
    push_long(m, r, r->d[1]);                              /* 0x00426A */
    push_long(m, r, r->d[0]);
    wr8(m, pins+1, 0);                                     /* 0x00426E */
    eep_pins(m, a, rd8(m, pins) & ~16u);                   /* 0x004272..0x004278 */
    clock_zero(m, r, 0x4286);                              /* 0x004280..0x004282 */
    clock_zero(m, r, 0x428C);                              /* 0x004286..0x004288 */
    eep_pins(m, a, rd8(m, pins) | 16u);                    /* 0x00428C..0x004292 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xEA6u;           /* 0x00429A */
    do {
        clock_zero(m, r, 0x42A4);                          /* 0x00429E..0x0042A0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1]-1);
    } while ((uint16_t)r->d[1] != 0xFFFFu);                /* 0x0042A4 */
    clock_zero(m, r, 0x42AE);                              /* 0x0042A8..0x0042AA */
    if (!(uint16_t)r->d[0]) wr8(m, pins+1, 255);           /* 0x0042AE..0x0042B2 */
    clock_zero(m, r, 0x42BC);                              /* 0x0042B6..0x0042B8 */
    eep_pins(m, a, rd8(m, pins) & ~16u);                   /* 0x0042BC..0x0042C2 */
    clock_zero(m, r, 0x42D0);                              /* 0x0042CA..0x0042CC */
    r->d[0] = rd32(m, r->a[7]);                            /* 0x0042D0 */
    r->d[1] = rd32(m, r->a[7]+4);
    r->a[7] += 12;                                         /* 0x0042D4 */
}

static void shift_bits(const f3mem_t *m, f3regs_t *r, unsigned reg,
                       unsigned count, uint32_t ret)
{
    r->d[1] = count-1;
    do {
        uint16_t w = r->d[reg];
        w = (uint16_t)((w << 1) | (w >> 15));
        r->d[reg] = (r->d[reg] & 0xFFFF0000u) | w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (w & 1u);
        push_long(m, r, ret);
        sGl_0042D6(m, r);
        r->d[1] = (uint16_t)(r->d[1]-1);
    } while (r->d[1] != 0xFFFFu);
}

int Gl_004200(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->sr);                                /* 0x004200 */
    r->sr |= 0x700u;                                       /* 0x004202 */
    push_long(m, r, r->d[7]);                              /* 0x004206 */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    unsigned addr = r->d[0] & 63u;                         /* 0x00420A..0x00420C */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (addr << 10);     /* 0x004210 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x004212 */
    uint32_t a = r->a[5];
    eep_pins(m, a, rd8(m, a-0x5D56u) | 16u);               /* 0x004214..0x00421A */
    for (unsigned i = 0; i < 4; ++i) {                     /* 0x004222..0x004236 */
        r->d[0] = i & 1u;
        push_long(m, r, 0x4228u + 6*i);
        sGl_0042D6(m, r);
    }
    shift_bits(m, r, 7, 6, 0x4248);                        /* 0x00423A..0x004248 */
    shift_bits(m, r, 6, 16, 0x425A);                       /* 0x00424C..0x00425A */
    push_long(m, r, 0x4262);                               /* 0x00425E */
    wait_ready(m, r);
    uint32_t sp = r->a[7];
    r->d[0] = rd32(m, sp);                                 /* 0x004262 */
    r->d[1] = rd32(m, sp+4);
    r->d[6] = rd32(m, sp+8);
    r->d[7] = rd32(m, sp+12);
    r->sr = rd16(m, sp+16);                                /* 0x004266 */
    r->pc = rd32(m, sp+18);                                /* 0x004268 */
    r->a[7] += 22;
    return 0;
}
