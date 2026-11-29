/* ROM 0x0C644A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0C644A: handler 0 of the tile-stream row decoder at 0x0C647E. The
 * decoder reaches it with `movea.l (a2,d4.w),a3` (a2 = 0x0C642A, the eight
 * delta-pattern handlers, D4 = (command>>8)&0x1C) after pushing its two
 * continuations:
 *
 *   0C64C6  pea.l   0C64D6        ; emit-loop continuation (add.w d4,d5)
 *   0C64CA  pea.l   0C64E8        ; emit-loop continuation (eor.w d4,d5)
 *   0C64CE  jmp     (a3)
 *
 * This entry is the "constant fill" opcode (command 0x2000: bit 13 set, bits
 * 10..8 clear -> table index 0): it drops the top continuation and returns
 * through the one below it with D5 = 0 (tile) and D4 = 0 (delta), so the emit
 * loop at 0x0C64D6 writes the same zero tile D3+1 times:
 *
 *   0C644A  moveq   #0,D5
 *   0C644C  moveq   #0,D4
 *   0C644E  addq.w  #4,A7         ; forget the 0C64E8 continuation
 *   0C6450  rts                   ; -> 0C64D6
 *
 * No memory is read or written; the visible effects are D4, D5 and A7
 * (entry SP + 8), plus the rts' load of the popped long into the PC. */
#include "ea_auto.h"

int Ea_0C644A(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = 0u;                                 /* 0x0C644A moveq #0,d5 */
    r->d[4] = 0u;                                 /* 0x0C644C moveq #0,d4 */
    r->a[7] += 4u;                                /* 0x0C644E addq.w #4,a7 */
    r->pc = rd32(m, r->a[7]);                     /* 0x0C6450 rts: pop the PC */
    r->a[7] += 4u;
    return 0;
}
