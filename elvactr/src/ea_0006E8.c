/* ROM 0x0006E8: pop one byte from the 128-byte cue ring at A5-0x8000 read at
 * index word A5-0x7F7E (0x400082). When that index equals the write index at
 * A5-0x7F80 (0x400080) the ring is empty and it returns 0. Otherwise it clocks
 * the byte out of the serial EEPROM port 0x4A0013 through 0x000402 as the
 * 16-bit word (ring[index] << 1) | 0x200, advances the read index (wrapping
 * 0x80 -> 0) and returns 1.
 *
 *   0006E8  d0 = w(A5-0x7F7E) ; cmp.w A5-0x7F80 ; beq $71E (return 0)
 *   0006F2  push w(d0) ; a0 = A5-0x8000 ; d0 = byte (a0,d0.w) ; asl.w #1 ; ori.w #$200
 *   000702  push w(d0) ; bsr.w $402 ; addq.l #2,a7 ; d0 = (a7)+
 *   00070C  addq.w #1,d0 ; cmpi.w #$80,d0 ; bne ; moveq #0,d0
 *   000716  move.w d0,A5-0x7F7E ; moveq #1,d0 ; rts */
#include "ea_auto.h"

/* 0x000402: shift the 16-bit word pushed at 4(SP) out of the bit-banged
 * EEPROM port, MSB-first, ten bits: for each bit it drives the data line
 * (bit 0 of the latch at A5-0x7F36, 0x4000CA), clocks it low (bit 1 clear) and
 * high (bit 1 set), copying the latch to 0x4A0013 after every change.
 *
 *   000402  a0 = A5-0x7F36 ; a1 = 0x4A0013 ; d0 = w(4(a7)) ; d1 = 9
 *   000412  lsr.w #1,d0 ; bcs $41E
 *   000416  bclr.b #0,(a0) ; move.b (a0),(a1) ; bra $424
 *   00041E  bset.b #0,(a0) ; move.b (a0),(a1)
 *   000424  bclr.b #1,(a0) ; move.b (a0),(a1) ; bset.b #1,(a0) ; move.b (a0),(a1)
 *   000430  dbra d1,$412 ; rts */
static void sub_402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7F36u;                  /* 0x000402 lea -$7f36(a5),a0 */
    uint32_t a1 = 0x004A0013u;                        /* 0x000406 lea $4a0013.l,a1 */
    uint32_t d0 = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x00040C move.w $4(a7),d0 */
    uint32_t d1 = set_word(r->d[1], 9u);              /* 0x000410 moveq #$9,d1 */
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
        wr8(m, a1, b);                                 /* 0x000428 move.b (a0),(a1) */
        b = (uint8_t)(b | 0x02u);                      /* 0x00042A bset.b #1,(a0) */
        wr8(m, a0, b);
        wr8(m, a1, b);                                 /* 0x00042E move.b (a0),(a1) */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x000430 dbra d1,$412 */
        if ((uint16_t)d1 == 0xFFFFu)                    /* dbra exits on -1 */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x000434 rts */
}

int Ea_0006E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a0;

    d0 = set_word(r->d[0], rd16(m, a5 - 0x7F7Eu));    /* 0x0006E8 move.w -$7f7e(a5),d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F80u)) {       /* 0x0006EC cmp.w ; beq.b $71E */
        r->d[0] = 0u;                                  /* 0x00071E moveq #$0,d0 */
        r->a[7] += 4u;                                 /* 0x000720 rts */
        return 0;
    }

    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                     /* 0x0006F2 move.w d0,-(a7) */
    a0 = a5 - 0x8000u;                                 /* 0x0006F4 lea -$8000(a5),a0 */
    d0 = (d0 & 0xFFFFFF00u) |                          /* 0x0006F8 move.b (a0,d0.w),d0 */
         rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));  /* 0x0006FC asl.w #1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0200u)); /* 0x0006FE ori.w #$200,d0 */
    push_word(m, r, (uint16_t)d0);                     /* 0x000702 move.w d0,-(a7) */
    push_long(m, r, 0x000708u);                        /* 0x000704 bsr.w $402 */
    sub_402(m, r);
    r->a[7] += 2u;                                     /* 0x000708 addq.l #2,a7 */

    d0 = set_word(r->d[0], rd16(m, r->a[7]));          /* 0x00070A move.w (a7)+,d0 */
    r->a[7] += 2u;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));  /* 0x00070C addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                       /* 0x00070E cmpi.w #$80 ; bne */
        d0 = 0u;                                       /* 0x000714 moveq #$0,d0 */
    wr16(m, a5 - 0x7F7Eu, (uint16_t)d0);               /* 0x000716 move.w d0,-$7f7e(a5) */

    r->d[0] = 1u;                                      /* 0x00071A moveq #$1,d0 */
    r->a[7] += 4u;                                     /* 0x000720 rts */
    return 0;
}
