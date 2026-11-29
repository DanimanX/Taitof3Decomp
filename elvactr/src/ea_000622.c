/* ROM 0x000622: EEPROM command driver.  Queue the byte 0xE1, then the byte
 * 0xFF, into the 128-byte cue ring at A5-0x8000 (helper 0x00077C), then drain
 * the ring through 0x0006E8 until that reports empty (D0 = 0).
 *
 *   000622  move.b #$e1,-(a7) ; bsr.w $77c ; addq.l #2,a7
 *   00062C  move.b #$ff,-(a7) ; bsr.w $77c ; addq.l #2,a7
 *   000636  bsr.w  $6e8 ; tst.l d0 ; bne.b $636
 *   00063E  rts
 *
 * 0x0006E8 and 0x000402 are inlined here rather than called through
 * ea_auto.h: the accepted Ea_0006E8 models 0x000430 `dbra d1` as "stop when
 * the low word is already 0", which leaves D1 = 0; the ROM's DBcc decrements
 * first, so it leaves D1 = 0xFFFF.  This capture exercises the bit-bang loop,
 * so the difference is visible in D1 and the callee cannot be used as is. */
#include "ea_auto.h"

/* 0x000402: shift the 16-bit word pushed at 4(SP) out of the bit-banged
 * EEPROM port, MSB-first, ten bits: per bit it drives the data line (bit 0 of
 * the latch at A5-0x7F36, 0x4000CA), clocks it low (bit 1 clear) then high
 * (bit 1 set), copying the latch to 0x4A0013 after every change.  D1 ends as
 * 0xFFFF, the value DBcc leaves. */
static void s_402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7F36u;                   /* 0x000402 lea -$7f36(a5),a0 */
    uint32_t a1 = 0x004A0013u;                         /* 0x000406 lea $4a0013.l,a1 */
    uint32_t d0 = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x00040C move.w $4(a7),d0 */
    uint32_t d1 = 9u;                                  /* 0x000410 moveq #$9,d1 */
    uint8_t b;

    for (;;) {
        int carry = (int)((uint16_t)d0 & 1u);          /* 0x000412 lsr.w #1,d0 ; bcs */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 1));
        b = rd8(m, a0);
        if (carry)
            b = (uint8_t)(b | 0x01u);                  /* 0x00041E bset.b #0 */
        else
            b = (uint8_t)(b & ~0x01u);                 /* 0x000416 bclr.b #0 */
        wr8(m, a0, b);                                 /* 0x00041A/0x000422 move.b (a0),(a1) */
        wr8(m, a1, b);
        b = (uint8_t)(b & ~0x02u);                     /* 0x000424 bclr.b #1,(a0) */
        wr8(m, a0, b);
        wr8(m, a1, b);                                 /* 0x000428 */
        b = (uint8_t)(b | 0x02u);                      /* 0x00042A bset.b #1,(a0) */
        wr8(m, a0, b);
        wr8(m, a1, b);                                 /* 0x00042E */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u); /* 0x000430 dbra d1,$412 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;                                      /* 0x0000FFFF */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x000434 rts */
}

/* 0x0006E8: if the read index A5-0x7F7E equals the write index A5-0x7F80 the
 * ring is empty and D0 = 0.  Otherwise clock cue[read] out through 0x000402 as
 * the word (cue[read] << 1) | 0x200, advance the read index (0x80 -> 0) and
 * return D0 = 1. */
static void s_6e8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 - 0x7F7Eu)); /* 0x0006E8 */
    uint32_t a0;

    if ((uint16_t)d0 == rd16(m, a5 - 0x7F80u)) {       /* 0x0006EC cmp.w ; beq.b $71e */
        r->d[0] = 0u;                                  /* 0x00071E moveq #$0,d0 */
        r->a[7] += 4u;
        return;
    }

    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                     /* 0x0006F2 move.w d0,-(a7) */
    a0 = a5 - 0x8000u;                                 /* 0x0006F4 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + (uint32_t)(int16_t)(uint16_t)d0); /* 0x0006F8 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));  /* 0x0006FC asl.w #1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0200u)); /* 0x0006FE ori.w #$200,d0 */
    push_word(m, r, (uint16_t)d0);                     /* 0x000702 move.w d0,-(a7) */
    push_long(m, r, 0x000708u);                        /* 0x000704 bsr.w $402 */
    s_402(m, r);
    r->a[7] += 2u;                                     /* 0x000708 addq.l #2,a7 */

    d0 = set_word(r->d[0], rd16(m, r->a[7]));          /* 0x00070A move.w (a7)+,d0 */
    r->a[7] += 2u;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));  /* 0x00070C addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                       /* 0x00070E cmpi.w #$80 ; bne */
        d0 = 0u;                                       /* 0x000714 moveq #$0,d0 */
    wr16(m, a5 - 0x7F7Eu, (uint16_t)d0);               /* 0x000716 */

    r->d[0] = 1u;                                      /* 0x00071A moveq #$1,d0 */
    r->a[7] += 4u;                                     /* 0x000720 rts */
}

/* 0x00077C: append the byte pushed at 4(SP) to the cue ring at A5-0x8000 using
 * the write index word at A5-0x7F80 (wrapping 0x80 -> 0); returns 1 in D0, or
 * 0 (and no store) when the advanced index equals the read index A5-0x7F7E. */
static void s_77c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b = rd8(m, r->a[7] + 4u);                  /* 0x000784 move.b $4(a7),(a0,d0.w) */
    uint16_t d0 = rd16(m, a5 - 0x7F80u);               /* 0x000780 */

    r->a[0] = a5 - 0x8000u;                            /* 0x00077C lea.l -$8000(a5),a0 */
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0, b);
    d0 = (uint16_t)(d0 + 1u);                          /* 0x00078A addq.w #1,d0 */
    if (d0 == 0x80u)                                   /* 0x00078C cmpi.w #$80,d0 */
        d0 = 0u;                                       /* 0x000792 moveq #$0,d0 */
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {                 /* 0x000794 cmp.w -$7f7e(a5),d0 */
        r->d[0] = 0u;                                  /* 0x00079A moveq #$0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0);                     /* 0x00079E */
        r->d[0] = 1u;                                  /* 0x0007A2 moveq #$1,d0 */
    }
    r->a[7] += 4u;                                     /* 0x0007A4 rts */
}

int Ea_000622(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                     /* 0x000622 move.b #$e1,-(a7) */
    wr8(m, r->a[7], 0xE1u);
    push_long(m, r, 0x00062Au);                        /* 0x000626 bsr.w $77C */
    s_77c(m, r);
    r->a[7] += 2u;                                     /* 0x00062A addq.l #2,a7 */

    r->a[7] -= 2u;                                     /* 0x00062C move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000634u);                        /* 0x000630 bsr.w $77C */
    s_77c(m, r);
    r->a[7] += 2u;                                     /* 0x000634 addq.l #2,a7 */

    do {
        push_long(m, r, 0x00063Au);                    /* 0x000636 bsr.w $6E8 */
        s_6e8(m, r);
    } while (r->d[0] != 0u);                           /* 0x00063A tst.l d0 / bne */

    r->a[7] += 4u;                                     /* 0x00063E rts */
    return 0;
}
