/* ROM 0x0030D2: "note on" tail of the sound handler. A0 is the sound record.
 * It arms the volume ramp (A5-0x7E1C = -1, A5-0x7E1A = 0), copies record byte 1
 * into the ramp speed A5-0x7E19, lets 0x003706 recompute the ramp volume byte
 * A5-0x7E18, queues a 6-byte $068E command block at A5-0x7E2C through 0x002E8C,
 * then writes record byte 5 through the first long popped from the stack and
 * the note duration (record byte 6 sign-extended; 0 -> 1, then *60 unless
 * negative) through the second one:
 *
 *   0030D2  move.w #$ffff,-$7e1c(a5) ; clr.w -$7e1a(a5)
 *   0030DC  move.b $1(a0),-$7e19(a5) ; bsr.w $3706
 *   0030E6  lea.l -$7e2c(a5),a2 ; (a2)+ = w $068e, then the bytes (a0),
 *           $2(a0), $5(a0) and -$7e18(a5)
 *   0030FC  bsr.w $2e8c
 *   003100  a2 = (a7)+ ; (a2) = $5(a0)
 *   003106  a2 = (a7)+ ; moveq #0,d0 ; move.b $6(a0),d0 ; ext.w d0
 *   003110  bmi.b $311a ; bne.b $3116 ; moveq #$1,d0 ; muls.w #$3c,d0
 *   00311A  move.w d0,(a2) ; rts
 *
 * Stack: the two destination pointers sit on the stack when this routine
 * starts and it pops both of them itself ((a7)+ twice); its rts then pops the
 * return address. Both callees are already translated.
 *
 * Segment: neither callee yields (0x003706 and 0x002E8C are leaf code), so the
 * whole body is one segment that runs from the entry to the rts at 0x311C.
 * Capture: F3_INJECT=0030D2 at hook 0x0105B8, F3_EXIT=00311C F3_EXITPC=1,
 * F3_NOIRQ=1, state P_play3500 (elvactr/work/ram/fn_0030D2). The post is taken
 * at the rts, so SP = entry SP + 8 (both pops done) and PC = 0x311C. */
#include "ea_auto.h"

int Ea_0030D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a2;
    uint32_t d0;
    uint8_t note;

    /* 0x0030D2/0x0030D8: arm the ramp and set the speed byte before 0x003706
     * reads them back. */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                   /* 0030D2 move.w #$ffff,-$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                        /* 0030D8 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, rd8(m, r->a[0] + 0x0001u));  /* 0030DC move.b $1(a0),-$7e19(a5) */

    /* 0x0030E2 bsr.w $3706: recompute the ramp volume byte A5-0x7E18. */
    push_long(m, r, 0x000030E6u);
    Ea_003706(m, r);

    /* 0x0030E6 lea.l -$7e2c(a5),a2: command word $068E then four bytes, all
     * stored through (a2)+. */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x068Eu);                             /* 0030EA move.w #$68e,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, r->a[0]));                      /* 0030EE move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[0] + 0x0002u));            /* 0030F0 move.b $2(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[0] + 0x0005u));            /* 0030F4 move.b $5(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));                 /* 0030F8 move.b -$7e18(a5),(a2)+ */
    a2 += 1u;
    r->a[2] = a2;                                     /* A2 = A5-0x7E26 */

    /* 0x0030FC bsr.w $2e8c: copy the block out (it re-reads it from A5-0x7E2C). */
    push_long(m, r, 0x00003100u);
    Ea_002E8C(m, r);

    /* 0x003100/0x003102: first popped long is a pointer; record byte 5 <- it. */
    a2 = rd32(m, r->a[7]);                            /* 003100 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, r->a[0] + 0x0005u));            /* 003102 move.b $5(a0),(a2) */

    /* 0x003106: second popped long is the note-duration destination. */
    a2 = rd32(m, r->a[7]);                            /* 003106 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    /* 0x003108 moveq #0,d0 clears all 32 bits; 00310A move.b loads the low byte
     * and 00310E ext.w sign-extends it into d0.w (the high word stays 0). */
    note = rd8(m, r->a[0] + 0x0006u);
    d0 = (uint32_t)(uint16_t)(int16_t)(int8_t)note;

    if (!(note & 0x80u)) {                            /* 003110 bmi.b $311a */
        if (note == 0u)                               /* 003112 bne.b $3116 */
            d0 = 1u;                                  /* 003114 moveq #$1,d0 */
        d0 = (uint32_t)((int32_t)(int16_t)d0 * 0x003C); /* 003116 muls.w #$3c,d0 */
    }

    r->d[0] = d0;                                     /* muls.w writes all 32 bits */
    wr16(m, a2, (uint16_t)d0);                        /* 00311A move.w d0,(a2) */
    r->pc = 0x00311Cu;                                /* 00311C rts: the exit PC reached */
    return 0;
}
