/* ROM 0x0E9198: boot-time init of the 0x4A0000 I/O block: seven fixed bytes
 * (with the EEPROM pin latch at 0x4A0013 cleared), then a second pass that
 * re-clears 0x4A0004 and writes the four words 0x8800/0xFF00/0x0088/0x0000 to
 * 0x4A0006, 0x4A0016, 0x4A0002 and 0x4A0012 (the last one drives the pin
 * latch with its low byte, exactly like the ROM's move.w).  No branches.
 *
 *   0E9198  lea.l $4A0000.l,A0
 *   0E919E  move.b #$00,(A0)        ; 0E91A2  #$00,$4(A0)  ; 0E91A8 #$88,$6(A0)
 *   0E91AE  move.b #$FF,$16(A0)     ; 0E91B4  #$88,$3(A0)  ; 0E91BA #$88,$12(A0)
 *   0E91C0  move.b #$00,$13(A0)     ; 0x4A0013 = 93C46 CS/CLK/DI latch
 *   0E91C6  lea.l $4A0000.l,A0      ; 0E91CC  move.b #$00,$4(A0)
 *   0E91D2  move.w #$8800,$6(A0)    ; 0E91D8  #$FF00,$16(A0)
 *   0E91DE  move.w #$0088,$2(A0)    ; 0E91E4  #$0000,$12(A0)  ; 0E91EA rts
 *
 * Only A0 (0x4A0000) and the I/O writes survive; every other register and the
 * whole stack are untouched. */
#include "bb_auto.h"

int Bb_0E9198(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x4A0000u;                        /* 0x0E9198 lea.l $4a0000.l,a0 */
    wr8(m, 0x4A0000u, 0x00u);                   /* 0x0E919E move.b #$0,(a0) */
    wr8(m, 0x4A0004u, 0x00u);                   /* 0x0E91A2 move.b #$0,$4(a0) */
    wr8(m, 0x4A0006u, 0x88u);                   /* 0x0E91A8 move.b #$88,$6(a0) */
    wr8(m, 0x4A0016u, 0xFFu);                   /* 0x0E91AE move.b #$ff,$16(a0) */
    wr8(m, 0x4A0003u, 0x88u);                   /* 0x0E91B4 move.b #$88,$3(a0) */
    wr8(m, 0x4A0012u, 0x88u);                   /* 0x0E91BA move.b #$88,$12(a0) */
    wr8(m, 0x4A0013u, 0x00u);                   /* 0x0E91C0 move.b #$0,$13(a0) (EEPROM pins) */
    r->a[0] = 0x4A0000u;                        /* 0x0E91C6 lea.l $4a0000.l,a0 */
    wr8(m, 0x4A0004u, 0x00u);                   /* 0x0E91CC move.b #$0,$4(a0) */
    wr16(m, 0x4A0006u, 0x8800u);                /* 0x0E91D2 move.w #$8800,$6(a0) */
    wr16(m, 0x4A0016u, 0xFF00u);                /* 0x0E91D8 move.w #$ff00,$16(a0) */
    wr16(m, 0x4A0002u, 0x0088u);                /* 0x0E91DE move.w #$88,$2(a0) */
    wr16(m, 0x4A0012u, 0x0000u);                /* 0x0E91E4 move.w #$0,$12(a0) (low byte -> pins) */
    r->a[7] += 4u;                              /* 0x0E91EA rts */
    return 0;
}
