/* ROM 0x004114: Send the EEPROM write-enable command and deassert chip select. */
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

int Gl_004114(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t d7w;

    push_word(m, r, r->sr);                                            /* 0x004114 move.w sr, -(a7) */
    r->sr |= 0x0700u;                                                  /* 0x004116 ori.w #$700, sr */
    push_long(m, r, r->d[7]);                                          /* 0x00411A movem.l d0-d1/d7, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) | 0x10u);                    /* 0x00411E bset.b #$4, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004124 */

    d7w = 0x4C00u;                                                     /* 0x00412C move.w #$4c00, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

    r->d[1] = 0x0000000Au;                                             /* 0x004130 moveq #$a, d1 */
    for (unsigned i = 0; i < 11u; ++i) {                               /* 0x004132..0x00413E */
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                    /* 0x004132 rol.w #$1, d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);                /* 0x004134..0x004136 */
        push_long(m, r, 0x0000413Eu);                                  /* 0x00413A jsr $42d6(pc) */
        sGl_0042D6(m, r);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(10u - i - 1u);  /* 0x00413E dbra d1, $4132 */
    }

    pins = (uint8_t)(rd8(m, a5 - 0x5D56u) & ~0x10u);                   /* 0x004142 bclr.b #$4, -$5d56(a5) */
    eep_pins(m, a5, pins);                                             /* 0x004148 */

    r->d[0] = 0u;                                                      /* 0x004150 moveq #$0, d0 */
    push_long(m, r, 0x00004156u);                                      /* 0x004152 jsr $42d6(pc) */
    sGl_0042D6(m, r);

    r->d[0] = rd32(m, r->a[7]);                                        /* 0x004156 movem.l (a7)+, d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->sr = rd16(m, r->a[7]);                                          /* 0x00415A move.w (a7)+, sr */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                     /* 0x00415C rts */
    return 0;
}
