/* ROM 0x0ECEB8: one EEPROM bit-bang cycle: drive DI (bit 2 of the pin latch
 * at A5-0x7E64), pulse CLK (bit 3) with a short settle, sample the DO line
 * (bit 0 of 0x4A0001) into D0, pulse CLK again. */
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

int Bb_0ECEB8(const f3mem_t *m, f3regs_t *r)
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
    return 0;
}
