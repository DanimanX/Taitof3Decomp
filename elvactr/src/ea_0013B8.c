/* ROM 0x0013B8: TRAP #2 handler (vector 0x22) — clears the current task's bit
 * in the global run-mask long at A5-0x7D0C and returns with rte:
 *
 *   0013B8  ori.w #$700,sr
 *   0013BC  movem.l d0-d1,-(a7)
 *   0013C0  move.l $10(a7),d0      ; the long the caller pushed before TRAP #2
 *   0013C4  move.w -$7d0e(a5),d1   ; current task slot
 *   0013C8  bclr   d1,d0           ; clear bit (slot & 31) of the 32-bit mask
 *   0013CA  andi.l #$fffffffe,d0   ; never clear bit 0 (task 0 stays runnable)
 *   0013D0  not.l  d0
 *   0013D2  and.l  d0,-$7d0c(a5)   ; A5-0x7D0C = 0x4002F4
 *   0013D6  movem.l (a7)+,d0-d1
 *   0013DA  rte
 *
 * The entry SP points at the 68020 format-0 frame {SR.w, PC.l, vector.w},
 * so 0x10(a7) after the 8-byte movem is frame+8 = the caller's argument.
 * bclr on a data register is the 32-bit form (bit number mod 32), even though
 * the disassembler prints ".b".  rte pops the 8-byte frame. */
#include "ea_auto.h"

int Ea_0013B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    /* 0x0013BC movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);

    d0 = rd32(m, r->a[7] + 0x10u);                 /* 0x0013C0 move.l $10(a7),d0 */
    d1 = set_word(d1, rd16(m, a5 - 0x7D0Eu));      /* 0x0013C4 move.w -$7d0e(a5),d1 */
    d0 &= ~(1u << ((uint16_t)d1 & 31u));           /* 0x0013C8 bclr d1,d0 */
    d0 &= 0xFFFFFFFEu;                             /* 0x0013CA andi.l #$fffffffe */
    d0 = ~d0;                                      /* 0x0013D0 not.l d0 */
    /* 0x0013D2 and.l d0,-$7d0c(a5) */
    wr32(m, a5 - 0x7D0Cu, rd32(m, a5 - 0x7D0Cu) & d0);

    /* 0x0013D6 movem.l (a7)+,d0-d1: the saved values win again */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 8u;                             /* 0x0013DA rte pops the frame */
    return 0;
}
