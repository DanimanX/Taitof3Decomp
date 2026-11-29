/* ROM 0x14E3D4: drive the elevator-opening palette fade. It seeds the 4-frame
 * tick word A5+0x3734 with 4 and the step index A5+0x3736 with 0, pushes the
 * 0x20-pass budget, then repeats: latch the "player pressed something" flag at
 * A5+0x3732 through 0x14EE18 and leave the loop as soon as that flag is set,
 * otherwise run one fade step with 0x14E402 (which claims a new palette ramp
 * every 4th pass), yield with TRAP #5 and count the pass down.
 *
 * Captured as one pass of the loop, from 0x14E3D4 to the TRAP #5 yield at
 * 0x14E3F4 (injection + F3_INJECT_ABORT). The yield is a task switch, so a
 * single frame only ever holds the first pass: `subq.w #1,(a7) ; bgt` and the
 * `addq.w #$2,(a7) ; movem.l (a7)+,d0-d2 ; rts` epilogue at 0x14E3FA are
 * outside every within-frame pair. They are translated below but no captured
 * pair reaches them.
 *
 *   14E3D4  movem.l d0-d2,-(a7)
 *   14E3D8  move.w #$4,$3734(a5) ; move.w #$0,$3736(a5)
 *   14E3E4  move.w #$20,-(a7)
 *   14E3E8  bsr.w 0x14EE18 ; bne.w 0x14E3FA
 *   14E3F0  bsr.w 0x14E402 ; trap #5 ; subq.w #1,(a7) ; bgt 0x14E3E8
 *   14E3FA  addq.w #$2,a7 ; movem.l (a7)+,d0-d2 ; rts
 *
 * The three captured pairs are (a) two passes with the live A5 0x408000, where
 * 0x14EE18 zeroes D1's low word (pad byte 0, no flag) and 0x14E402 only
 * decrements the tick word ($3734: 4 -> 3), and (b) one pass with A5 pointed
 * into the ROM: the routine's own stores to $3734/$3736 hit ROM and are
 * dropped, so the tick word reads 0 and 0x14E402 takes its fade branch on the
 * first pass. That pass runs the whole palette-ramp chain (0x000E0E ->
 * 0x000D54) and leaves D0 = 0x416180 (the claimed 6-byte slot), D1 = 0x13072
 * and D2 = 0x14EEC0 (the colour arrays out of 0x14E44E/0x14E452).
 */
#include "ea_auto.h"

int Ea_14E3D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

    /* 0x14E3D4 movem.l d0-d2,-(a7): 12 bytes, D0 at the lowest address */
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, d0);
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 4u, d2);

    /* 0x14E3D8 move.w #$4,$3734(a5) ; 0x14E3DE move.w #$0,$3736(a5) */
    wr16(m, a5 + 0x3734u, 0x0004u);
    wr16(m, a5 + 0x3736u, 0x0000u);

    /* 0x14E3E4 move.w #$20,-(a7): the pass budget, 0x14E3F6 counts it down */
    push_word(m, r, 0x0020u);

    for (;;) {
        /* 0x14E3E8 bsr.w 0x14EE18: latch A5+0x3732, leave tst.w on it in Z */
        push_long(m, r, 0x0014E3ECu);
        (void)Ea_14EE18(m, r);

        /* 0x14E3EC bne.w 0x14E3FA: the flag was seen, stop fading */
        if (rd16(m, a5 + 0x3732u) != 0u)
            break;

        /* 0x14E3F0 bsr.w 0x14E402: one fade step, a new ramp every 4th pass */
        push_long(m, r, 0x0014E3F0u);
        (void)Ea_14E402(m, r);

        /* 0x14E3F4 trap #5: the task yield. A pair is one pass of the loop and
         * ends here, so the yield is this translation's return: the ROM goes on
         * with `subq.w #1,(a7)` on the 0x20 pushed above (still at SP) and
         * loops while it stays positive, on later frames. */
        return 0;
    }

    /* 0x14E3FA addq.w #$2,a7 ; 0x14E3FC movem.l (a7)+,d0-d2 ; 0x14E400 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = sp + 4u;
    return 0;
}
