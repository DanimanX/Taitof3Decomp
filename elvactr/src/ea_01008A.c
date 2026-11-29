/* ROM 0x01008A: the power-on RAM clear (the boot code jumps here from
 * 0x010080; A4 = 0x01008A). It wipes the whole 128 KiB of Work RAM, resets
 * two video words and clears the 0x1000-byte tile plane at 0x621000:
 *
 *   01008A  A0 = 0x400000 ; D0 = 0x20000 ; D0 >>= 2 ; D1 = 0
 *   01009A  loop 0x8000: byte 0x4A0000 = 0 ; long (A0)+ = D1 ; D0-- / bne
 *   0100A8  word(A5-0x7F14) = 0x80 ; byte(A5-0x7F33) = 0
 *   0100B4  A0 = 0x621000 ; word (A0)+ = 0xF0
 *   0100BE  D0.w = 0x1000 >> 1 - 2 = 0x7FE ; D1 = 0
 *   0100C8  loop: byte 0x4A0000 = 0 ; word (A0)+ = D1 ; dbra D0
 *   0100D6  jsr 0x00622C .. jsr 0x00084C ; jmp 0x001366 (outside this
 *           segment: the capture stops at 0x0100D6, the first callee)
 *
 * The capture injects the routine from the attract/play hook, stops at
 * 0x0100D6 (F3_INJECT_ABORT, F3_NOIRQ so no VBlank lands in the pair) and
 * compares the fully cleared Work RAM. F3_FRAMEVAR=0 is required: the routine
 * clears the game's own frame counter at 0x400142, which would otherwise make
 * the pair look like it crossed a frame and be skipped. */
#include "ea_auto.h"

int Ea_01008A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00400000u;
    uint32_t d0 = 0x00020000u, d1 = 0u;
    uint32_t i, n;

    /* 0x01008A lea.l $400000.l,a0 ; 0x010090/0x010096 D0 = 0x20000 >> 2 */
    d0 >>= 2;
    /* 0x010098 moveq #$0,d1 */
    /* 0x01009A..0x0100A6: clear Work RAM, one long per iteration (the byte
     * store to 0x4A0000 is the watchdog/?? port kick that pairs with it) */
    n = d0;
    for (i = 0u; i < n; i++) {
        wr8(m, 0x004A0000u, 0u);                   /* 0x01009A move.b #0,$4a0000 */
        wr32(m, a0, d1);                           /* 0x0100A2 move.l d1,(a0)+ */
        a0 += 4u;
    }
    /* 0x0100A8 move.w #$80,-$7f14(a5) */
    wr16(m, a5 - 0x7F14u, 0x0080u);
    /* 0x0100AE move.b #$0,-$7f33(a5) */
    wr8(m, a5 - 0x7F33u, 0u);

    /* 0x0100B4 lea.l $621000.l,a0 ; 0x0100BA move.w #$f0,(a0)+ */
    a0 = 0x00621000u;
    wr16(m, a0, 0x00F0u);
    a0 += 2u;

    /* 0x0100BE move.w #$1000,d0 ; 0x0100C2 lsr.w #$1 ; 0x0100C4 subq.w #$2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0x1000u >> 1);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 2u);
    d1 = 0u;                                       /* 0x0100C6 moveq #$0,d1 */

    /* 0x0100C8..0x0100D2: clear the tile plane, one word per iteration */
    for (;;) {
        wr8(m, 0x004A0000u, 0u);                   /* 0x0100C8 move.b #0,$4a0000 */
        wr16(m, a0, (uint16_t)d1);                 /* 0x0100D0 move.w d1,(a0)+ */
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* dbra */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    /* 0x0100D6 jsr $622c is the exit PC of the capture; the remaining callees
     * (0x00622C .. 0x00084C) and jmp 0x001366 are outside this segment. */
    return 0;
}
