/* ROM 0x0ECE4C: EEPROM command/busy-wait cycle: clears the busy byte at
 * A5-0x7E63, drops the 93C46 chip select (bit 4 of the pin latch at
 * A5-0x7E64) and clocks two zero bits, raises CS and clocks 3751 zero bits,
 * samples one DO bit (0x4A0001 bit 0) and sets the busy byte when it is 0,
 * then clocks one more zero bit and drops CS again. */
#include "bb_auto.h"

/* ROM 0x0ECF14: drive the 0x4A0000 latch with D0.w and burn ~14 cycles. */
static void h_0ECF14(const f3mem_t *m, f3regs_t *r)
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
static void h_0ECEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[1]);                     /* 0x0ECEB8 movem.l D1,-(A7) */
    if ((r->d[0] & 0xFFFFu) != 0u) {              /* 0x0ECEBC tst.w D0 ; bne */
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x04u); /* 0x0ECED0 bset.b #2 */
        wr8(m, a5 - 0x7E64u, pins);
        wr8(m, 0x4A0013u, pins);                  /* 0x0ECED6 move.b -$7e64(a5),$4A0013 */
    } else {
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x04u); /* 0x0ECEC0 bclr.b #2 */
        wr8(m, a5 - 0x7E64u, pins);
        wr8(m, 0x4A0013u, pins);                  /* 0x0ECEC6 */
    }
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x08u); /* 0x0ECEE0 bset.b #3 */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECEE6 */
    push_long(m, r, 0x0ECEF0u);                   /* 0x0ECEEE bsr.b $0ECF14 */
    h_0ECF14(m, r);
    r->d[0] = 0u;                                 /* 0x0ECEF0 moveq #0,D0 */
    if (rd8(m, 0x4A0001u) & 0x01u)                /* 0x0ECEF2 btst.b #0,$4A0001 */
        r->d[0] = 1u;                             /* 0x0ECEFC moveq #1,D0 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x08u); /* 0x0ECEFE bclr.b #3 */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECF04 */
    push_long(m, r, 0x0ECF0Eu);                   /* 0x0ECF0C bsr.b $0ECF14 */
    h_0ECF14(m, r);
    r->d[1] = rd32(m, r->a[7]);                   /* 0x0ECF0E movem.l (A7)+,D1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECF12 rts */
}

int Bb_0ECE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t count;

    push_long(m, r, r->d[1]);                     /* 0x0ECE4C movem.l D0-D1,-(A7) */
    push_long(m, r, r->d[0]);
    wr8(m, a5 - 0x7E63u, 0x00u);                  /* 0x0ECE50 sf.b -$7e63(a5) */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE54 bclr.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECE5A move.b -$7e64(a5),$4A0013 */
    r->d[0] = 0u;                                 /* 0x0ECE62 moveq #0,D0 */
    push_long(m, r, 0x0ECE68u);                   /* 0x0ECE64 jsr $0ECEB8(pc) */
    h_0ECEB8(m, r);
    r->d[0] = 0u;                                 /* 0x0ECE68 moveq #0,D0 */
    push_long(m, r, 0x0ECE6Eu);                   /* 0x0ECE6A jsr $0ECEB8(pc) */
    h_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECE6E bset.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECE74 move.b -$7e64(a5),$4A0013 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0EA6u;  /* 0x0ECE7C move.w #$ea6,D1 */
    for (;;) {                                    /* 0x0ECE86 dbra D1,$0ECE80 */
        r->d[0] = 0u;                             /* 0x0ECE80 moveq #0,D0 */
        push_long(m, r, 0x0ECE86u);               /* 0x0ECE82 jsr $0ECEB8(pc) */
        h_0ECEB8(m, r);
        count = (uint16_t)(r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                 /* 0x0ECE8A moveq #0,D0 */
    push_long(m, r, 0x0ECE90u);                   /* 0x0ECE8C jsr $0ECEB8(pc) */
    h_0ECEB8(m, r);
    if ((r->d[0] & 0xFFFFu) == 0u)                /* 0x0ECE90 tst.w D0 ; 0x0ECE92 bne */
        wr8(m, a5 - 0x7E63u, 0xFFu);              /* 0x0ECE94 st.b -$7e63(a5) */
    r->d[0] = 0u;                                 /* 0x0ECE98 moveq #0,D0 */
    push_long(m, r, 0x0ECE9Eu);                   /* 0x0ECE9A jsr $0ECEB8(pc) */
    h_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE9E bclr.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECEA4 move.b -$7e64(a5),$4A0013 */
    r->d[0] = 0u;                                 /* 0x0ECEAC moveq #0,D0 */
    push_long(m, r, 0x0ECEB2u);                   /* 0x0ECEAE jsr $0ECEB8(pc) */
    h_0ECEB8(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECEB2 movem.l (A7)+,D0-D1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                /* 0x0ECEB6 rts */
    return 0;
}
