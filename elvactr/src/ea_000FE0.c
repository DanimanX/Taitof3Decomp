/* ROM 0x000FE0: per-VBlank frame service. Saves D0-D7/A0-A6 (60 bytes), runs
 * the frame services 0x00123E, 0x00104A (JAMMA input latch), 0x0008EC,
 * 0x000C0C and 0x0006E8, then reads the frame counter word at A5-0x7EBE
 * (0x400142) into D0 and bumps it -- but the movem restore then puts D0 back,
 * so the counter (not D0) is the only trace of that step. The save block is
 * restored, so only Work RAM (and the services' own writes) survives the call.
 *
 *   000FE0  movem.l d0-d7/a0-a6,-(a7)         48E7 FFFE
 *   000FE4  jsr $123e.w
 *   000FE8  jsr $104a.w
 *   000FEC  jsr $08ec.w
 *   000FF0  jsr $0c0c.w
 *   000FF4  jsr $06e8.w
 *   000FF8  move.w -$7ebe(a5),d0              302D 8142
 *   000FFC  addq.w #1,-$7ebe(a5)              526D 8142
 *   001000  movem.l (a7)+,d0-d7/a0-a6         4CDF 7FFF
 *   001004  rts
 *
 * The predecrement mask is stored reversed (bit0 = A7), so FFFE selects
 * D0-D7/A0-A6: A6 is written first at entry SP-4 and D0 last at entry SP-60.
 * The postincrement restore reads D0 from the block base and A6 from base+56;
 * A7 is not in the list.
 *
 * Segment capture (SEG=1): the call runs from 0x000FE0 to the rts at 0x001004
 * within one frame, so the exit compared is the popped return address, which
 * is the instruction after the `jsr $0fe0` in the frame handler 0x0017D8:
 * 0x001818 (warm path) or 0x001806 (cold path). Both come from the stack. */
#include "ea_auto.h"

/* ROM 0x00104A (untranslated callee): clear the JAMMA output latch, copy the
 * two EEPROM control bytes, shift the six 4-byte input slots one byte down
 * (base+0 -> base+2), then rebuild each slot's byte 0 from the 0x4A0000
 * input ports and hand over to 0x001160.
 *
 *   00104A  moveq #0,d0 ; 00104C move.b d0,$4a0000.l
 *   001052  move.b -$7f38(a5),$4a0004.l     (EEPROM DO/CLK)
 *   00105A  move.b -$7f37(a5),$4a0014.l     (EEPROM CS)
 *   001062  move.b -$7f50(a5),-$7f4e(a5)    001068  -$7f4c -> -$7f4a
 *   00106E  move.b -$7f48(a5),-$7f46(a5)    001074  -$7f44 -> -$7f42
 *   00107A  move.b -$7f40(a5),-$7f3e(a5)    001080  -$7f3c -> -$7f3a
 *   001086..0010AC  slot -0x7F48 (P1 buttons)   0010B0..0010D2  slot -0x7F44
 *   0010D6..0010FC  slot -0x7F40 (P2 buttons)   001100..001120  slot -0x7F3C
 *   001124..00113A  slot -0x7F4C (system)       00113E..001156  slot -0x7F50
 *   00115A  jsr $1160.w ; 00115E rts
 *
 * The byte at base+1 and base+3 of each slot is never touched: byte 0 is the
 * new sample, byte 2 the previous one. All bit work is .b on D0/D1; D0 was
 * cleared by the 00104A moveq and D1 only ever has its low byte replaced, so
 * D1's top 24 bits stay as they entered.
 *
 * 0x4A0000 is the write-only JAMMA output latch; its reads return the input
 * window, so the 0x00104C `move.b d0,$4a0000` does not change what 0x00113E
 * reads back. The harness serves the 0x4A0000 window as one flat port image
 * (F3_PORTS), where that write would clobber the port, so the P1 low nibble
 * is sampled first (the value hardware returns at 0x00113E) and reused. */
static void s_00104A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0, d1;
    uint8_t p00 = rd8(m, 0x4A0000u);           /* 0x4A0000 input, see above */

    r->d[0] = 0u;                                            /* 0x00104A moveq #0,d0 */
    wr8(m, 0x4A0000u, 0u);                                   /* 0x00104C move.b d0,$4a0000.l */
    wr8(m, 0x4A0004u, rd8(m, a5 - 0x7F38u));                 /* 0x001052 */
    wr8(m, 0x4A0014u, rd8(m, a5 - 0x7F37u));                 /* 0x00105A */

    wr8(m, a5 - 0x7F4Eu, rd8(m, a5 - 0x7F50u));              /* 0x001062 */
    wr8(m, a5 - 0x7F4Au, rd8(m, a5 - 0x7F4Cu));              /* 0x001068 */
    wr8(m, a5 - 0x7F46u, rd8(m, a5 - 0x7F48u));              /* 0x00106E */
    wr8(m, a5 - 0x7F42u, rd8(m, a5 - 0x7F44u));              /* 0x001074 */
    wr8(m, a5 - 0x7F3Eu, rd8(m, a5 - 0x7F40u));              /* 0x00107A */
    wr8(m, a5 - 0x7F3Au, rd8(m, a5 - 0x7F3Cu));              /* 0x001080 */

    /* 0x001086: slot -0x7F48 = ((p03 << 4) & 0x70) | (p07 & 0x0F) |
     *           ((p02 & 0x10) << 3) */
    d0 = (uint8_t)(rd8(m, 0x4A0003u) << 4);                   /* 0x001086 move.b */
    d0 &= 0x70u;                                              /* 0x00108C lsl.b #4, 0x00108E andi.b */
    d1 = (uint8_t)(rd8(m, 0x4A0007u) & 0x0Fu);                /* 0x001092/0x001098 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x00109C or.b */
    d1 = (uint8_t)(rd8(m, 0x4A0002u) & 0x10u);                /* 0x00109E/0x0010A4 */
    d1 = (uint8_t)(d1 << 3);                                  /* 0x0010A8 lsl.b #3 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x0010AA or.b */
    wr8(m, a5 - 0x7F48u, d0);                                 /* 0x0010AC */

    /* 0x0010B0: slot -0x7F44 = (p03 & 0x70) | (p07 >> 4) |
     *           ((p02 & 0x20) << 2) */
    d0 = (uint8_t)(rd8(m, 0x4A0003u) & 0x70u);                /* 0x0010B0/0x0010B6 */
    d1 = (uint8_t)(rd8(m, 0x4A0007u) >> 4);                   /* 0x0010BA/0x0010C0 lsr.b #4 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x0010C2 */
    d1 = (uint8_t)(rd8(m, 0x4A0002u) & 0x20u);                /* 0x0010C4/0x0010CA */
    d1 = (uint8_t)(d1 << 2);                                  /* 0x0010CE lsl.b #2 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x0010D0 */
    wr8(m, a5 - 0x7F44u, d0);                                 /* 0x0010D2 */

    /* 0x0010D6: slot -0x7F40 = ((p12 << 4) & 0x70) | (p17 & 0x0F) |
     *           ((p02 & 0x40) << 1) */
    d0 = (uint8_t)(rd8(m, 0x4A0012u) << 4);                   /* 0x0010D6 */
    d0 &= 0x70u;                                              /* 0x0010DC lsl.b #4, 0x0010DE andi.b */
    d1 = (uint8_t)(rd8(m, 0x4A0017u) & 0x0Fu);                /* 0x0010E2/0x0010E8 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x0010EC */
    d1 = (uint8_t)(rd8(m, 0x4A0002u) & 0x40u);                /* 0x0010EE/0x0010F4 */
    d1 = (uint8_t)(d1 << 1);                                  /* 0x0010F8 lsl.b #1 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x0010FA */
    wr8(m, a5 - 0x7F40u, d0);                                 /* 0x0010FC */

    /* 0x001100: slot -0x7F3C = (p12 & 0x70) | (p17 >> 4) | (p02 & 0x80) */
    d0 = (uint8_t)(rd8(m, 0x4A0012u) & 0x70u);                /* 0x001100/0x001106 */
    d1 = (uint8_t)(rd8(m, 0x4A0017u) >> 4);                   /* 0x00110A/0x001110 lsr.b #4 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x001112 */
    d1 = (uint8_t)(rd8(m, 0x4A0002u) & 0x80u);                /* 0x001114/0x00111A */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x00111E */
    wr8(m, a5 - 0x7F3Cu, d0);                                 /* 0x001120 */

    /* 0x001124: slot -0x7F4C = (p01 & 0xF0) | (p02 & 0x0F) */
    d0 = (uint8_t)(rd8(m, 0x4A0001u) & 0xF0u);                /* 0x001124/0x00112A */
    d1 = (uint8_t)(rd8(m, 0x4A0002u) & 0x0Fu);                /* 0x00112E/0x001134 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x001138 */
    wr8(m, a5 - 0x7F4Cu, d0);                                 /* 0x00113A */

    /* 0x00113E: slot -0x7F50 = (p00 & 0x0F) | ((p01 & 0x02) << 3) */
    d0 = (uint8_t)(p00 & 0x0Fu);                              /* 0x00113E/0x001144 */
    d1 = (uint8_t)(rd8(m, 0x4A0001u) & 0x02u);                /* 0x001148/0x00114E */
    d1 = (uint8_t)(d1 << 3);                                  /* 0x001152 lsl.b #3 */
    d0 = (uint8_t)(d0 | d1);                                  /* 0x001154 */
    wr8(m, a5 - 0x7F50u, d0);                                 /* 0x001156 */

    r->d[0] = (uint32_t)d0;                        /* .b ops since the moveq: top 24 = 0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)d1;

    push_long(m, r, 0x00115Eu);                              /* 0x00115A jsr $1160.w */
    Ea_001160(m, r);                                         /* pops 0x00115E */
    r->a[7] += 4u;                                           /* 0x00115E rts */
}

int Ea_000FE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t base;
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x000FE0 movem.l d0-d7/a0-a6,-(a7): 60 bytes below the entry SP, the
     * highest register at the lowest address. */
    r->a[7] = sp - 60u;
    base = r->a[7];
    wr32(m, base + 56u, r->a[6]);
    wr32(m, base + 52u, r->a[5]);
    wr32(m, base + 48u, r->a[4]);
    wr32(m, base + 44u, r->a[3]);
    wr32(m, base + 40u, r->a[2]);
    wr32(m, base + 36u, r->a[1]);
    wr32(m, base + 32u, r->a[0]);
    wr32(m, base + 28u, r->d[7]);
    wr32(m, base + 24u, r->d[6]);
    wr32(m, base + 20u, r->d[5]);
    wr32(m, base + 16u, r->d[4]);
    wr32(m, base + 12u, r->d[3]);
    wr32(m, base + 8u, r->d[2]);
    wr32(m, base + 4u, r->d[1]);
    wr32(m, base + 0u, r->d[0]);

    push_long(m, r, 0x000FE8u);                     /* 0x000FE4 jsr $123e.w */
    Ea_00123E(m, r);

    push_long(m, r, 0x000FECu);                     /* 0x000FE8 jsr $104a.w */
    s_00104A(m, r);

    push_long(m, r, 0x000FF0u);                     /* 0x000FEC jsr $08ec.w */
    if (Ea_0008EC(m, r) != 0) return -1;

    push_long(m, r, 0x000FF4u);                     /* 0x000FF0 jsr $0c0c.w */
    Ea_000C0C(m, r);

    push_long(m, r, 0x000FF8u);                     /* 0x000FF4 jsr $06e8.w */
    Ea_0006E8(m, r);

    /* 0x000FF8 move.w -$7ebe(a5),d0 ; 0x000FFC addq.w #1,-$7ebe(a5) */
    w = rd16(m, a5 - 0x7EBEu);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a5 - 0x7EBEu, (uint16_t)(w + 1u));

    /* 0x001000 movem.l (a7)+,d0-d7/a0-a6: D0 from the block base, A6 at +56.
     * The block is exactly the 60 bytes saved above, so this restores the
     * entry registers (D0's frame-counter word is overwritten by the restore). */
    r->d[0] = rd32(m, base + 0u);
    r->d[1] = rd32(m, base + 4u);
    r->d[2] = rd32(m, base + 8u);
    r->d[3] = rd32(m, base + 12u);
    r->d[4] = rd32(m, base + 16u);
    r->d[5] = rd32(m, base + 20u);
    r->d[6] = rd32(m, base + 24u);
    r->d[7] = rd32(m, base + 28u);
    r->a[0] = rd32(m, base + 32u);
    r->a[1] = rd32(m, base + 36u);
    r->a[2] = rd32(m, base + 40u);
    r->a[3] = rd32(m, base + 44u);
    r->a[4] = rd32(m, base + 48u);
    r->a[5] = rd32(m, base + 52u);
    r->a[6] = rd32(m, base + 56u);

    /* 0x001004 rts: pop the frame handler's return address (0x001818 warm /
     * 0x001806 cold) and report it as the segment's exit PC. */
    r->pc = rd32(m, sp);
    r->a[7] = sp + 4u;
    return 0;
}
